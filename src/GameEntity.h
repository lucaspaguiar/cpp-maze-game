#pragma once
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>

class GameEntity :
	public sf::Drawable
{
public:
	GameEntity(sf::Vector2f pos, sf::Vector2f size);
	~GameEntity() override = default;

	enum Direction
	{
		NORTH,
		SOUTH,
		EAST,
		WEST
	};

	sf::FloatRect GetBoundingBox() const { return sf::FloatRect(m_position, m_size); }

	void SetDirection(GameEntity::Direction d);
	void SetDirection(int d);
	void SetPosition(sf::Vector2f pos) { m_position = pos; }
	sf::Vector2f GetCenter() const { return m_position + m_size / 2.0f; }
	sf::Vector2f GetPosition() const { return m_position; }

protected:
	Direction m_direction_enum = SOUTH;
	sf::Vector2f m_direction{ 0.0f, 1.0f };
	sf::Vector2f m_position;
	sf::Vector2f m_size;
};
