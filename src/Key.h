#pragma once
#include "GameEntity.h"
#include "TileSet.h"

class Key :
	public GameEntity
{
public:
	Key(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t);

	bool isPickedUp() const { return m_isPickedUp; }
	unsigned int PickUpKey();

private:
	const TileSet *m_tileSet;
	unsigned int m_gid;
	bool m_isPickedUp = false;

	void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};
