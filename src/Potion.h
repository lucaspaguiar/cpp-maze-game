#pragma once
#include "GameEntity.h"
#include "TileSet.h"

class Potion :
	public GameEntity
{
public:
	Potion(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t, float restore_health);

	bool isConsumed() const { return m_isConsumed; }
	float RestoreHealth();

private:
	const TileSet *m_tileSet;
	unsigned int m_gid;
	bool m_isConsumed = false;
	float m_restore_health;

	void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};
