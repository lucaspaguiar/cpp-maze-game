#include "GameEntity.h"

GameEntity::GameEntity(sf::Vector2f pos, sf::Vector2f size)
	: m_position(pos), m_size(size)
{
}

void GameEntity::SetDirection(GameEntity::Direction d)
{
	switch (d)
	{
	case GameEntity::NORTH:
		m_direction = sf::Vector2f(0.0f, -1.0f);
		break;
	case GameEntity::SOUTH:
		m_direction = sf::Vector2f(0.0f, 1.0f);
		break;
	case GameEntity::EAST:
		m_direction = sf::Vector2f(1.0f, 0.0f);
		break;
	case GameEntity::WEST:
		m_direction = sf::Vector2f(-1.0f, 0.0f);
		break;
	}

	m_direction_enum = d;
}

void GameEntity::SetDirection(int d)
{
	if (d >= NORTH && d <= WEST)
	{
		SetDirection(static_cast<Direction>(d));
	}
}
