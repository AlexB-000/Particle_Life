#include "quadTree.hpp"

Point::Point(sf::Vector2f inPosition, int number): position(inPosition), n(number) {}

Rect::Rect(sf::Vector2f inPosition, sf::Vector2f inDimensions): position(inPosition), dimensions(inDimensions) {}

bool Rect::contains(Point p) {
    return (p.position.x >= position.x && p.position.x <= position.x + dimensions.x &&
            p.position.y >= position.y && p.position.y <= position.y + dimensions.y);
}

bool Rect::intersects(Rect rect) {
    return (rect.position.x <= position.x + dimensions.x &&
            rect.position.x + rect.dimensions.x >= position.x &&
            rect.position.y <= position.y + dimensions.y &&
            rect.position.y + rect.dimensions.y >= position.y);
}

QuadTree::QuadTree(Rect inBoundary, int inCapacity): boundary(inBoundary), capacity(inCapacity) {}

void QuadTree::subdivise(){
    float x = boundary.position.x;
    float y = boundary.position.y;
    float w = boundary.dimensions.x;
    float h = boundary.dimensions.y;

    sf::Vector2f dim = boundary.dimensions * 0.5f;

    Rect nw ({x, y}, dim);
    NW = std::make_unique<QuadTree>(nw, capacity);

    Rect ne ({x + w/2, y}, dim);
    NE = std::make_unique<QuadTree>(ne, capacity);

    Rect sw ({x, y + h/2}, dim);
    SW = std::make_unique<QuadTree>(sw, capacity);

    Rect se ({x + w/2, y + h/2}, dim);
    SE = std::make_unique<QuadTree>(se, capacity);

    divided = true;
}

void QuadTree::insert(Point point) {
    if (!boundary.contains(point)) {
        return;
    }

    if (points.size() < capacity) {
        points.push_back(point);
    }
    else {
        if (!divided) {
            subdivise();
        }

        (*NW).insert(point);
        (*NE).insert(point);
        (*SW).insert(point);
        (*SE).insert(point);
    }
}

void QuadTree::clear() {
    points.clear();
    divided = false;

    NW.reset();
    NE.reset();
    SW.reset();
    SE.reset();
}

std::vector<Point> QuadTree::query(Rect range, std::vector<Point> & foundPoints) {
    if (!boundary.intersects(range)) {
        return foundPoints;
    }

    for (const auto & p : points) {
        if (range.contains(p)) {
            foundPoints.push_back(p);
        }
    }

    if (divided) {
        (*NW).query(range, foundPoints);
        (*NE).query(range, foundPoints);
        (*SW).query(range, foundPoints);
        (*SE).query(range, foundPoints);
    }

    return foundPoints;
}

void QuadTree::draw(sf::RenderWindow & window) {
    // Draw the QuadTree boundary
    sf::RectangleShape boundaryShape{boundary.dimensions};
    boundaryShape.setPosition(boundary.position);

    boundaryShape.setFillColor(sf::Color::Transparent);
    boundaryShape.setOutlineColor({200, 200, 200});
    boundaryShape.setOutlineThickness(1.0f);
    window.draw(boundaryShape);

    // Draw the subdivided quadrants if they exist
    if (divided) {
        (*NW).draw(window);
        (*NE).draw(window);
        (*SW).draw(window);
        (*SE).draw(window);
    }
}