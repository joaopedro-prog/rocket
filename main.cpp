#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <vector>
#include <iostream>
#include "rocket.hpp"
#include "GUI/RocketStats/rocketStats.hpp"
#include "GUI/FuelBar/FuelBar.hpp"
#include <cmath>

#define WINDOW_WIDTH 680
#define WINDOW_HEIGHT 680
#define GRAVITY 9.81f

Rocket rocket({WINDOW_WIDTH/2, WINDOW_HEIGHT/2});   
FuelBar fuelBar({150,15},{25,25},1000.f);
RocketStats rocketStats(rocket, {25,50});



float dt;
void control_update(sf::RenderWindow &window);
void game_run(sf::RenderWindow &window, float dt);
void setup(){
    fuelBar.setFuelColor(sf::Color(0,255,0));
}

int main() {
    setup();
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Rocket");
    window.setFramerateLimit(60);
    sf::Clock clock;
    while (window.isOpen()) {
        window.clear(sf::Color::Black);
        control_update(window);
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
            window.close();
        }
        dt = clock.restart().asSeconds();
        float fps = 1/dt;
        
        game_run(window, dt);

        window.display();
    }

    return 0;
}

void game_run(sf::RenderWindow &window, float dt){
    rocket.resolveFloor(WINDOW_HEIGHT);
    rocket.update(dt,GRAVITY);
    rocketStats.update();

    window.draw(rocket.getSprite());
    window.draw(rocketStats.getText());
    fuelBar.getShapeManager().drawAll(window);

    
}

void control_update(sf::RenderWindow &window){
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && rocket.fuel > 0){
        window.draw(rocket.getFlameSprite());
        rocket.fuel -= rocket.fuel_rate_s*dt;
        fuelBar.update(rocket.fuel);

        rocket.apply_accell += {
            rocket.thrust * sinf(rocket.getSprite().getRotation().asRadians()),
            rocket.thrust * -cosf(rocket.getSprite().getRotation().asRadians())
        };

        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)){
            rocket.rotate(-rocket.rotate_speed);
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)){
            rocket.rotate(rocket.rotate_speed);
        }
    }

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)){
        rocket.fuel = rocket.max_fuel;
    }


    
}