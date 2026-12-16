
#pragma once

#include <SFML/Graphics.hpp>
#include "Board.h"
#include "Server.h"
#include "Client.h"
#include "Move.h"

class Game
{
 public:
	Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render();
	void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
	void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
	void keyPressed(const sf::Event::KeyPressed* event);
	void keyReleased(const sf::Event::KeyReleased* event);
	void mouseMoved(const sf::Event::MouseMoved* event);

	std::unique_ptr<Server> server;
	std::unique_ptr<Client> client;

	int players_joined = 0;

	sf::Font Font;
	sf::Text Host_Button = sf::Text(Font, "NULL", 35);
	sf::Text Join_Button = sf::Text(Font, "NULL", 35);

	enum states { MENU, GAME };
	states game_state = MENU;

 private:
	sf::RenderWindow& window;

	std::shared_ptr<Board> board;
};

