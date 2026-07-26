#include "Game.h"
#include <iostream>

Game::Game() {
    this->initWindow();
    this->initObjects();
    this->score1 = 0;
    this->score2 = 0;
    this->state = GS_LoginScreen;
    this->vsAI = true;
    this->isNetworkGame = false;
    this->isServerPlayer = true;
    this->opponentConnected = false;
    this->ipInput = "127.0.0.1";

    this->mainMenu = new MainMenu(static_cast<float>(this->windowSize.x), static_cast<float>(this->windowSize.y));
    this->dbManager.connect("tcp://127.0.0.1:3306", "root", "", "pong_db");
}

Game::~Game() {
    if (this->score1 > 0 || this->score2 > 0) {
        this->dbManager.saveScore(this->score1, this->score2);
    }
    this->dbManager.disconnect();

    delete this->window;
    delete this->player1;
    delete this->player2;
    delete this->ball;
    delete this->mainMenu;
}

void Game::initWindow() {
    this->window = new sf::RenderWindow(sf::VideoMode(800, 600), "SFML Pong", sf::Style::Titlebar | sf::Style::Close);
    this->window->setFramerateLimit(60);
    this->windowSize = window->getSize();
}

void Game::initObjects() {
    this->player1 = new Paddle(20.f, 250.f);
    this->player2 = new Paddle(800.f - 40.f, 250.f);
    this->ball = new Ball(400.f, 300.f);    
    this->player1->setColor(sf::Color::White);
	this->player2->setColor(sf::Color::White);
    this->addPowerUp();
}

const bool Game::running() const { return this->window->isOpen(); }

void Game::pollEvents() {
    while (this->window->pollEvent(this->ev)) {
        if (this->ev.type == sf::Event::Closed) {
            this->window->close();
        }

        if (this->state == GS_LoginScreen) {
            this->loginScreen.handleInput(this->ev, this->dbManager);
        }
        else if (this->state == GS_MainMenu) {
            if (this->ev.type == sf::Event::KeyPressed) {
                if (this->ev.key.code == sf::Keyboard::Up) {
                    this->mainMenu->moveUp();
                }
                else if (this->ev.key.code == sf::Keyboard::Down) {
                    this->mainMenu->moveDown();
                }
                else if (this->ev.key.code == sf::Keyboard::Enter) {
                    int choice = this->mainMenu->getSelectedIndex();
                    if (choice == 0) {
                        this->vsAI = true;
                        this->isNetworkGame = false;
                        this->state = GS_Playing;
                    }
                    else if (choice == 1) {
                        this->vsAI = false;
                        this->isNetworkGame = false;
                        this->state = GS_Playing;
                    }
                    else if (choice == 2) {
                        this->isNetworkGame = true;
                        this->isServerPlayer = true;
                        if (this->netManager.init(54000, 54001, true)) {
                            this->opponentConnected = false;
                            this->state = GS_WaitingForPlayer;
                        }
                        else {
                            std::cerr << "Blad bindowania portu serwera 54000!" << std::endl;
                        }
                    }
                    else if (choice == 3) {
                        this->isNetworkGame = true;
                        this->isServerPlayer = false;
                        this->state = GS_EnterIP;
                    }
                }
            }
        }
        else if (this->state == GS_EnterIP) {
            if (this->ev.type == sf::Event::TextEntered) {
                if (this->ev.text.unicode == '\r' || this->ev.text.unicode == '\n') {
                    if (this->netManager.init(54001, 54000, false)) {
                        this->opponentConnected = false;
                        this->state = GS_WaitingForPlayer;
                    }
                    else {
                        std::cerr << "Blad bindowania portu klienta 54001!" << std::endl;
                    }
                }
                else if (this->ev.text.unicode == '\b') {
                    if (!this->ipInput.empty()) this->ipInput.pop_back();
                }
                else if (this->ev.text.unicode < 128) {
                    this->ipInput += static_cast<char>(this->ev.text.unicode);
                }
            }
        }
    }
}

void Game::updateCollisions() {
    if (this->ball->getBounds().intersects(this->player1->getBounds())) {
        this->ball->bounceX();
    }
    if (this->ball->getBounds().intersects(this->player2->getBounds())) {
        this->ball->bounceX();
    }

    if (this->ball->getPosition().x < 0.f) {
        this->score2++;
        this->ball->reset(400.f, 300.f);
    }
    if (this->ball->getPosition().x > 800.f) {
        this->score1++;
        this->ball->reset(400.f, 300.f);
    }
}

void Game::update() {
    this->pollEvents();

    if (this->state == GS_LoginScreen) {
        this->loginScreen.update();
        if (this->loginScreen.isUserLoggedIn()) {
            this->state = GS_MainMenu;
        }
    }
    else if (this->state == GS_WaitingForPlayer) {
        std::string myUsername = this->loginScreen.getLoggedInUsername();
        if (myUsername.empty()) myUsername = "Gracz";

        this->netManager.sendConnectPacket(myUsername);

        std::string remoteUser;
        if (this->netManager.receiveConnectPacket(remoteUser)) {
            std::cout << "SUKCES! Przechodze do odliczania. Gracz: " << remoteUser << std::endl;
            this->opponentName = remoteUser;
            this->opponentConnected = true;
            this->countdownClock.restart();
            this->state = GS_Countdown;
        }
    }
    else if (this->state == GS_Countdown) {
        if (this->countdownClock.getElapsedTime().asSeconds() >= 5.f) {
            std::cout << "STAN ZMIENIONY NA GS_PLAYING!" << std::endl;
            this->state = GS_Playing;
        }
    }
    else if (this->state == GS_Playing) {
        bool moveUp = sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
        bool moveDown = sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down);

        if (this->isNetworkGame) {
            if (this->isServerPlayer) {
                // SERWER: Steruje paletk¹ 1, liczy fizykê pi³ki
                this->player1->update(moveUp, moveDown, 600.f);
                this->ball->update(600.f);
                this->updateCollisions();

                // Odbieramy pozycjê paletki klienta (nieblokuj¹ce)
                float p2Y = this->player2->getPosition().y;
                float bx, by;
                if (this->netManager.receiveData(p2Y, bx, by)) {
                    this->player2->setPosition(this->player2->getPosition().x, p2Y);
                }

                // Wysy³amy stan do klienta
                this->netManager.sendData(this->player1->getPosition().y, this->ball->getPosition().x, this->ball->getPosition().y);
            }
            else {
                // KLIENT: Steruje paletk¹ 2, wysy³a ruch do serwera
                this->player2->update(moveUp, moveDown, 600.f);
                this->netManager.sendData(this->player2->getPosition().y);

                // Odbieramy pozycjê paletki serwera oraz pi³ki (nieblokuj¹ce)
                float p1Y, sBallX, sBallY;
                if (this->netManager.receiveData(p1Y, sBallX, sBallY)) {
                    this->player1->setPosition(this->player1->getPosition().x, p1Y);
                    this->ball->setPosition(sBallX, sBallY);
                }
            }
        }
        else {
            // Tryb lokalny / AI
            this->player1->update(moveUp, moveDown, 600.f);
            bool p2Up = false;
            bool p2Down = false;

            if (this->vsAI) {
                sf::Vector2f ballPos = this->ball->getPosition();
                sf::Vector2f p2Pos = this->player2->getPosition();
                if (p2Pos.y + 40.f < ballPos.y) p2Down = true;
                else if (p2Pos.y + 40.f > ballPos.y) p2Up = true;
            }
            else {
                p2Up = moveUp;
                p2Down = moveDown;
            }

            this->player2->update(p2Up, p2Down, 600.f);
            this->ball->update(600.f);
            this->updateCollisions();
        }
    }
}

void Game::render() {
    // 1. Zmieñ kolor t³a na jasnoszary, ¿eby wyeliminowaæ problem "czarnego na czarnym"
    this->window->clear(sf::Color(50, 50, 50));

    if (this->state == GS_LoginScreen) {
        this->loginScreen.render(this->window);
    }
    else if (this->state == GS_MainMenu) {
        this->mainMenu->draw(this->window);
    }
    else if (this->state == GS_EnterIP) {
        sf::Font font;
        if (font.loadFromFile("assets/fonts/arial.ttf")) {
            sf::Text text;
            text.setFont(font);
            text.setString("Wpisz adres IP hosta:\n\n> " + this->ipInput + "\n\n(Nacisnij ENTER, aby polaczyc)");
            text.setCharacterSize(22);
            text.setFillColor(sf::Color::Yellow);
            text.setPosition(180.f, 200.f);
            this->window->draw(text);
        }
    }
    else if (this->state == GS_WaitingForPlayer) {
        sf::Font font;
        if (font.loadFromFile("assets/fonts/arial.ttf")) {
            sf::Text text;
            text.setFont(font);
            text.setString("Oczekiwanie na drugiego gracza...");
            text.setCharacterSize(24);
            text.setFillColor(sf::Color::Yellow);
            text.setPosition(220.f, 250.f);
            this->window->draw(text);
        }
    }
    else if (this->state == GS_Countdown) {
        sf::Font font;
        if (font.loadFromFile("assets/fonts/arial.ttf")) {
            int timeLeft = 5 - static_cast<int>(this->countdownClock.getElapsedTime().asSeconds());
            if (timeLeft < 0) timeLeft = 0;

            sf::Text text;
            text.setFont(font);
            text.setString("Przeciwnik dolaczyl: " + this->opponentName + "\n\nStart gry za: " + std::to_string(timeLeft));
            text.setCharacterSize(24);
            text.setFillColor(sf::Color::Green);
            text.setPosition(200.f, 230.f);
            this->window->draw(text);
        }
    }
    else if (this->state == GS_Playing) {
        // AWARYJNE RYSOWANIE BEZPOŒREDNIE (Gwarantuje, ¿e zobaczysz obiekty, 
        // nawet jeœli metody .render() w klasach Paddle/Ball maj¹ problem)

        // Rysuj Paletkê 1 (Czerwon¹)
        sf::RectangleShape p1Shape(sf::Vector2f(20.f, 100.f));
        p1Shape.setFillColor(sf::Color::Red);
        p1Shape.setPosition(this->player1->getPosition());
        this->window->draw(p1Shape);

        // Rysuj Paletkê 2 (Niebiesk¹)
        sf::RectangleShape p2Shape(sf::Vector2f(20.f, 100.f));
        p2Shape.setFillColor(sf::Color::Blue);
        p2Shape.setPosition(this->player2->getPosition());
        this->window->draw(p2Shape);

        // Rysuj Pi³kê (¯ó³t¹)
        sf::CircleShape ballShape(10.f);
        ballShape.setFillColor(sf::Color::Yellow);
        ballShape.setPosition(this->ball->getPosition());
        this->window->draw(ballShape);

        // Oryginalne renderowanie (opcjonalnie)
        for (auto& powerUp : this->powerUps) {
            powerUp.render(this->window);
        }
    }

    this->window->display();
}

sf::Vector2u Game::getSize() {
    return this->window->getSize();
}

void Game::addPowerUp() {
    int posX = rand() % (this->windowSize.x - 50) + 25;
    int posY = rand() % (this->windowSize.y - 50) + 25;
    PowerUp newPowerUp(sf::Vector2f(static_cast<float>(posX), static_cast<float>(posY)), PUT_SIZE);
    this->powerUps.push_back(newPowerUp);
}