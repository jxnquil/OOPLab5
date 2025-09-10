#pragma once
#include <string>
#include <vector>

class Player {
public:
    // Режимы проигрывателя
    enum PlayMode {
        NORMAL,     // Прямое воспроизведение
        SHUFFLE,    // В перемешку
        REPEAT_ONE, // Повтор одного трека
        REPEAT_ALL  // Повтор всего плейлиста
    };

private:
    static PlayMode currentMode; // Статическое поле - текущий режим

public:
    // Статические методы для работы с режимом
    static void setPlayMode(PlayMode mode);
    static PlayMode getPlayMode();
    static std::string getPlayModeName();

    // Статический метод для получения всех доступных режимов
    static std::vector<std::string> getAvailableModes();

    // Методы воспроизведения (можно добавить позже)
    static void play();
    static void pause();
    static void stop();
    static void next();
    static void previous();
};