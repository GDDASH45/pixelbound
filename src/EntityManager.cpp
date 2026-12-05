#include "EntityManager.hpp"

#include <algorithm>
#include <limits>

Entity& EntityManager::spawn(EntityType type, sf::Vector2f position)
{
    sf::Vector2f size(32.0f, 32.0f);
    sf::Color color = sf::Color::White;

    switch (type)
    {
        case EntityType::Player:
            color = sf::Color(235, 220, 160);
            break;
        case EntityType::Slime:
            size = {28.0f, 24.0f};
            color = sf::Color(80, 210, 100);
            break;
        case EntityType::NPC:
            size = {28.0f, 32.0f};
            color = sf::Color(80, 140, 240);
            break;
        case EntityType::Item:
            size = {16.0f, 16.0f};
            color = sf::Color(240, 210, 60);
            break;
    }

    auto entity = std::make_unique<Entity>(type, position, size, color);
    Entity& reference = *entity;
    entities.push_back(std::move(entity));
    return reference;
}

void EntityManager::update(float deltaTime)
{
    for (auto& entity : entities)
        entity->update(deltaTime);

    removeDead();
}

void EntityManager::render(sf::RenderTarget& target) const
{
    for (const auto& entity : entities)
        entity->render(target);
}

void EntityManager::removeDead()
{
    entities.erase(
        std::remove_if(
            entities.begin(), entities.end(),
            [](const std::unique_ptr<Entity>& entity)
            {
                return !entity->isAlive();
            }
        ),
        entities.end()
    );
}

void EntityManager::clear()
{
    entities.clear();
}

std::size_t EntityManager::count() const
{
    return entities.size();
}

std::size_t EntityManager::count(EntityType type) const
{
    return static_cast<std::size_t>(std::count_if(
        entities.begin(), entities.end(),
        [type](const std::unique_ptr<Entity>& entity)
        {
            return entity->getType() == type;
        }
    ));
}

Entity* EntityManager::get(std::size_t index)
{
    return index < entities.size() ? entities[index].get() : nullptr;
}

const Entity* EntityManager::get(std::size_t index) const
{
    return index < entities.size() ? entities[index].get() : nullptr;
}

Entity* EntityManager::findNearest(sf::Vector2f position, EntityType type)
{
    Entity* nearest = nullptr;
    float nearestDistanceSquared = std::numeric_limits<float>::max();

    for (auto& entity : entities)
    {
        if (!entity->isAlive() || entity->getType() != type)
            continue;

        const sf::Vector2f delta = entity->getPosition() - position;
        const float distanceSquared =
            delta.x * delta.x + delta.y * delta.y;

        if (distanceSquared < nearestDistanceSquared)
        {
            nearestDistanceSquared = distanceSquared;
            nearest = entity.get();
        }
    }

    return nearest;
}
