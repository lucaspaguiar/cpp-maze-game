#include "Player.h"
#include <algorithm>

Player::Player(sf::Vector2f pos, sf::Vector2f size, float speed, float health, const TileSet *t)
	: GameEntity(pos, size)
	, m_tileSet(t)
	, m_speed(speed)
	, m_health(health)
	, m_max_health(health)
{
}

void Player::Move(GameEntity::Direction d, float delta)
{
	SetDirection(d);
	UpdateSprite();
	m_position += m_direction * m_speed * delta;
}

void Player::UpdateSprite()
{
	switch (m_direction_enum)
	{
	case NORTH:
		m_gid = NORTH_GID;
		break;
	case SOUTH:
		m_gid = SOUTH_GID;
		break;
	case EAST:
		m_gid = EAST_GID;
		break;
	case WEST:
		m_gid = WEST_GID;
		break;
	}
}

void Player::PlayerDoorCollisionResolution(Door &door)
{
	if (!door.isOpened() && m_keys > 0)
	{
		m_keys--;
		door.SetOpen();
	}
}

void Player::PlayerPotionCollisionResolution(Potion &potion)
{
	// Potions are left on the floor when the player is already at full health.
	if (m_health < m_max_health && GetBoundingBox().findIntersection(potion.GetBoundingBox()))
	{
		m_health = std::min(m_health + potion.RestoreHealth(), m_max_health);
	}
}

void Player::PlayerKeyCollisionResolution(Key &key)
{
	if (GetBoundingBox().findIntersection(key.GetBoundingBox()))
	{
		m_keys += key.PickUpKey();
	}
}

void Player::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
	if (m_tileSet)
	{
		m_tileSet->drawTile(target, states, m_gid, m_position);
	}
}
