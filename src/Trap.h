#pragma once
#include "GameEntity.h"
#include "Player.h"
#include "TileSet.h"

class Trap :
	public GameEntity
{
public:
	Trap(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t, float damage);

	void TrapCollisionResolution(Player &p);

	bool isFired() const { return m_fired; }

private:
	static constexpr unsigned int FIRED_GID = 257;

	const TileSet *m_tileSet;
	unsigned int m_gid;
	float m_damage;
	bool m_fired = false;

	void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};
