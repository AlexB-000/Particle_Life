#pragma once
#include <SFML/Graphics.hpp>

namespace conf
{
//Window configuration
sf::Vector2u const window_size = {1600, 900};
sf::Vector2f const window_size_f = static_cast<sf::Vector2f>(window_size);

uint32_t const max_framerate = 60;
float const dt = 10.0f / static_cast<float>(max_framerate);

constexpr uint32_t types = 50;
constexpr uint32_t total_quantity = 3000;
constexpr uint32_t quantity = total_quantity / types;

constexpr float k_friction = 0.95f;
constexpr float repulsion = 10.0f;
constexpr float interactions_dist[3] {10.0f, 30.0f, 60.0f};

constexpr float particle_size = 2.0f;

constexpr float zoom_sensitivity = 1.1f; // zoom factor per mouse wheel notch
constexpr unsigned int qtree_capacity = 32;
constexpr bool draw_quad_tree = false;
}