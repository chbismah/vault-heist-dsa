#include <SFML/Graphics.hpp>
#include <SFML/Config.hpp>
#include <iostream>

int main()
{
    // Print the installed SFML version to the console
    std::cout << "SFML Version: "
        << SFML_VERSION_MAJOR << "."
        << SFML_VERSION_MINOR << "."
        << SFML_VERSION_PATCH << std::endl;

    // Create a 400x400 window to test graphics & window modules
    sf::RenderWindow window(sf::VideoMode(400, 400), "SFML 2.6.2 Test");

    // Create a green circle shape
    sf::CircleShape shape(150.f);
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(50.f, 50.f);

    // Main loop
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color::Black);
        window.draw(shape);
        window.display();
    }

    return 0;
}
