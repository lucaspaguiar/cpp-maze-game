#pragma once
#include "GameEntity.h"
#include "TileSet.h"

class Background :
	public GameEntity
{
public:
	Background(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t);

private:
	const TileSet *m_tileSet;
	unsigned int m_id;

	void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};
