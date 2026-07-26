#pragma once
#include <SFML/Network.hpp>

class NetworkManager {
private:
    sf::UdpSocket socket;
    sf::IpAddress remoteIp;
    unsigned short localPort;
    unsigned short remotePort;
    bool isServer;

public:
    NetworkManager();

    // Inicjalizacja jako serwer lub klient
    bool init(unsigned short localPort, unsigned short remotePort, bool isServer);

    // Wysy³anie pozycji w³asnej paletki (i pi³ki jeœli jesteœ serwerem)
    void sendData(float paddleY, float ballX = 0.f, float ballY = 0.f);

    // Odbieranie danych od drugiego gracza
    bool receiveData(float& otherPaddleY, float& ballX, float& ballY);

    bool getIsServer() const { return isServer; }

    void sendConnectPacket(const std::string& username);
    bool receiveConnectPacket(std::string& outUsername);
};