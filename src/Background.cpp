#include "Background.h"

Background::Background(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t)
	: GameEntity(pos, size)
	, m_tileSet(t)
	, m_id(id)
{
}

void Background::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
	m_tileSet->drawTile(target, states, m_id, m_position);
}
