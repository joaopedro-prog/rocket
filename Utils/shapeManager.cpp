#include "shapeManager.hpp"

shapeManager::shapeManager(std::initializer_list<std::shared_ptr<sf::Shape>> InShapes) {
    shapes = InShapes;
}

void shapeManager::addShape(std::shared_ptr<sf::Shape> shape) {
    shapes.push_back(shape);
}

void shapeManager::removeShape(std::shared_ptr<sf::Shape> shape) {
    for (auto it = shapes.begin(); it != shapes.end(); ++it) {
        if (*it == shape) { // compara ponteiros
            shapes.erase(it);
            break;
        }
    }
}

void shapeManager::drawAll(sf::RenderWindow& window){
    for(std::shared_ptr<sf::Shape> shape : shapes){

        window.draw(*shape);
    }
}