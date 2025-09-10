#pragma once
#include <string>
#include <vector>
#include "functions.h"

class Track {
protected:
    std::string track_ID;
    std::string title;
    std::vector<std::string> artists; // Теперь несколько авторов
    int duration; // в секундах

public:
    // Конструкторы
    Track(const std::string& title, const std::string& artist, int duration);
    Track(const std::string& title, const std::vector<std::string>& artists, int duration);
    Track(const Track& other); // Конструктор копирования
    Track& operator=(const Track& other); // Оператор присваивания

    // Геттеры
    std::string getTrackID() const { return track_ID; }
    std::string getTitle() const { return title; }
    std::string getArtists() const; // Возвращает строку с авторами через запятую
    const std::vector<std::string>& getArtistsList() const { return artists; }
    int getDuration() const { return duration; }

    // Сеттеры
    void setTitle(const std::string& newTitle);
    void addArtist(const std::string& newArtist);
    void setDuration(int newDuration);

    // Перегрузка операторов
    Track& operator+=(const std::string& artist); // Добавление автора
    Track operator+(const std::string& artist) const; // Создание трека с дополнительным автором
    friend std::ostream& operator<<(std::ostream& os, const Track& track);

    void printInfo() const;
};

// Вспомогательная функция для форматирования времени
std::string formatDuration(int seconds);