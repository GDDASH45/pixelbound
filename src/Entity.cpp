#include "Entity.hpp"

#include <algorithm>

Entity::Entity(
    EntityType type,
    sf::Vector2f position,
    sf::Vector2f size,
    sf::Color color
)
    : type(type)
{
    shape.setSize(size);
    shape.setOrigin(size / 2.0f);
    shape.setPosition(position);
    shape.setFillColor(color);
    shape.setOutlineColor(sf::Color(35, 30, 25));
    shape.setOutlineThickness(1.0f);
}

void Entity::update(float deltaTime)
{
    if (alive)
        shape.move(velocity * deltaTime);
}

void Entity::render(sf::RenderTarget& target) const
{
    if (alive)
        target.draw(shape);
}

void Entity::setPosition(sf::Vector2f position)
{
    shape.setPosition(position);
}

void Entity::setVelocity(sf::Vector2f value)
{
    velocity = value;
}

void Entity::move(sf::Vector2f offset)
{
    shape.move(offset);
}

void Entity::takeDamage(int amount)
{
    if (!alive || amount <= 0)
        return;

    health = std::max(0, health - amount);

    if (health == 0)
        kill();
}

void Entity::heal(int amount)
{
    if (alive && amount > 0)
        health = std::min(maxHealth, health + amount);
}

void Entity::kill()
{
    alive = false;
    velocity = {0.0f, 0.0f};
}

EntityType Entity::getType() const { return type; }
sf::Vector2f Entity::getPosition() const { return shape.getPosition(); }
sf::Vector2f Entity::getVelocity() const { return velocity; }
sf::FloatRect Entity::getBounds() const { return shape.getGlobalBounds(); }
int Entity::getHealth() const { return health; }
int Entity::getMaxHealth() const { return maxHealth; }
bool Entity::isAlive() const { return alive; }

void Entity::setMaxHealth(int value)
{
    maxHealth = std::max(1, value);
    health = std::min(health, maxHealth);
}

void Entity::setHealth(int value)
{
    health = std::clamp(value, 0, maxHealth);
    if (health == 0)
        kill();
}
