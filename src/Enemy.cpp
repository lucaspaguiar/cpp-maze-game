#include "Enemy.h"
#include <SFML/Graphics/RectangleShape.hpp>

Enemy::Enemy(sf::Vector2f pos, sf::Vector2f size, const TileSet *t, const EnemyStats &stats, const EnemySprites &sprites)
	: GameEntity(pos, size)
	, m_tileSet(t)
	, m_stats(stats)
	, m_sprites(sprites)
	, m_speed(stats.patrol_speed)
	, m_health(stats.health)
{
	SetDirection(GameEntity::SOUTH);
}

void Enemy::Update(float delta, std::mt19937 &rng)
{
	if (m_player_in_sight)
	{
		m_AI_state = ATTACK;
	}

	switch (m_AI_state)
	{
	case IDLE:
		m_speed = 0.0f;
		m_idle_timer += delta;

		if (m_idle_timer > m_stats.idle_time)
		{
			// Pick one of the three other directions.
			m_idle_timer = 0.0f;
			m_AI_state = PATROL;
			std::uniform_int_distribution<int> pick(1, 3);
			SetDirection((static_cast<int>(m_direction_enum) + pick(rng)) % 4);
		}
		break;
	case PATROL:
		m_speed = m_stats.patrol_speed;
		break;
	case ATTACK:
		m_speed = m_stats.chase_speed;
		break;
	}

	m_position += m_direction * m_speed * delta;
}

void Enemy::EnemyCollisionResolution(Player &p)
{
	if (GetBoundingBox().findIntersection(p.GetBoundingBox()))
	{
		// Enemies sacrifice themselves when they hit the player.
		p.TakeDamage(m_stats.damage);
		TakeDamage(m_health);
	}
}

sf::FloatRect Enemy::SightLine() const
{
	const float range = m_stats.sight_range;
	sf::Vector2f pos = GetCenter();
	sf::Vector2f size(range, 1.0f);

	switch (m_direction_enum)
	{
	case NORTH:
		size = { 1.0f, range };
		pos.y -= range;
		break;
	case SOUTH:
		size = { 1.0f, range };
		break;
	case EAST:
		break;
	case WEST:
		pos.x -= range;
		break;
	}

	return sf::FloatRect(pos, size);
}

void Enemy::EnemySight(const Player &p, const std::vector<Wall> &walls, const std::vector<Door> &doors)
{
	const sf::FloatRect line = SightLine();
	const sf::FloatRect self = GetBoundingBox();

	// Gap between this enemy and `r`, measured along the facing direction.
	auto distanceTo = [&](const sf::FloatRect &r) {
		switch (m_direction_enum)
		{
		case NORTH: return self.position.y - (r.position.y + r.size.y);
		case SOUTH: return r.position.y - (self.position.y + self.size.y);
		case EAST:  return r.position.x - (self.position.x + self.size.x);
		case WEST:  return self.position.x - (r.position.x + r.size.x);
		}
		return 0.0f;
	};

	m_player_in_sight = false;
	if (!line.findIntersection(p.GetBoundingBox()))
	{
		return;
	}

	const float player_dist = distanceTo(p.GetBoundingBox());
	auto blocks = [&](const sf::FloatRect &r) {
		return line.findIntersection(r) && distanceTo(r) < player_dist;
	};

	for (const Wall &w : walls)
	{
		if (blocks(w.GetBoundingBox()))
		{
			return;
		}
	}

	for (const Door &d : doors)
	{
		if (!d.isOpened() && blocks(d.GetBoundingBox()))
		{
			return;
		}
	}

	m_player_in_sight = true;
}

unsigned int Enemy::CurrentGid() const
{
	switch (m_direction_enum)
	{
	case NORTH: return m_sprites.north;
	case SOUTH: return m_sprites.south;
	case EAST:  return m_sprites.east;
	case WEST:  return m_sprites.west;
	}
	return m_sprites.south;
}

void Enemy::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
	if (m_show_sight)
	{
		const sf::FloatRect sight = SightLine();
		sf::RectangleShape line(sight.size);
		line.setFillColor(sf::Color::Red);
		line.setPosition(sight.position);
		target.draw(line, states);
	}

	m_tileSet->drawTile(target, states, CurrentGid(), m_position);
}
