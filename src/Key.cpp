#include "Key.h"

Key::Key(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t)
	: GameEntity(pos, size)
	, m_tileSet(t)
	, m_gid(id)
{
}

unsigned int Key::PickUpKey()
{
	if (m_isPickedUp)
	{
		return 0;
	}

	m_isPickedUp = true;
	return 1;
}

void Key::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
	m_tileSet->drawTile(target, states, m_gid, m_position);
}
