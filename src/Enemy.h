#pragma once
#include <random>
#include <vector>
#include "Door.h"
#include "GameEntity.h"
#include "Player.h"
#include "TileSet.h"
#include "Wall.h"

struct EnemyStats
{
	float chase_speed;
	float patrol_speed;
	float sight_range;
	float health;
	float damage;
	float idle_time;
};

struct EnemySprites
{
	unsigned int north, south, east, west;
};

// Shared AI for every enemy: wander in a straight line, pause and pick a new
// direction when blocked, and charge when the player is in the line of sight.
class Enemy :
	public GameEntity
{
public:
	Enemy(sf::Vector2f pos, sf::Vector2f size, const TileSet *t, const EnemyStats &stats, const EnemySprites &sprites);

	enum State
	{
		IDLE,
		PATROL,
		ATTACK
	};

	void Update(float delta, std::mt19937 &rng);
	void OnCollision() { m_AI_state = IDLE; }

	void EnemyCollisionResolution(Player &p);
	void EnemySight(const Player &p, const std::vector<Wall> &walls, const std::vector<Door> &doors);
	void TakeDamage(float d) { m_health -= d; }
	void ToggleShowSight() { m_show_sight = !m_show_sight; }
	bool isDead() const { return m_health <= 0.0f; }

private:
	const TileSet *m_tileSet;
	EnemyStats m_stats;
	EnemySprites m_sprites;

	float m_speed;
	float m_health;
	float m_idle_timer = 0.0f;
	bool m_player_in_sight = false;
	bool m_show_sight = false;
	State m_AI_state = PATROL;

	sf::FloatRect SightLine() const;
	unsigned int CurrentGid() const;
	void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};
