#pragma once
#include "Door.h"
#include "GameEntity.h"
#include "Key.h"
#include "Potion.h"
#include "TileSet.h"

class Player :
	public GameEntity
{
public:
	Player(sf::Vector2f pos, sf::Vector2f size, float speed, float health, const TileSet *t);

	// Faces `d` and moves one step in that direction.
	void Move(GameEntity::Direction d, float delta);
	void TakeDamage(float d) { m_health -= d; }
	void SetTileSet(const TileSet *t) { m_tileSet = t; }

	void PlayerPotionCollisionResolution(Potion &potion);
	void PlayerKeyCollisionResolution(Key &key);
	void PlayerDoorCollisionResolution(Door &door);

	int GetHealth() const { return static_cast<int>(m_health); }
	unsigned int GetKeys() const { return m_keys; }

private:
	static constexpr unsigned int NORTH_GID = 73;
	static constexpr unsigned int SOUTH_GID = 13;
	static constexpr unsigned int EAST_GID = 53;
	static constexpr unsigned int WEST_GID = 33;

	const TileSet *m_tileSet;
	unsigned int m_keys = 0;
	unsigned int m_gid = SOUTH_GID;
	float m_speed;
	float m_health;
	float m_max_health;

	void UpdateSprite();
	void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};
