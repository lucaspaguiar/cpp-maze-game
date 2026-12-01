#pragma once

#include <filesystem>
#include <vector>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <tinyxml2.h>

class TileSet
{
public:
	// Image paths in the tileset are resolved relative to baseDir (the .tmx file's folder).
	bool loadFromXML(const tinyxml2::XMLElement *el, const std::filesystem::path &baseDir);

	// Draws tile `gid` (1-based, as in Tiled) at `pos`. Out-of-range ids are ignored.
	void drawTile(sf::RenderTarget &target, sf::RenderStates states, unsigned int gid, sf::Vector2f pos) const;

	sf::Vector2f GetTileSize() const { return sf::Vector2f(static_cast<float>(m_tilewidth), static_cast<float>(m_tileheight)); }

private:
	sf::Texture m_texture;
	std::vector<sf::Sprite> m_sprites;
	int m_tilewidth = 0, m_tileheight = 0;
};
