#include "World.hpp"

#include <algorithm>
#include <cmath>

World::World(int width, int height)
    : width(width),
      height(height),
      tiles(static_cast<std::size_t>(width * height), Tile::Grass),
      vertices(sf::Quads)
{
    generate();
}

World::Tile& World::at(int x, int y)
{
    return tiles[static_cast<std::size_t>(y * width + x)];
}

World::Tile World::at(int x, int y) const
{
    return tiles[static_cast<std::size_t>(y * width + x)];
}

void World::setTile(int x, int y, Tile tile)
{
    if (x < 0 || y < 0 || x >= width || y >= height)
        return;

    at(x, y) = tile;
}

void World::generate()
{
    std::fill(tiles.begin(), tiles.end(), Tile::Grass);

    // A solid stone border keeps the player inside the generated world.
    for (int x = 0; x < width; ++x)
    {
        setTile(x, 0, Tile::Stone);
        setTile(x, height - 1, Tile::Stone);
    }

    for (int y = 0; y < height; ++y)
    {
        setTile(0, y, Tile::Stone);
        setTile(width - 1, y, Tile::Stone);
    }

    // A small pond in the eastern part of the map.
    for (int y = 12; y < 21; ++y)
    {
        for (int x = 20; x < 29; ++x)
        {
            const int dx = x - 24;
            const int dy = y - 16;

            if (dx * dx + dy * dy <= 22)
                setTile(x, y, Tile::Water);
        }
    }

    // A winding dirt trail across the map.
    for (int x = 3; x < width - 3; ++x)
    {
        const int centerY = height / 2 + static_cast<int>(3.0 * std::sin(x * 0.12));

        for (int offset = -1; offset <= 1; ++offset)
            setTile(x, centerY + offset, Tile::Dirt);
    }

    // Deterministic stone patches make each generated map reproducible.
    for (int y = 4; y < height - 4; ++y)
    {
        for (int x = 4; x < width - 4; ++x)
        {
            if (x < 13 && y < 13)
                continue;

            const unsigned int noise =
                static_cast<unsigned int>(x * 73856093u) ^
                static_cast<unsigned int>(y * 19349663u);

            if (noise % 97u == 0u && at(x, y) == Tile::Grass)
                setTile(x, y, Tile::Stone);
        }
    }

    // Keep the starting area clear.
    for (int y = 3; y < 9; ++y)
    {
        for (int x = 3; x < 9; ++x)
            setTile(x, y, Tile::Grass);
    }

    rebuildMesh();
}

void World::rebuildMesh()
{
    vertices.clear();
    vertices.resize(static_cast<std::size_t>(width * height * 4));

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            sf::Color color;

            switch (at(x, y))
            {
                case Tile::Grass:
                    color = sf::Color(75, 145, 72);
                    break;
                case Tile::Dirt:
                    color = sf::Color(145, 105, 65);
                    break;
                case Tile::Water:
                    color = sf::Color(45, 115, 190);
                    break;
                case Tile::Stone:
                    color = sf::Color(95, 100, 110);
                    break;
            }

            const float left = static_cast<float>(x * TileSize);
            const float top = static_cast<float>(y * TileSize);
            const float right = left + TileSize;
            const float bottom = top + TileSize;
            const std::size_t index =
                static_cast<std::size_t>((y * width + x) * 4);

            vertices[index + 0].position = sf::Vector2f(left, top);
            vertices[index + 1].position = sf::Vector2f(right, top);
            vertices[index + 2].position = sf::Vector2f(right, bottom);
            vertices[index + 3].position = sf::Vector2f(left, bottom);

            for (std::size_t corner = 0; corner < 4; ++corner)
                vertices[index + corner].color = color;
        }
    }
}

void World::draw(sf::RenderTarget& target) const
{
    target.draw(vertices);
}

bool World::collides(const sf::FloatRect& bounds) const
{
    if (bounds.width <= 0.0f || bounds.height <= 0.0f)
        return true;

    const int left = static_cast<int>(std::floor(bounds.left / TileSize));
    const int top = static_cast<int>(std::floor(bounds.top / TileSize));
    const int right = static_cast<int>(
        std::floor((bounds.left + bounds.width - 0.001f) / TileSize));
    const int bottom = static_cast<int>(
        std::floor((bounds.top + bounds.height - 0.001f) / TileSize));

    for (int y = top; y <= bottom; ++y)
    {
        for (int x = left; x <= right; ++x)
        {
            if (x < 0 || y < 0 || x >= width || y >= height)
                return true;

            // Water is walkable; only stone blocks movement.
            if (at(x, y) == Tile::Stone)
                return true;
        }
    }

    return false;
}

int World::getWidth() const
{
    return width;
}

int World::getHeight() const
{
    return height;
}

float World::getPixelWidth() const
{
    return static_cast<float>(width * TileSize);
}

float World::getPixelHeight() const
{
    return static_cast<float>(height * TileSize);
}
