#include "utils.hpp"

float norme(sf::Vector2f vector){
    return std::sqrt(vector.x * vector.x + vector.y * vector.y);
}

sf::Color wheelColor(int n){
    int r, g, b;
    if (n < 20){
        r = 255;
        g = static_cast<float>(n%20)/20 * 255;
        b = 0;
    }
    else if (20 <= n && n < 40){
        r = 255 - static_cast<float>(n%20)/20 * 255;
        g = 255;
        b = 0;
    } else if (40 <= n && n < 60){
        r = 0;
        g = 255;
        b = static_cast<float>(n%20)/20 * 255;
    } else if (60 <= n && n < 80){
        r = 0;
        g = 255 - static_cast<float>(n%20)/20 * 255;
        b = 255;
    } else if (80 <= n && n < 100){
        r = static_cast<float>(n%20)/20 * 255;
        g = 0;
        b = 255;
    } else if (100 <= n && n < 120){
        r = 255;
        g = 0;
        b = 255 - static_cast<float>(n%20)/20 * 255;
    }
    return sf::Color(r, g, b);
}