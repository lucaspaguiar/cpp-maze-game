#include "Door.h"

Door::Door(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t)
	: GameEntity(pos, size)
	, m_tileSet(t)
	, m_gid(id)
{
}

void Door::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
	m_tileSet->drawTile(target, states, m_gid, m_position);
}
