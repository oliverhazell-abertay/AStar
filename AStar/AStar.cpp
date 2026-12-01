#include <SFML/Graphics.hpp>
#include "application.h"
#include "node.h"

int main()
{
    // Main window
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "A* Pathfinding");
    window.setFramerateLimit(60);
    // Debug window
    sf::RenderWindow debugWindow(sf::VideoMode(WINDOW_WIDTH/3, WINDOW_HEIGHT/2), "A* Debug");
    debugWindow.setFramerateLimit(60);
    debugWindow.setPosition(sf::Vector2i(2000, 300));

    Application application;
    application.Init(&window, &debugWindow);

    while (window.isOpen())
    {
        application.Update();
    }

    return 0;
}