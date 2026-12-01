#pragma once
#include "Enemy.h"

class Spider :
	public Enemy
{
public:
	Spider(sf::Vector2f pos, sf::Vector2f size, const TileSet *t, const EnemyStats &stats)
		: Enemy(pos, size, t, stats, EnemySprites{ 158, 99, 139, 119 })
	{
	}
};
