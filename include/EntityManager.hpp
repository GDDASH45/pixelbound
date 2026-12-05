#pragma once

#include "Entity.hpp"

#include <cstddef>
#include <memory>
#include <vector>

class EntityManager
{
public:
    Entity& spawn(EntityType type, sf::Vector2f position);

    void update(float deltaTime);
    void render(sf::RenderTarget& target) const;
    void removeDead();
    void clear();

    std::size_t count() const;
    std::size_t count(EntityType type) const;

    Entity* get(std::size_t index);
    const Entity* get(std::size_t index) const;

    Entity* findNearest(sf::Vector2f position, EntityType type);

private:
    std::vector<std::unique_ptr<Entity>> entities;
};
