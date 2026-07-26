#pragma once
#include <SFML/Graphics.hpp>

class MainMenu {
private:
    sf::Font font;
    sf::Text titleText;
    sf::Text options[3];
    int selectedIndex;

public:
    MainMenu(float width, float height);
    void draw(sf::RenderTarget* target);
    void moveUp();
    void moveDown();
    int getSelectedIndex() const { return selectedIndex; }
};