#include "rocket.hpp"
#include <iostream>

Rocket::Rocket(sf::Vector2f pos = {0,0}) 
    : position(pos),
    rocketTexture(),
    rocketSprite(rocketTexture),
    flameTexture(),
    flameSprite(flameTexture)
{
    // Carrega a textura da classe, não uma local
    if (!rocketTexture.loadFromFile("assets/rocket.png")) {
        std::cerr << "Erro ao carregar a textura do foguete!\n";
    }
    if (!flameTexture.loadFromFile("assets/fire.png")) {
        std::cerr << "Erro ao carregar a textura do foguete!\n";
    }
    rocketSprite = sf::Sprite(rocketTexture);
    rocketSprite.setPosition(position);

    flameSprite = sf::Sprite(flameTexture);
    flameSprite.setOrigin({
        flameSprite.getLocalBounds().size.x/2,
        -(rocketSprite.getLocalBounds().size.y/3)*2});

    thrust = 15;
    rotate_speed = 3;
    max_fuel = 1000;
    fuel = max_fuel;
    fuel_rate_s = 100;
    size = {45,45};
    rocketSprite.setOrigin({
        rocketSprite.getLocalBounds().size.x/2,
        rocketSprite.getLocalBounds().size.y/3});
    setSize(size);

}

void Rocket::setPosition(sf::Vector2f pos) {
    position = pos;
    rocketSprite.setPosition(position);
}

void Rocket::setSize(sf::Vector2f size){
    this->size = size;
    float scaleX = size.x/rocketSprite.getLocalBounds().size.x;
    float scaleY = size.y/rocketSprite.getLocalBounds().size.y;
    rocketSprite.setScale({scaleX,scaleY});
    flameSprite.setScale({scaleX,scaleY});
}

void Rocket::rotate(float theta){
    rocketSprite.rotate(sf::degrees(theta));
}

void Rocket::update(float dt, float gravity = 9.81f){
    sf::Vector2f lastVel = velocity;
    velocity.y += gravity*dt;
    
    velocity += apply_accell*dt;
    position += velocity;

    sf::Vector2f deltaVel = velocity - lastVel;
    accell = {deltaVel.x/dt, deltaVel.y/dt};

    rocketSprite.setPosition(position);
    apply_accell = {0,0};
    
    flameSprite.setPosition({
        rocketSprite.getPosition().x,
        rocketSprite.getPosition().y,
    });
    flameSprite.setRotation(sf::degrees(rocketSprite.getRotation().asDegrees()));
}

void Rocket::resolveFloor(float floorY){
    if(position.y + size.y + 10> floorY){
        velocity = {0,0};
        position.y = floorY - size.y - 10;
    }
}

void Rocket::setThrust(float thrust){
    this->thrust = thrust;
}

bool Rocket::hasThrust(){
    if(thrust>0){return true;}
    return false;
}

sf::Sprite Rocket::getFlameSprite(){
    return flameSprite;
}

sf::Sprite Rocket::getSprite(){
    return rocketSprite;
}
