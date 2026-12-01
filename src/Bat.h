#pragma once
#include "Enemy.h"

class Bat :
	public Enemy
{
public:
	Bat(sf::Vector2f pos, sf::Vector2f size, const TileSet *t, const EnemyStats &stats)
		: Enemy(pos, size, t, stats, EnemySprites{ 153, 93, 133, 113 })
	{
	}
};
