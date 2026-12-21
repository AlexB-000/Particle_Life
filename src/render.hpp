#pragma once
#include <SFML/Graphics.hpp>
#include "particle.hpp"
#include "configuration.hpp"
#include "simulation.hpp"

class Render{
    sf::Font font{"fonts/LiberationSans-Regular.ttf"};

    Simulation& simulation;

    sf::Clock clock;
    int frameCount = 0;
    int currentFrameCount = 0;

    sf::Texture circleTex;
    sf::VertexArray vertices;
public:
    Render(class Simulation& simulation_)
        : simulation(simulation_),
          vertices(sf::PrimitiveType::Triangles, simulation_.particles.size() * 6)
    {
        // Create a circle texture once at startup
        sf::Vector2u texSize {64, 64};
        sf::RenderTexture renderTex(texSize);
        renderTex.clear(sf::Color::Transparent);

        sf::CircleShape templateCircle(texSize.x / 2.0f);
        templateCircle.setFillColor(sf::Color::White);
        renderTex.draw(templateCircle);
        renderTex.display();
        circleTex = renderTex.getTexture();

        // Allocate 6 vertices (2 triangles) per circle
        const float texMax = static_cast<float>(texSize.x);

        // Pre-populate static texture coordinates and colors once
        for (size_t i = 0; i < simulation.particles.size(); ++i) {
            size_t idx = i * 6;
            // Triangle 1: Top-Left, Top-Right, Bottom-Right
            vertices[idx + 0].texCoords = { 0.f,    0.f };
            vertices[idx + 1].texCoords = { texMax, 0.f };
            vertices[idx + 2].texCoords = { texMax, texMax };
            // Triangle 2: Top-Left, Bottom-Right, Bottom-Left
            vertices[idx + 3].texCoords = { 0.f,    0.f };
            vertices[idx + 4].texCoords = { texMax, texMax };
            vertices[idx + 5].texCoords = { 0.f,    texMax };

            for (size_t v = 0; v < 6; ++v) {
                vertices[idx + v].color = simulation.colors[simulation.particles[i].type];
            }
        }
    }

    void draw(sf::RenderWindow & window){
        // Rendering
        constexpr float diameter = conf::particle_size * 2.0f;

        for (size_t i = 0; i < simulation.particles.size(); ++i) {
            uint32_t idx = i * 6;
            sf::Vector2f topLeft;
            if (conf::cyclic){
                topLeft = simulation.particles[i].pos + shift/scale
                    - sf::Vector2f{conf::particle_size, conf::particle_size};

                while (topLeft.x < 0)
                    topLeft.x += conf::window_size_f.x;
                while (topLeft.x >= conf::window_size_f.x)
                    topLeft.x -= conf::window_size_f.x;

                while (topLeft.y < 0)
                    topLeft.y += conf::window_size_f.y;
                while (topLeft.y >= conf::window_size_f.y)
                    topLeft.y -= conf::window_size_f.y;

                topLeft *= scale;
            } else {
                topLeft = simulation.particles[i].pos + shift
                    - sf::Vector2f{conf::particle_size, conf::particle_size};
            }

            sf::Vector2f topRight = topLeft +
                sf::Vector2f{diameter * scale, 0.0f};
            sf::Vector2f bottomLeft = topLeft +
                sf::Vector2f{0.0f, diameter * scale};
            sf::Vector2f bottomRight = topLeft +
                sf::Vector2f{diameter * scale, diameter * scale};
            // Triangle 1
            vertices[idx + 0].position = topLeft;
            vertices[idx + 1].position = topRight;
            vertices[idx + 2].position = bottomRight;
            // Triangle 2
            vertices[idx + 3].position = topLeft;
            vertices[idx + 4].position = bottomRight;
            vertices[idx + 5].position = bottomLeft;
        }
        // Render all particles in one draw call
        window.draw(vertices, &circleTex);

        if(conf::draw_quad_tree) simulation.qtree.draw(window);

        if (clock.getElapsedTime().asSeconds() >= 1.0f){
            frameCount = currentFrameCount;
            currentFrameCount = 0;
            clock.restart();
        } else {
            currentFrameCount++;
        }
        sf::Text text {
            font,
            "fps: " + std::to_string(frameCount),
            12
        };
        text.setFillColor(sf::Color::White);
        text.setPosition({10, static_cast<float>(conf::window_size.y) - 20});
        window.draw(text);
    }

public:
    float scale = 1.0f;
    sf::Vector2f shift = {0, 0}  ; // shift in pixels
};
