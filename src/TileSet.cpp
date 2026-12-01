#include "TileSet.h"
#include <iostream>

bool TileSet::loadFromXML(const tinyxml2::XMLElement *el, const std::filesystem::path &baseDir)
{
	if (el == nullptr)
	{
		std::cerr << "Error: map has no tileset" << std::endl;
		return false;
	}

	m_tilewidth = el->IntAttribute("tilewidth");
	m_tileheight = el->IntAttribute("tileheight");

	const tinyxml2::XMLElement *imageEl = el->FirstChildElement("image");
	if (imageEl == nullptr || imageEl->Attribute("source") == nullptr || m_tilewidth <= 0 || m_tileheight <= 0)
	{
		std::cerr << "Error: invalid tileset definition" << std::endl;
		return false;
	}

	const std::filesystem::path source = baseDir / imageEl->Attribute("source");
	const unsigned int texwidth = imageEl->UnsignedAttribute("width");
	const unsigned int texheight = imageEl->UnsignedAttribute("height");

	if (!m_texture.loadFromFile(source) || m_texture.getSize() != sf::Vector2u(texwidth, texheight))
	{
		std::cerr << "Error loading image at " << source.string() << std::endl;
		return false;
	}

	m_sprites.clear();
	for (int y = 0; y < static_cast<int>(texheight) / m_tileheight; y++)
	{
		for (int x = 0; x < static_cast<int>(texwidth) / m_tilewidth; x++)
		{
			m_sprites.emplace_back(m_texture, sf::IntRect({ x * m_tilewidth, y * m_tileheight }, { m_tilewidth, m_tileheight }));
		}
	}
	return true;
}

void TileSet::drawTile(sf::RenderTarget &target, sf::RenderStates states, unsigned int gid, sf::Vector2f pos) const
{
	if (gid == 0 || gid > m_sprites.size())
	{
		return;
	}

	sf::Sprite sprite = m_sprites[gid - 1];
	sprite.setPosition(pos);
	target.draw(sprite, states);
}
