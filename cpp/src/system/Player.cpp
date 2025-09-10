#include "system/Player.h"
#include <stdexcept>
#include <iostream>

// Инициализация статического поля
Player::PlayMode Player::currentMode = Player::NORMAL;

void Player::setPlayMode(PlayMode mode) {
    currentMode = mode;
    std::cout << "Player mode changed to: " << getPlayModeName() << "\n";
}

Player::PlayMode Player::getPlayMode() {
    return currentMode;
}

std::string Player::getPlayModeName() {
    switch (currentMode) {
    case NORMAL: return "Normal (sequential)";
    case SHUFFLE: return "Shuffle (random)";
    case REPEAT_ONE: return "Repeat One (loop current)";
    case REPEAT_ALL: return "Repeat All (loop playlist)";
    default: return "Unknown";
    }
}

std::vector<std::string> Player::getAvailableModes() {
    return {
        "Normal (sequential)",
        "Shuffle (random)",
        "Repeat One (loop current)",
        "Repeat All (loop playlist)"
    };
}

// Заглушки для методов воспроизведения
void Player::play() {
    std::cout << "Playing...\n";
}

void Player::pause() {
    std::cout << "Paused\n";
}

void Player::stop() {
    std::cout << "Stopped\n";
}

void Player::next() {
    std::cout << "Next track\n";
}

void Player::previous() {
    std::cout << "Previous track\n";
}