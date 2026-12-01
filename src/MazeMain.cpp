#include <algorithm>
#include <array>
#include <filesystem>
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Game.h"

namespace fs = std::filesystem;

namespace
{
	constexpr unsigned int WINDOW_WIDTH = 800;
	constexpr unsigned int WINDOW_HEIGHT = 592;
	constexpr float TIME_STEP = 1.0f / 60.0f;
	// Cap catch-up after a stall (e.g. dragging the window on Windows) so
	// entities don't jump through walls.
	constexpr float MAX_FRAME_TIME = 0.25f;

	// Levels are played in order and loop back to the first. Add new .tmx files here.
	const std::array<const char *, 2> LEVELS = { "maze_game_level_1.tmx", "maze_game_level_2.tmx" };

	// Finds the assets folder next to the executable or inside the macOS app
	// bundle, falling back to the working directory.
	fs::path findAssetsDir(const char *argv0)
	{
		std::error_code ec;
		const fs::path exeDir = fs::absolute(argv0, ec).parent_path();
		for (const fs::path &candidate : { exeDir / "assets",
										   exeDir / ".." / "Resources" / "assets",
										   fs::current_path(ec) / "assets" })
		{
			if (fs::exists(candidate / LEVELS[0], ec))
			{
				return candidate;
			}
		}
		return "assets";
	}

	// Keeps the game's aspect ratio when the window is resized by adding black bars.
	sf::View letterboxView(sf::Vector2u windowSize)
	{
		sf::View view(sf::FloatRect({ 0.0f, 0.0f }, { static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT) }));
		const float windowRatio = static_cast<float>(windowSize.x) / static_cast<float>(std::max(windowSize.y, 1u));
		const float gameRatio = static_cast<float>(WINDOW_WIDTH) / static_cast<float>(WINDOW_HEIGHT);

		if (windowRatio > gameRatio)
		{
			const float width = gameRatio / windowRatio;
			view.setViewport(sf::FloatRect({ (1.0f - width) / 2.0f, 0.0f }, { width, 1.0f }));
		}
		else
		{
			const float height = windowRatio / gameRatio;
			view.setViewport(sf::FloatRect({ 0.0f, (1.0f - height) / 2.0f }, { 1.0f, height }));
		}
		return view;
	}
}

int main(int argc, char *argv[])
{
	const fs::path assets = findAssetsDir(argc > 0 ? argv[0] : "");

	Game game;
	std::size_t level_index = 0;

	if (!game.LoadFont(assets / "fonts" / "PressStart2P-Regular.ttf") || !game.Init(assets / LEVELS[level_index]))
	{
		std::cerr << "Error loading game data from " << assets.string() << std::endl;
		return 1;
	}

	sf::RenderWindow window(sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "a-Maze'n Game");
	window.setFramerateLimit(60);
	window.setKeyRepeatEnabled(false);

	// Window/taskbar icon: the player sprite (tile 13, facing south).
	sf::Image sheet;
	if (sheet.loadFromFile(assets / "maze_game_sprite.png"))
	{
		sf::Image icon(sf::Vector2u(16, 16), sf::Color::Transparent);
		if (icon.copy(sheet, { 0, 0 }, sf::IntRect({ 192, 0 }, { 16, 16 })))
		{
			window.setIcon(icon);
		}
	}

	sf::Clock clock;
	float accumulator = 0.0f;

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>() ||
				(event->is<sf::Event::KeyPressed>() && event->getIf<sf::Event::KeyPressed>()->scancode == sf::Keyboard::Scancode::Escape))
			{
				window.close();
			}
			else if (const auto *resized = event->getIf<sf::Event::Resized>())
			{
				window.setView(letterboxView(resized->size));
			}
			game.HandleEvent(*event);
		}

		if (!window.isOpen())
		{
			break;
		}

		if (game.isGameOver())
		{
			std::cout << "Game over! Back to the first level." << std::endl;
			level_index = 0;
			game.Shutdown();
			if (!game.Init(assets / LEVELS[level_index]))
			{
				return 1;
			}
		}
		else if (game.loadNextLevel())
		{
			level_index = (level_index + 1) % LEVELS.size();
			game.IncreaseDifficultyModifier();
			std::cout << "Level " << level_index + 1 << ", difficulty " << game.GetDifficultyModifier() << std::endl;
			if (!game.Init(assets / LEVELS[level_index]))
			{
				return 1;
			}
		}

		accumulator += std::min(clock.restart().asSeconds(), MAX_FRAME_TIME);
		while (accumulator >= TIME_STEP)
		{
			game.Update(TIME_STEP);
			accumulator -= TIME_STEP;
		}

		window.clear();
		window.draw(game);
		window.display();
	}

	return 0;
}
