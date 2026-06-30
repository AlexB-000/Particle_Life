#pragma once
#include <SFML/Graphics.hpp>
#include "particle.hpp"
#include "configuration.hpp"
#include "simulation.hpp"

class Render{
    sf::Font font{"fonts/LiberationSans-Regular.ttf"};

    sf::Clock clock;
    int frameCount = 0;
    int currentFrameCount = 0;
public:
    Render(class Simulation& simulation_) : simulation(simulation_) {}

    void draw(sf::RenderWindow & window){
        // Rendering
        window.clear();

        for (int i=0; i < simulation.particles.size(); i++){
            const Particle& particle = simulation.particles[i];

            sf::CircleShape shape{conf::particle_size*scale};

            shape.setOrigin({conf::particle_size*scale, conf::particle_size*scale});

            sf::Vector2f pos = particle.pos*scale + shift;
            shape.setPosition(pos);

            sf::Color color = simulation.colors[particle.type];

            shape.setFillColor(color);
            window.draw(shape);
        }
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
        
        window.display();
    }
private:
    Simulation& simulation;

public:
    float scale = 1.0f;
    sf::Vector2f shift = {0, 0}  ; // shift in pixels
};
