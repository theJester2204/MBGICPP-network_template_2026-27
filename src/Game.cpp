
#include "Game.h"
#include "Tile.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init();   

    if (!Font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
    {
        std::cout << "font did not load \n";
    }

    // Host Button
    Host_Button = (sf::Text(Font, "Host Game", 70));
    Host_Button.setFillColor(sf::Color::White);
    Host_Button.setPosition({ float(2 * window.getSize().x / 3), 100.f });


    // Join Button
    Join_Button = (sf::Text(Font, "Join Game", 70));
    Join_Button.setFillColor(sf::Color::White);
    Join_Button.setPosition({ float(2 * window.getSize().x / 3), 250.f });


    return true;
}

void Game::update(float dt)
{
    std::vector<Move> moves = board->update();
    if (!moves.empty())
    {
        std::cout << "move sent" << std::endl;
        if (server != nullptr)
        {
            sf::Packet packet = server->packData("", moves.back().origin, moves.back().destination);
            server->send_move(packet);
        }
        if (client != nullptr)
        {
            sf::Packet packet = client->packData("", moves.back().origin, moves.back().destination);
            client->send_move(packet);
        }
    }
}

void Game::render()
{
    board->render();    
    window.draw(Join_Button);
    window.draw(Host_Button);
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    sf::Vector2f click = static_cast<sf::Vector2f>(event->position);

    board->mouseButtonPressed(event);
    if (game_state == MENU)
    {
        if (Host_Button.getGlobalBounds().contains(click))
        {
            game_state = GAME;
            std::cout << "Creating server" << std::endl;
            server = std::make_unique<Server>();
            server->init();
            server->board = board;
            std::thread run_thread([&] {server->run(); });
            run_thread.detach();
        }
        else if (Join_Button.getGlobalBounds().contains(click))
        {
            game_state = GAME;
            std::cout << "Attempting to connect to server" << std::endl;
            client = std::make_unique<Client>();
            client->connect();
            client->board = board;
            std::thread run_thread([&] {client->run(); });
            run_thread.detach();
            board->player_number = 1;
        }
    }
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}




