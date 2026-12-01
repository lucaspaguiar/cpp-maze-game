#include "Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <tinyxml2.h>

namespace
{
	template <typename T, typename Pred>
	void eraseIf(std::vector<T> &v, Pred pred)
	{
		v.erase(std::remove_if(v.begin(), v.end(), pred), v.end());
	}
}

Game::Game()
	: m_rng(std::random_device{}())
{
}

bool Game::LoadFont(const std::filesystem::path &file)
{
	if (!m_font.openFromFile(file))
	{
		std::cerr << "Error loading font " << file.string() << std::endl;
		return false;
	}
	return true;
}

EnemyStats Game::CurrentEnemyStats() const
{
	return EnemyStats{
		ENEMY_SPEED_CHASE * m_difficulty_modifier,
		ENEMY_SPEED_PATROL * m_difficulty_modifier,
		ENEMY_SIGHT_RANGE * m_difficulty_modifier,
		ENEMY_HEALTH,
		ENEMY_DAMAGE * m_difficulty_modifier,
		ENEMY_WAIT_TIME / m_difficulty_modifier,
	};
}

bool Game::Init(const std::filesystem::path &file)
{
	Reset();

	if (!loadFromFile(file))
	{
		return false;
	}

	if (!m_player)
	{
		m_player = std::make_unique<Player>(m_player_spawn, m_tileset->GetTileSize(), PLAYER_SPEED, PLAYER_HEALTH, m_tileset.get());
	}
	else
	{
		// Same player on a new level: move to the spawn point and use the new tileset.
		m_player->SetPosition(m_player_spawn);
		m_player->SetTileSet(m_tileset.get());
	}

	const EnemyStats stats = CurrentEnemyStats();
	for (const sf::Vector2f &spawn : m_spider_spawn_point)
	{
		m_spiders.emplace_back(spawn, m_tileset->GetTileSize(), m_tileset.get(), stats);
	}

	for (const sf::Vector2f &spawn : m_bat_spawn_point)
	{
		m_bats.emplace_back(spawn, m_tileset->GetTileSize(), m_tileset.get(), stats);
	}

	return true;
}

void Game::Shutdown()
{
	Reset();
	m_player.reset();
	m_difficulty_modifier = 1.0f;
}

void Game::Reset()
{
	// Entities hold raw pointers into the tileset, so clear them before it goes away.
	m_walls.clear();
	m_doors.clear();
	m_background.clear();
	m_spider_spawn_point.clear();
	m_bat_spawn_point.clear();
	m_spiders.clear();
	m_bats.clear();
	m_stair.clear();
	m_traps.clear();
	m_potions.clear();
	m_keys.clear();

	if (m_player)
	{
		m_player->SetTileSet(nullptr);
	}
	m_tileset.reset();

	m_game_over = false;
	m_load_next_level = false;
}

void Game::HandleEvent(const sf::Event &event)
{
	// Keys are tracked from window events instead of sf::Keyboard::isKeyPressed:
	// input stops when the window loses focus, and macOS doesn't ask for the
	// "Input Monitoring" permission.
	if (const auto *pressed = event.getIf<sf::Event::KeyPressed>())
	{
		m_held_keys.insert(pressed->scancode);

		switch (pressed->scancode)
		{
		case sf::Keyboard::Scancode::V:
			// Debug: show enemy sight lines.
			for (Spider &s : m_spiders) s.ToggleShowSight();
			for (Bat &b : m_bats) b.ToggleShowSight();
			break;
		case sf::Keyboard::Scancode::R:
			// Debug: skip to the next level.
			m_load_next_level = true;
			break;
		default:
			break;
		}
	}
	else if (const auto *released = event.getIf<sf::Event::KeyReleased>())
	{
		m_held_keys.erase(released->scancode);
	}
	else if (event.is<sf::Event::FocusLost>())
	{
		m_held_keys.clear();
	}
}

bool Game::isHeld(sf::Keyboard::Scancode a, sf::Keyboard::Scancode b) const
{
	return m_held_keys.count(a) > 0 || m_held_keys.count(b) > 0;
}

void Game::Update(float delta)
{
	using Scan = sf::Keyboard::Scancode;

	// Scancodes are physical key positions, so WASD stays in place on AZERTY and other layouts.
	if (isHeld(Scan::W, Scan::Up))    m_player->Move(Player::NORTH, delta);
	if (isHeld(Scan::S, Scan::Down))  m_player->Move(Player::SOUTH, delta);
	if (isHeld(Scan::D, Scan::Right)) m_player->Move(Player::EAST, delta);
	if (isHeld(Scan::A, Scan::Left))  m_player->Move(Player::WEST, delta);

	// Remove dead enemies and used items.
	eraseIf(m_spiders, [](const Spider &s) { return s.isDead(); });
	eraseIf(m_bats, [](const Bat &b) { return b.isDead(); });
	eraseIf(m_potions, [](const Potion &p) { return p.isConsumed(); });
	eraseIf(m_keys, [](const Key &k) { return k.isPickedUp(); });

	for (Spider &s : m_spiders)
	{
		s.Update(delta, m_rng);
		s.EnemySight(*m_player, m_walls, m_doors);
	}

	for (Bat &b : m_bats)
	{
		b.Update(delta, m_rng);
		b.EnemySight(*m_player, m_walls, m_doors);
	}

	// Walls block everyone.
	for (const Wall &wall : m_walls)
	{
		const sf::FloatRect box = wall.GetBoundingBox();
		CollisionResolution(*m_player, box);

		for (Spider &s : m_spiders)
		{
			if (CollisionResolution(s, box)) s.OnCollision();
		}

		for (Bat &b : m_bats)
		{
			if (CollisionResolution(b, box)) b.OnCollision();
		}
	}

	// Closed doors block everyone; the player opens one by walking into it with a key.
	for (Door &door : m_doors)
	{
		if (door.isOpened())
		{
			continue;
		}

		const sf::FloatRect box = door.GetBoundingBox();
		if (CollisionResolution(*m_player, box))
		{
			m_player->PlayerDoorCollisionResolution(door);
		}

		for (Spider &s : m_spiders)
		{
			if (CollisionResolution(s, box)) s.OnCollision();
		}

		for (Bat &b : m_bats)
		{
			if (CollisionResolution(b, box)) b.OnCollision();
		}
	}

	for (Potion &p : m_potions) m_player->PlayerPotionCollisionResolution(p);
	for (Key &k : m_keys) m_player->PlayerKeyCollisionResolution(k);
	for (Spider &s : m_spiders) s.EnemyCollisionResolution(*m_player);
	for (Bat &b : m_bats) b.EnemyCollisionResolution(*m_player);
	for (Trap &t : m_traps) t.TrapCollisionResolution(*m_player);

	for (const Stair &stair : m_stair)
	{
		if (m_player->GetBoundingBox().findIntersection(stair.GetBoundingBox()))
		{
			m_load_next_level = true;
		}
	}

	if (m_player->GetHealth() <= 0)
	{
		m_game_over = true;
	}
}

bool Game::loadFromFile(const std::filesystem::path &file)
{
	tinyxml2::XMLDocument doc;
	if (doc.LoadFile(file.string().c_str()) != tinyxml2::XML_SUCCESS)
	{
		std::cerr << "Error reading " << file.string() << ": " << doc.ErrorStr() << std::endl;
		return false;
	}

	const tinyxml2::XMLElement *mapEl = doc.FirstChildElement("map");
	if (mapEl == nullptr)
	{
		std::cerr << "Error, cannot find Map Element in " << file.string() << std::endl;
		return false;
	}

	m_tileset = std::make_unique<TileSet>();
	if (!m_tileset->loadFromXML(mapEl->FirstChildElement("tileset"), file.parent_path()))
	{
		m_tileset.reset();
		return false;
	}

	for (const tinyxml2::XMLElement *layerEl = mapEl->FirstChildElement("layer");
		 layerEl != nullptr;
		 layerEl = layerEl->NextSiblingElement("layer"))
	{
		const char *name = layerEl->Attribute("name");
		loadLayerFromXML(layerEl, name ? name : "");
	}
	return true;
}

void Game::loadLayerFromXML(const tinyxml2::XMLElement *el, const std::string &name)
{
	const int width = el->IntAttribute("width");
	const tinyxml2::XMLElement *dataEl = el->FirstChildElement("data");
	if (dataEl == nullptr || width <= 0)
	{
		std::cerr << "Skipping layer '" << name << "': no tile data" << std::endl;
		return;
	}

	const sf::Vector2f tileSize = m_tileset->GetTileSize();
	const TileSet *ts = m_tileset.get();

	auto placeTile = [&](int index, unsigned int id) {
		if (id == 0)
		{
			return;
		}

		const sf::Vector2f pos(tileSize.x * static_cast<float>(index % width), tileSize.y * static_cast<float>(index / width));

		if (name == "Wall")                   m_walls.emplace_back(pos, tileSize, id, ts);
		else if (name == "Door")              m_doors.emplace_back(pos, tileSize, id, ts);
		else if (name == "Trap")              m_traps.emplace_back(pos, tileSize, id, ts, TRAP_DAMAGE * m_difficulty_modifier);
		else if (name == "Potion")            m_potions.emplace_back(pos, tileSize, id, ts, POTION_HEALTH);
		else if (name == "Key")               m_keys.emplace_back(pos, tileSize, id, ts);
		else if (name == "Background")        m_background.emplace_back(pos, tileSize, id, ts);
		else if (name == "Stair")             m_stair.emplace_back(pos, tileSize, id, ts);
		else if (name == "SpiderSpawnPoints") m_spider_spawn_point.push_back(pos);
		else if (name == "BatSpawnPoints")    m_bat_spawn_point.push_back(pos);
		else if (name == "PlayerSpawnPoint")  m_player_spawn = pos;
	};

	const char *encoding = dataEl->Attribute("encoding");
	if (encoding == nullptr)
	{
		// Tiled's XML layer format: one <tile gid="..."/> per cell.
		int index = 0;
		for (const tinyxml2::XMLElement *tileEl = dataEl->FirstChildElement("tile");
			 tileEl != nullptr;
			 tileEl = tileEl->NextSiblingElement("tile"))
		{
			placeTile(index++, tileEl->UnsignedAttribute("gid"));
		}
	}
	else if (std::string(encoding) == "csv")
	{
		// Tiled's default CSV layer format: comma-separated gids.
		std::istringstream csv(dataEl->GetText() ? dataEl->GetText() : "");
		std::string cell;
		int index = 0;
		while (std::getline(csv, cell, ','))
		{
			placeTile(index++, static_cast<unsigned int>(std::strtoul(cell.c_str(), nullptr, 10)));
		}
	}
	else
	{
		std::cerr << "Skipping layer '" << name << "': unsupported encoding '" << encoding
				  << "' (save the map with XML or CSV tile layers)" << std::endl;
	}
}

void Game::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
	for (const auto &e : m_background) target.draw(e, states);
	for (const auto &e : m_walls) target.draw(e, states);
	for (const auto &e : m_doors) target.draw(e, states);
	for (const auto &e : m_traps) target.draw(e, states);
	for (const auto &e : m_potions) target.draw(e, states);
	for (const auto &e : m_keys) target.draw(e, states);
	for (const auto &e : m_stair) target.draw(e, states);
	for (const auto &e : m_spiders) target.draw(e, states);
	for (const auto &e : m_bats) target.draw(e, states);

	if (!m_player)
	{
		return;
	}
	target.draw(*m_player, states);

	// HUD
	sf::Text hud(m_font,
				 "HP   " + std::to_string(std::max(m_player->GetHealth(), 0)) +
				 "\nKEYS " + std::to_string(m_player->GetKeys()),
				 16);
	hud.setLineSpacing(1.5f);
	hud.setFillColor(sf::Color::Yellow);
	hud.setOutlineColor(sf::Color::Black);
	hud.setOutlineThickness(2.0f);
	hud.setPosition({ 20.0f, 8.0f });
	target.draw(hud, states);
}

bool Game::CollisionResolution(GameEntity &g, const sf::FloatRect &bounding_box)
{
	const std::optional<sf::FloatRect> area = g.GetBoundingBox().findIntersection(bounding_box);
	if (!area)
	{
		return false;
	}

	const sf::Vector2f pos = g.GetPosition();

	// Push the entity out along the axis with the smaller overlap.
	if (area->size.x > area->size.y)
	{
		if (area->contains({ area->position.x, pos.y }))
		{
			g.SetPosition({ pos.x, pos.y + area->size.y }); // hit from below
		}
		else
		{
			g.SetPosition({ pos.x, pos.y - area->size.y }); // hit from above
		}
	}
	else if (area->size.x < area->size.y)
	{
		if (area->contains({ pos.x + g.GetBoundingBox().size.x - 1.0f, area->position.y + 1.0f }))
		{
			g.SetPosition({ pos.x - area->size.x, pos.y }); // hit on the right
		}
		else
		{
			g.SetPosition({ pos.x + area->size.x, pos.y }); // hit on the left
		}
	}

	return true;
}
