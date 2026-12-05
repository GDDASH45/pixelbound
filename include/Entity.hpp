#pragma once

#include <SFML/Graphics.hpp>

enum class EntityType
{
    Player,
    Slime,
    NPC,
    Item
};

class Entity
{
public:
    Entity(EntityType type, sf::Vector2f position,
           sf::Vector2f size, sf::Color color);
    virtual ~Entity() = default;

    virtual void update(float deltaTime);
    virtual void render(sf::RenderTarget& target) const;

    void setPosition(sf::Vector2f position);
    void setVelocity(sf::Vector2f velocity);
    void move(sf::Vector2f offset);

    void takeDamage(int amount);
    void heal(int amount);
    void kill();

    EntityType getType() const;
    sf::Vector2f getPosition() const;
    sf::Vector2f getVelocity() const;
    sf::FloatRect getBounds() const;

    int getHealth() const;
    int getMaxHealth() const;
    bool isAlive() const;

    void setMaxHealth(int health);
    void setHealth(int health);

protected:
    EntityType type;
    sf::RectangleShape shape;
    sf::Vector2f velocity{0.0f, 0.0f};
    int health = 100;
    int maxHealth = 100;
    bool alive = true;
};
