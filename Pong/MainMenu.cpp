#include "MainMenu.h"

MainMenu::MainMenu(float width, float height) {
    if (!this->font.loadFromFile("assets/fonts/arial.ttf")) {}

    this->titleText.setFont(this->font);
    this->titleText.setString("WYBIERZ TRYB GRY");
    this->titleText.setCharacterSize(36);
    this->titleText.setFillColor(sf::Color::Cyan);
    this->titleText.setPosition(width / 2.f - 180.f, 80.f);

    std::string titles[4] = {
        "> 1 GRACZ (VS AI)",
        "  2 GRACZY (LOKALNIE)",
        "  STWORZ LOBBY (HOST)",
        "  DOLACZ DO LOBBY"
    };

    for (int i = 0; i < 4; i++) {
        this->options[i].setFont(this->font);
        this->options[i].setCharacterSize(22);
        this->options[i].setString(titles[i]);
        this->options[i].setPosition(width / 2.f - 160.f, 200.f + i * 55.f);
        this->options[i].setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
    }

    this->selectedIndex = 0;
}

void MainMenu::draw(sf::RenderTarget* target) {
    target->draw(this->titleText);
    for (int i = 0; i < 4; i++) {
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
    if (this->selectedIndex + 1 < 4) {
        this->options[this->selectedIndex].setFillColor(sf::Color::White);
        this->selectedIndex++;
        this->options[this->selectedIndex].setFillColor(sf::Color::Yellow);
    }
}