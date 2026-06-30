#pragma once
#include <SFML/Graphics.hpp>

struct Particle{
    sf::Vector2f pos;
    unsigned int type;
    sf::Vector2f speed = {0.0f, 0.0f};
    sf::Vector2f half_speed{0, 0};
    sf::Vector2f acc = {0.0f, 0.0f};

    bool initialized = false;
};