#include "rocketStats.hpp"
#include <iostream>

RocketStats::RocketStats(Rocket& rocket, sf::Vector2f position):
    rocket(rocket),
    position(position),
    font("../rocket/assets/arial.ttf"),
    statsText(font){

    statsText.setString("Velocidade: 10 \n Aceleracao: 5");
    statsText.setCharacterSize(16);
    statsText.setPosition(position);
}

void RocketStats::update(){
    statsText.setPosition(position);

    statsText.setString(
        "Fuel: " + std::to_string(rocket.fuel) +
        "\nVelocity X: "+ std::to_string(rocket.velocity.x)+
        "\nVelocity Y: "+ std::to_string(rocket.velocity.y)+
        "\nAccell X: "+ std::to_string(rocket.accell.x)+
        "\nAccell Y: "+ std::to_string(rocket.accell.y)+
        "\nPosition X': "+ std::to_string(rocket.position.x)+
        "\nPosition Y: "+ std::to_string(rocket.position.y)
    );

}

void RocketStats::setPosition(sf::Vector2f position){
    this->position = position;
}

sf::Text& RocketStats::getText(){
    return statsText;
}