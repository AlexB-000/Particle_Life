#include <SFML/Graphics.hpp>
#include <iostream>
#include <random>
#include <vector>
#include <fstream>
#include <iomanip>

#include "configuration.hpp"
#include "simulation.hpp"
#include "events.hpp"

int32_t intFromString(const char* adr){
    int32_t n = 0;
    std::vector<int32_t> digits;
    while (*adr){
        digits.push_back(*adr - 48);
        adr++;
    }
    for (uint32_t d = 0; d < digits.size(); d++){
        int32_t contribution = digits[d];
        for (uint32_t i = 0; i < digits.size() - 1 - d; i++){
            contribution *= 10;
        }
        n += contribution;
    }
    return n;
}

void show_rules(const std::vector<std::vector<float>> & rules){
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Rules:" << std::endl;
    for (uint32_t i = 0; i < rules.size(); i++){
        for (uint32_t j = 0; j < rules[i].size(); j++){
            std::cout << rules[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

std::vector<std::vector<float>> rulesFromFile(const char* filename){
    std::vector<std::vector<float>> rules;
    std::ifstream file(filename);
    if (!file.is_open()){
        std::cerr << "Error opening file: " << filename << std::endl;
        return rules;
    }
    std::string line;
    while (std::getline(file, line)){
        std::istringstream iss(line);
        std::vector<float> row;
        float value;
        while (iss >> value){
            row.push_back(value);
        }
        rules.push_back(row);
    }
    file.close();
    return rules;
}

int main(int argc, char* argv[]){
    auto window = sf::RenderWindow{sf::VideoMode(conf::window_size), "Particle Life", sf::Style::Default};
    window.setFramerateLimit(conf::max_framerate);

    Simulation simulation {conf::types};
    simulation.setQuantities(conf::quantity);

    int32_t seed;
    if (argc > 1){
        if (argv[1] == std::string("--file")){
            simulation.rules = rulesFromFile(argv[2]);
        } else {
            seed = intFromString(argv[1]);
            std::cout<< "Seed: " << seed << std::endl;
            simulation.generateRules(seed);
        }
    } else {
        std::random_device rd;
        seed = rd();
        std::cout<< "Seed: " << seed << std::endl;
        simulation.generateRules(seed);
    }

    simulation.populate();

    show_rules(simulation.rules);

    Render render(simulation);

    bool running = false;
    while (window.isOpen())
    {
        processEvents(window, simulation, render, running);

        if (running){
            // Update objects
            simulation.step(conf::dt);
        }

        // Rendering
        window.clear();
        render.draw(window);
        window.display();
    }
}