#ifndef rocketStats_hpp
#define rocketStats_hpp
#include <SFML/Graphics.hpp>
#include "../../rocket.hpp"

class RocketStats{
private:
    sf::Font font;
    sf::Text statsText;
    sf::Vector2f position;
    Rocket& rocket;

public:
    RocketStats(Rocket& rocket, sf::Vector2f position);
    sf::Text& getText();
    void setPosition(sf::Vector2f position);
    void update();
};


#endif