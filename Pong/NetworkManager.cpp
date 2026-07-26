#include "NetworkManager.h"
#include <iostream>

NetworkManager::NetworkManager() {
    this->localPort = 54000;
    this->remotePort = 54000;
    this->isServer = false;
}

bool NetworkManager::init(unsigned short localPort, unsigned short remotePort, bool isServer) {
    this->localPort = localPort;
    this->remotePort = remotePort;
    this->isServer = isServer;

    // Powi¹zanie gniazda z lokalnym portem
    if (this->socket.bind(this->localPort) != sf::Socket::Done) {
        std::cerr << "Blad bindowania portu UDP!" << std::endl;
        return false;
    }

    // Nie blokuj w¹tku podczas oczekiwania na pakiety
    this->socket.setBlocking(false);
    return true;
}

void NetworkManager::sendData(float paddleY, float ballX, float ballY) {
    // Pakujemy dane do bufora
    sf::Packet packet;
    packet << paddleY << ballX << ballY;

    // Jeœli jesteœmy serwerem, wysy³amy do klienta (np. na localhost lub podany IP)
    // Dla uproszczenia przyjmujemy lokalne testy (127.0.0.1)
    sf::IpAddress recipient = "127.0.0.1";
    this->socket.send(packet, recipient, this->remotePort);
}

bool NetworkManager::receiveData(float& otherPaddleY, float& ballX, float& ballY) {
    sf::Packet packet;
    sf::IpAddress sender;
    unsigned short senderPort;

    if (this->socket.receive(packet, sender, senderPort) == sf::Socket::Done) {
        packet >> otherPaddleY >> ballX >> ballY;
        return true;
    }
    return false;
}

void NetworkManager::sendConnectPacket(const std::string& username) {
    sf::Packet packet;
    // Kod pakietu: 1 oznacza pakiet po³¹czeniowy/lobby
    int packetType = 1;
    packet << packetType << username;
    sf::IpAddress recipient = "127.0.0.1";
    this->socket.send(packet, recipient, this->remotePort);
}

bool NetworkManager::receiveConnectPacket(std::string& outUsername) {
    sf::Packet packet;
    sf::IpAddress sender;
    unsigned short senderPort;
    if (this->socket.receive(packet, sender, senderPort) == sf::Socket::Done) {
        int packetType;
        if (packet >> packetType) {
            if (packetType == 1) {
                packet >> outUsername;
                return true;
            }
        }
    }
    return false;
}