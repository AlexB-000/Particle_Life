#pragma once
#include <SFML/Graphics.hpp>
#include <random>
#include <vector>
#include "configuration.hpp"
#include "particle.hpp"
#include "utils.hpp"
#include "quadTree.hpp"

struct Simulation{
    uint32_t types;
    std::vector<uint32_t> quantity;
    std::vector<sf::Color> colors;
    std::vector<std::vector< float >> rules;

    std::vector<Particle> particles;
    QuadTree qtree;

    Simulation(uint32_t types): types(types) {
        quantity = std::vector<uint32_t>(types, 0);
        colors = std::vector<sf::Color>(types);

        for (uint32_t t = 0; t < types; t++){
            colors[t] = wheelColor(t / static_cast<float>(types) * 120);
        }

        qtree = QuadTree({{0, 0}, conf::window_size_f}, conf::qtree_capacity);
    }

    void setQuantities(uint32_t n){
        quantity = std::vector<uint32_t>(types, n);
    }

    void generateRules(int32_t seed){
        std::mt19937 gen(seed);
        std::uniform_real_distribution dis(-1.0f, 1.0f);
        rules.resize(types, std::vector(types, 0.0f));
        for (uint32_t i = 0; i < types; i++){
            for (uint32_t j = 0; j < types; j++){
                rules[i][j] = dis(gen);
            }
        }
    }

    void populate(){
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution dis_x(0.0f, static_cast<float>(conf::window_size.x));
        std::uniform_real_distribution dis_y(0.0f, static_cast<float>(conf::window_size.y));

        particles.clear();
        for (uint32_t t = 0; t < types; t++){
            for (uint32_t i = 0; i < quantity[t]; i++){
                sf::Vector2f pos {dis_x(gen), dis_y(gen)};
                particles.push_back({pos, t});
            }
        }
        updateTree();
    }

    void interaction(Particle & part1, Particle & part2){
        float d = norme(part1.pos - part2.pos); // convert to meters
        if (d == 0.0f) return; // Avoid division by zero
        sf::Vector2f u = (part2.pos - part1.pos)/d;

        float forceMagnitude;
        if (d <= conf::interactions_dist[0])
            forceMagnitude = conf::repulsion * (1.0f - d/conf::interactions_dist[0]);

        else if (d <= conf::interactions_dist[1])
            forceMagnitude = rules[part1.type][part2.type] *
                (d - conf::interactions_dist[0]) / (conf::interactions_dist[1] - conf::interactions_dist[0]);

        else if (d <= conf::interactions_dist[2])
            forceMagnitude = rules[part1.type][part2.type] * ( 1.0f -
                (d - conf::interactions_dist[1]) / (conf::interactions_dist[2] - conf::interactions_dist[1]));
        else return;
        
        sf::Vector2f force = forceMagnitude * u;
#pragma omp critical
        part1.acc -= force;
    }

    void solveInteractions(){
        #pragma omp parallel for
        for (int i=0; i < particles.size(); i++){
            Particle & part1 = particles[i];

            Rect range{ part1.pos - sf::Vector2f{conf::interactions_dist[2], conf::interactions_dist[2]},
                        {conf::interactions_dist[2] * 2, conf::interactions_dist[2] * 2} };

            std::vector<Point> points;
            points = qtree.query(range, points);
            
            for (int j=0; j < points.size(); j++){
                uint32_t idx = points[j].n;
                if (i == idx) continue;
                Particle & part2 = particles[idx];
                interaction(part1, part2);
            }
        }
    }

    void applyBoundaryConditions(Particle & particle){
        if (particle.pos.x >= conf::wall_thickness*2.0f && particle.pos.x <= conf::window_size_f.x - conf::wall_thickness*2.0f &&
            particle.pos.y >= conf::wall_thickness*2.0f && particle.pos.y <= conf::window_size_f.y - conf::wall_thickness*2.0f){
            return;
        }

        if (particle.pos.x >= conf::window_size_f.x - conf::wall_thickness)
            particle.acc.x += conf::wall_force * (conf::window_size_f.x - conf::wall_thickness - particle.pos.x );
            if (particle.pos.x >= conf::window_size_f.x && particle.speed.x > 0){
                particle.speed.x = - particle.speed.x;
            }
        else if (particle.pos.x < conf::wall_thickness)
            particle.acc.x += conf::wall_force * (conf::wall_thickness - particle.pos.x);
            if (particle.pos.x < 0 && particle.speed.x < 0){
                particle.speed.x = - particle.speed.x;
            }

        if (particle.pos.y >= conf::window_size_f.y - conf::wall_thickness)
            particle.acc.y += conf::wall_force * (conf::window_size_f.y - conf::wall_thickness - particle.pos.y);
            if (particle.pos.y >= conf::window_size_f.y && particle.speed.y > 0){
                particle.speed.y = - particle.speed.y;
            }
        else if (particle.pos.y < conf::wall_thickness)
            particle.acc.y += conf::wall_force * (conf::wall_thickness - particle.pos.y);
            if (particle.pos.y < 0 && particle.speed.y < 0){
                particle.speed.y = - particle.speed.y;
            }

        // corners (avoid getting stuck)
        for (uint32_t i = 0; i < 4; i++){
            sf::Vector2f corner;
            if (i == 0) corner = {0, 0};
            else if (i == 1) corner = {conf::window_size_f.x, 0};
            else if (i == 2) corner = {conf::window_size_f.x, conf::window_size_f.y};
            else corner = {0, conf::window_size_f.y};

            sf::Vector2f diff = particle.pos - corner;
            float dist = norme(diff);
            if (dist < conf::wall_thickness*2){
                sf::Vector2f u = diff / dist;
                particle.acc += conf::wall_force * (conf::wall_thickness*2 - dist) * u;
            }
        }
    }

    void applyBoundaryConditions(){
#pragma omp parallel for
        for (uint32_t i = 0; i < particles.size(); i++) {
            applyBoundaryConditions(particles[i]);
        }
    }

    void updatePositions(float dt){
        // update positions of particles
#pragma omp parallel for
        for (uint32_t i = 0; i < particles.size(); i++) {
            Particle & particle = particles[i];
            particle.speed *= conf::k_friction;
            particle.half_speed = particle.speed + particle.acc * dt / 2.0f;
            particle.pos = particle.pos + particle.half_speed * dt;
            particle.acc = {0.0f, 0.0f};
        }
    }

    void updateTree(){
        // Clear the QuadTree and reinsert all objects
        qtree.clear();
        for (int i = 0; i < particles.size(); i++) {
            qtree.insert(Point{particles[i].pos, i});
        }
    }

    void step(float dt){
        solveInteractions();
#pragma omp parallel for
        for (uint32_t i = 0; i < particles.size(); i++) {
            Particle & particle = particles[i];
            if (particle.initialized)
                particle.speed = particle.half_speed + particle.acc * dt / 2.0f;
            else {
                particle.half_speed = particle.speed - particle.acc * dt / 2.0f;
                particle.initialized = true;
            }
        }
        applyBoundaryConditions();
        updatePositions(dt);
        updateTree();
    }
};