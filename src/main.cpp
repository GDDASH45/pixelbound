#include "EntityManager.hpp"
#include "World.hpp"

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <cmath>

int main()
{
    constexpr unsigned int windowWidth = 960;
    constexpr unsigned int windowHeight = 640;
    constexpr float playerSpeed = 220.0f;

    sf::RenderWindow window(
        sf::VideoMode(windowWidth, windowHeight),
        "Pixelbound"
    );

    window.setVerticalSyncEnabled(true);

    World world(80, 60);
    EntityManager entities;

    sf::RectangleShape player(sf::Vector2f(24.0f, 28.0f));
    player.setFillColor(sf::Color(235, 220, 160));
    player.setOutlineColor(sf::Color(65, 45, 35));
    player.setOutlineThickness(2.0f);
    player.setOrigin(player.getSize() / 2.0f);
    player.setPosition(6.0f * World::TileSize, 6.0f * World::TileSize);

    // Populate the starting world with sample entities.
    entities.spawn(EntityType::Slime, {15.0f * World::TileSize, 9.0f * World::TileSize});
    entities.spawn(EntityType::Slime, {34.0f * World::TileSize, 28.0f * World::TileSize});
    entities.spawn(EntityType::NPC, {10.0f * World::TileSize, 17.0f * World::TileSize});
    entities.spawn(EntityType::Item, {12.0f * World::TileSize, 11.0f * World::TileSize});
    entities.spawn(EntityType::Item, {38.0f * World::TileSize, 34.0f * World::TileSize});

    sf::View camera(sf::FloatRect(
        0.0f,
        0.0f,
        static_cast<float>(windowWidth),
        static_cast<float>(windowHeight)
    ));

    sf::Clock clock;

    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed &&
                event.key.code == sf::Keyboard::Escape)
                window.close();

            if (event.type == sf::Event::Resized)
            {
                camera.setSize(
                    static_cast<float>(event.size.width),
                    static_cast<float>(event.size.height)
                );
            }
        }

        const float deltaTime = std::min(clock.restart().asSeconds(), 0.05f);

        sf::Vector2f direction(0.0f, 0.0f);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            direction.y -= 1.0f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            direction.y += 1.0f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            direction.x -= 1.0f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            direction.x += 1.0f;

        const float length = std::sqrt(
            direction.x * direction.x + direction.y * direction.y
        );

        if (length > 0.0f)
            direction /= length;

        const sf::Vector2f movement = direction * playerSpeed * deltaTime;

        // Resolve each axis separately so the player can slide along walls.
        player.move(movement.x, 0.0f);

        if (world.collides(player.getGlobalBounds()))
            player.move(-movement.x, 0.0f);

        player.move(0.0f, movement.y);

        if (world.collides(player.getGlobalBounds()))
            player.move(0.0f, -movement.y);

        entities.update(deltaTime);

        const sf::Vector2f playerPosition = player.getPosition();
        const sf::Vector2f halfView = camera.getSize() / 2.0f;

        const float cameraX = std::clamp(
            playerPosition.x,
            halfView.x,
            std::max(halfView.x, world.getPixelWidth() - halfView.x)
        );

        const float cameraY = std::clamp(
            playerPosition.y,
            halfView.y,
            std::max(halfView.y, world.getPixelHeight() - halfView.y)
        );

        camera.setCenter(cameraX, cameraY);

        window.clear(sf::Color(20, 24, 30));
        window.setView(camera);
        world.draw(window);
        entities.render(window);
        window.draw(player);
        window.display();
    }

    return 0;
}
