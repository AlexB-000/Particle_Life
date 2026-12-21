#pragma once
#include <SFML/Graphics.hpp>

namespace conf
{
//Window configuration
sf::Vector2u const window_size = {1700, 900};
sf::Vector2f const window_size_f = static_cast<sf::Vector2f>(window_size);

uint32_t const max_framerate = 120;
float const dt = 16.0f / static_cast<float>(max_framerate);

constexpr uint32_t types = 20;
constexpr uint32_t total_quantity = 4000;
constexpr uint32_t quantity = total_quantity / types;

constexpr float k_friction = 0.95f;
constexpr float repulsion = 10.0f;
constexpr float interactions_dist[3] {16.0f, 32.0f, 64.0f};

#ifdef CYCLIC
constexpr bool cyclic = true;
#else
constexpr bool cyclic = false;
#endif

constexpr float wall_thickness = 32.0f;
constexpr float wall_force = 5.0f;

constexpr float particle_size = 2.0f;

constexpr float zoom_sensitivity = 1.1f; // zoom factor per mouse wheel notch
constexpr float move_sensitivity = 10.0f; // zoom factor per mouse wheel notch
constexpr unsigned int qtree_capacity = 32;
constexpr bool draw_quad_tree = false;
}