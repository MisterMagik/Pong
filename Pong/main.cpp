#include <SFML/Graphics.hpp>
#include "Game.h"
#include <iostream>

int main(int argc, char* argv[])
{
    srand(static_cast<unsigned int>(time(NULL)));

    bool isServer = true; // Domyœlnie serwer

    // Jeœli podano argument przy uruchomieniu (np. "client")
    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "client" || arg == "2") {
            isServer = false;
        }
    }

    std::cout << "Uruchomiono aplikacje jako: " << (isServer ? "SERVER (Host)" : "CLIENT") << std::endl;

    Game game(isServer);

    while (game.running()) {
        game.update();
        game.render();
    }

    return 0;
}