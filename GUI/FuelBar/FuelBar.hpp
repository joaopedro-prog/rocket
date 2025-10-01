#ifndef FuelBar_hpp
#define FuelBar_hpp
#include <SFML/Graphics.hpp>
#include "../../Utils/shapeManager.hpp"

class FuelBar{
private:
    float maxFuel;
    float currentFuel;

    sf::RectangleShape fuelBarShape;
    sf::RectangleShape backgroundBarShape;
    sf::RectangleShape blackBarShape;
    shapeManager manager;

    sf::Vector2f size;
    sf::Vector2f position;
    float contour_thickness = 3;
    
public:
    
    FuelBar(sf::Vector2f size, sf::Vector2f position, float maxFuel = 1000);  // construtor
    void setMaxFuel(float maxFuel);
    void update(float currentFuel);
    sf::RectangleShape& getBarShape();
    shapeManager& getShapeManager();
    void setFuelColor(sf::Color color);

};


#endif