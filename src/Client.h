#pragma once

#include <SFML/Network.hpp>
#include <thread>
#include <atomic>
#include <iostream>

class Client
{
public:
	void connect();
	void input();
	void run();
	std::atomic<bool> running = false;
	std::atomic<bool> connected = false;
private:
	std::unique_ptr<sf::TcpSocket> socket;
};