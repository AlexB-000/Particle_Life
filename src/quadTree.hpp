#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

struct Point{
    sf::Vector2f position;
    int n;

    Point(sf::Vector2f inPosition, int number);
};

struct Rect{
    sf::Vector2f position;
    sf::Vector2f dimensions;

    Rect(sf::Vector2f inPosition, sf::Vector2f inDimensions);

    bool contains(Point p);
    bool intersects(Rect rect);
};

class QuadTree{
    Rect boundary;
    int capacity;
    std::vector <Point> points {};
    bool divided = false;

    void subdivise();

    // Subdivided quadrants
    std::unique_ptr<QuadTree> NW, NE, SW, SE;

public:
    QuadTree(): boundary{{0, 0}, {0, 0}}, capacity{0} {}
    
    QuadTree(Rect inBoundary, int inCapacity);
    void insert(Point point);
    void clear();
    std::vector<Point> query(Rect range, std::vector<Point> & foundPoints);

    void draw(sf::RenderWindow & window);
};