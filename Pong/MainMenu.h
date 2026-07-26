#pragma once
#include <SFML/Graphics.hpp>

class MainMenu {
private:
    int selectedIndex;
    sf::Font font;
    sf::Text titleText;
    sf::Text options[4]; // 4 pozycje w menu g³ównym

public:
    MainMenu(float width, float height);
    virtual ~MainMenu() {}

    void draw(sf::RenderTarget* target);
    void moveUp();
    void moveDown();
    int getSelectedIndex() const { return this->selectedIndex; }
};