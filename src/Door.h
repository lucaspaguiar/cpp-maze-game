#pragma once
#include "GameEntity.h"
#include "TileSet.h"

class Door :
	public GameEntity
{
public:
	Door(sf::Vector2f pos, sf::Vector2f size, unsigned int id, const TileSet *t);

	bool isOpened() const { return m_opened; }
	void SetOpen() { m_gid = OPENED_GID; m_opened = true; }

private:
	static constexpr unsigned int OPENED_GID = 229;

	const TileSet *m_tileSet;
	unsigned int m_gid;
	bool m_opened = false;

	void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};
