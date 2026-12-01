#pragma once
#include <filesystem>
#include <memory>
#include <random>
#include <set>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

#include "Background.h"
#include "Bat.h"
#include "Door.h"
#include "Key.h"
#include "Player.h"
#include "Potion.h"
#include "Spider.h"
#include "Stair.h"
#include "TileSet.h"
#include "Trap.h"
#include "Wall.h"

class Game :
	public sf::Drawable
{
public:
	Game();

	bool LoadFont(const std::filesystem::path &file);

	// Loads a level. The player (health and keys) carries over between levels
	// until Shutdown() is called.
	bool Init(const std::filesystem::path &file);
	void HandleEvent(const sf::Event &event);
	void Update(float delta);
	// Ends the current run: drops the player and resets the difficulty.
	void Shutdown();

	void IncreaseDifficultyModifier() { m_difficulty_modifier += 0.10f; }
	float GetDifficultyModifier() const { return m_difficulty_modifier; }

	bool isGameOver() const { return m_game_over; }
	bool loadNextLevel() const { return m_load_next_level; }

private:
	std::unique_ptr<TileSet> m_tileset;
	std::unique_ptr<Player> m_player;
	sf::Font m_font;
	std::mt19937 m_rng;
	std::set<sf::Keyboard::Scancode> m_held_keys;

	std::vector<Wall> m_walls;
	std::vector<Door> m_doors;
	std::vector<Background> m_background;
	std::vector<sf::Vector2f> m_spider_spawn_point;
	std::vector<sf::Vector2f> m_bat_spawn_point;
	sf::Vector2f m_player_spawn;
	std::vector<Spider> m_spiders;
	std::vector<Bat> m_bats;
	std::vector<Stair> m_stair;
	std::vector<Trap> m_traps;
	std::vector<Potion> m_potions;
	std::vector<Key> m_keys;

	bool m_game_over = false;
	bool m_load_next_level = false;
	float m_difficulty_modifier = 1.0f;

	static constexpr float PLAYER_HEALTH = 100.0f;
	static constexpr float PLAYER_SPEED = 100.0f;
	static constexpr float ENEMY_HEALTH = 100.0f;
	static constexpr float ENEMY_SPEED_CHASE = 100.0f;
	static constexpr float ENEMY_SPEED_PATROL = 50.0f;
	static constexpr float ENEMY_DAMAGE = 40.0f;
	static constexpr float ENEMY_SIGHT_RANGE = 150.0f;
	static constexpr float ENEMY_WAIT_TIME = 1.0f;
	static constexpr float TRAP_DAMAGE = 15.0f;
	static constexpr float POTION_HEALTH = 30.0f;

	void Reset();
	bool isHeld(sf::Keyboard::Scancode a, sf::Keyboard::Scancode b) const;
	EnemyStats CurrentEnemyStats() const;
	bool loadFromFile(const std::filesystem::path &file);
	void loadLayerFromXML(const tinyxml2::XMLElement *el, const std::string &name);

	static bool CollisionResolution(GameEntity &g, const sf::FloatRect &bounding_box);

	void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};
