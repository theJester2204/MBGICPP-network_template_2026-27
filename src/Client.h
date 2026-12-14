#pragma once

#include <SFML/Network.hpp>
#include <thread>
#include <atomic>
#include <iostream>
#include "Board.h"

class Client
{
public:
	Client();
	Client(std::shared_ptr<Board> _board);
	void connect();
	void input();
	void run();
	std::atomic<bool> running = false;
	std::atomic<bool> connected = false;

	void send_move(sf::Packet packet);

	sf::Packet packData(std::string _string = "", sf::Vector2f _origin = {-1, -1}, sf::Vector2f _destination = { -1, -1 }) const;
	void unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination);

	std::shared_ptr<Board> board;
private:
	std::unique_ptr<sf::TcpSocket> socket;
};