#include "Trap.h"

Trap::Trap(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t, float damage)
	: GameEntity(pos, size)
	, m_tileSet(t)
	, m_gid(id)
	, m_damage(damage)
{
}

void Trap::TrapCollisionResolution(Player &p)
{
	if (!m_fired && GetBoundingBox().findIntersection(p.GetBoundingBox()))
	{
		p.TakeDamage(m_damage);
		m_gid = FIRED_GID;
		m_fired = true;
	}
}

void Trap::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
	m_tileSet->drawTile(target, states, m_gid, m_position);
}
