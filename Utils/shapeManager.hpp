#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

class shapeManager {
public:
    shapeManager() = default;
    shapeManager(std::initializer_list<std::shared_ptr<sf::Shape>> InShapes);
    void drawAll(sf::RenderWindow& window);
    void addShape(std::shared_ptr<sf::Shape> shape);
    void removeShape(std::shared_ptr<sf::Shape> shape);

    std::vector<std::shared_ptr<sf::Shape>> shapes;
private:
};
