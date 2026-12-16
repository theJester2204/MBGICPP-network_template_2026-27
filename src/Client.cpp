#include "Client.h"

Client::Client()
{

}

Client::Client(std::shared_ptr<Board> _board) : board(_board)
{

}

void Client::connect()
{
	if (socket == nullptr)
	{
		socket = std::make_unique<sf::TcpSocket>();
	}

	if (socket->connect(*sf::IpAddress::fromString("127.0.0.1"), 53000) == sf::Socket::Status::Done)
	{
		std::cout << "connected" << std::endl;
		connected = true;
	}
	else
	{
		std::cout << "failed to connect to 127.0.0.1::53000" << std::endl;
	}
}

void Client::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		sf::Packet packet = packData(str);

		if (connected)
		{
			socket->send(packet);
		}
	}
}

void Client::run()
{
	running = true;
	std::thread input_thread([&] {input(); });
	input_thread.detach();

	while (running)
	{
		char static_buffer[1028];
		while (connected)
		{
			std::size_t recieved;
			sf::Packet packet;
			sf::Socket::Status status = socket->receive(packet);

			std::string string;
			sf::Vector2f origin;
			sf::Vector2f destination;
			unpackData(packet, string, origin, destination);

			if (status == sf::Socket::Status::Disconnected)
			{
				connected = false;
				std::cout << "Clean disconnect" << std::endl;
				socket->disconnect();
				break;
			}
			else
			{
				if (string.length() > 0) std::cout << string << std::endl;

				if (origin.x >= 0 && destination.x >= 0)
				{
					std::cout << "move recieved" << std::endl;
					board->moveByCoords(origin, destination);
				}
			}
			std::cout << "move recieved" << std::endl;

		}
	}
}

sf::Packet Client::packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination) const
{
	sf::Packet packet;
	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y;
	return packet;
}

void Client::unpackData(sf::Packet _packet, std::string& _string, sf::Vector2f& _origin, sf::Vector2f& _destination)
{
	_packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y;
}
void Client::send_move(sf::Packet packet)
{
	if (connected)
	{
		socket->send(packet);
	}
}