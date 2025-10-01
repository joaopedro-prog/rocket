#ifndef rocket_hpp
#define rocket_hpp
#include <SFML/Graphics.hpp>

class Rocket{
private:
    sf::Texture rocketTexture;
    sf::Sprite rocketSprite;

    sf::Texture flameTexture;
    sf::Sprite flameSprite;

    
public:
    sf::Vector2f accell;
    sf::Vector2f apply_accell;
    sf::Vector2f velocity;
    sf::Vector2f position;
    sf::Vector2f size;
    float thrust;
    float rotate_speed;
    float max_fuel;
    float fuel;
    float fuel_rate_s;
    
    Rocket(sf::Vector2f position);  // construtor
    void setPosition(sf::Vector2f pos);
    void setSize(sf::Vector2f size);
    void rotate(float theta);
    void update(float dt, float gravity);
    void resolveFloor(float floorY);
    void setThrust(float thrust);
    bool hasThrust();
    sf::Sprite getSprite();
    sf::Sprite getFlameSprite();

};


#endif