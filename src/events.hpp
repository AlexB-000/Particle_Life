#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "particle.hpp"
#include "configuration.hpp"
#include "simulation.hpp"
#include "render.hpp"

void processEvents(sf::Window & window, Simulation& simulation, Render& render, bool & running);