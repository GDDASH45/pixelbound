#pragma once

#include <SFML/Graphics.hpp>

#include <vector>

class World
{
public:
    static constexpr int TileSize = 32;

    World(int width, int height);

    void generate();
    void draw(sf::RenderTarget& target) const;

    bool collides(const sf::FloatRect& bounds) const;

    int getWidth() const;
    int getHeight() const;
    float getPixelWidth() const;
    float getPixelHeight() const;

private:
    enum class Tile
    {
        Grass,
        Dirt,
        Water,
        Stone
    };

    int width;
    int height;
    std::vector<Tile> tiles;
    sf::VertexArray vertices;

    Tile& at(int x, int y);
    Tile at(int x, int y) const;
    void setTile(int x, int y, Tile tile);
    void rebuildMesh();
};
