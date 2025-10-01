#include "FuelBar.hpp"
#include <iostream>

FuelBar::FuelBar(sf::Vector2f size, sf::Vector2f position, float maxFuel) 
    : maxFuel(maxFuel),
      currentFuel(maxFuel),
      size(size),
      position(position) {
    
    backgroundBarShape.setSize(size + sf::Vector2f{contour_thickness*2, contour_thickness*2});
    backgroundBarShape.setFillColor(sf::Color(100,100,100));
    backgroundBarShape.setPosition(position - sf::Vector2f{contour_thickness, contour_thickness});

    fuelBarShape.setSize(size);
    fuelBarShape.setFillColor(sf::Color(255,0,0));   
    fuelBarShape.setPosition(position);

    blackBarShape.setSize(size);
    blackBarShape.setFillColor(sf::Color(10,10,10));   
    blackBarShape.setPosition(position);


    // adiciona os shapes ao manager

    manager.addShape(std::shared_ptr<sf::Shape>(&backgroundBarShape, [](sf::Shape*){}));
    manager.addShape(std::shared_ptr<sf::Shape>(&blackBarShape, [](sf::Shape*){}));
    manager.addShape(std::shared_ptr<sf::Shape>(&fuelBarShape, [](sf::Shape*){}));
}

void FuelBar::update(float currentFuel) {
    this->currentFuel = currentFuel;
    fuelBarShape.setSize({(currentFuel/maxFuel)*size.x,size.y});
}

void FuelBar::setMaxFuel(float maxFuel) {
    this->maxFuel = maxFuel;
}

sf::RectangleShape& FuelBar::getBarShape() {
    return fuelBarShape;
}

shapeManager& FuelBar::getShapeManager(){
    return manager;
}

void FuelBar::setFuelColor(sf::Color color){
    fuelBarShape.setFillColor(color);
}
