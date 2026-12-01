#include "Potion.h"

Potion::Potion(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t, float restore_health)
	: GameEntity(pos, size)
	, m_tileSet(t)
	, m_gid(id)
	, m_restore_health(restore_health)
{
}

float Potion::RestoreHealth()
{
	if (m_isConsumed)
	{
		return 0.0f;
	}

	m_isConsumed = true;
	return m_restore_health;
}

void Potion::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
	m_tileSet->drawTile(target, states, m_gid, m_position);
}
