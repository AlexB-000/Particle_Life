#include "events.hpp"

void processEvents(sf::Window & window, Simulation& simulation, Render& render, bool & running){
    while (const std::optional event = window.pollEvent())
    {   
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                window.close();
            else if (keyPressed->scancode == sf::Keyboard::Scancode::Space)
                running = !running;
        }
        else if (const auto* mouseWheelScroll = event -> getIf<sf::Event::MouseWheelScrolled>()) {
            // get the local mouse position (relative to the window)
            sf::Vector2i localPosition = sf::Mouse::getPosition(window);

            sf::Vector2f worldPosition = (sf::Vector2f(localPosition) - render.shift) / render.scale;
            
            // Zoom in or out
            render.scale *= pow(conf::zoom_sensitivity, mouseWheelScroll->delta);
            if (render.scale <= 1){
                render.scale = 1;
            }
            // Adjust the camera shift based on the mouse position
            render.shift =  sf::Vector2f(localPosition) - worldPosition * render.scale;
        }
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        render.shift.x += conf::move_sensitivity;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        render.shift.x -= conf::move_sensitivity;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        render.shift.y += conf::move_sensitivity;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        render.shift.y -= conf::move_sensitivity;
    }
}