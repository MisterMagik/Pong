#include "MainMenu.h"

MainMenu::MainMenu(float width, float height) {
    if (!this->font.loadFromFile("assets/fonts/arial.ttf")) {}

    this->titleText.setFont(this->font);
    this->titleText.setString("WYBIERZ TRYB GRY");
    this->titleText.setCharacterSize(36);
    this->titleText.setFillColor(sf::Color::Cyan);
    this->titleText.setPosition(width / 2.f - 180.f, 80.f);

    std::string titles[3] = {
        "> 1 GRACZ (VS AI)",
        "  2 GRACZY (LOKALNIE)",
        "  2 GRACZY (SIEC UDP)"
    };

    for (int i = 0; i < 3; i++) {
        this->options[i].setFont(this->font);
        this->options[i].setCharacterSize(24);
        this->options[i].setString(titles[i]);
        this->options[i].setPosition(width / 2.f - 140.f, 220.f + i * 60.f);
        this->options[i].setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
    }

    this->selectedIndex = 0;
}

void MainMenu::draw(sf::RenderTarget* target) {
    target->draw(this->titleText);
    for (int i = 0; i < 3; i++) {
        target->draw(this->options[i]);
    }
}

void MainMenu::moveUp() {
    if (this->selectedIndex - 1 >= 0) {
        this->options[this->selectedIndex].setFillColor(sf::Color::White);
        this->selectedIndex--;
        this->options[this->selectedIndex].setFillColor(sf::Color::Yellow);
    }
}

void MainMenu::moveDown() {
    if (this->selectedIndex + 1 < 3) {
        this->options[this->selectedIndex].setFillColor(sf::Color::White);
        this->selectedIndex++;
        this->options[this->selectedIndex].setFillColor(sf::Color::Yellow);
    }
}