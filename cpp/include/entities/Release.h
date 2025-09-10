#pragma once
#include "Playlist.h"



class Release : public Playlist {
private:
    std::string genre;
    std::string releaseType; // "single", "ep", "lp"

    // Статическое поле с доступными жанрами
    static std::vector<std::string> availableGenres;

    std::string label;
    std::string copyright;
    std::string release_date; // Дата релиза в формате YYYY-MM-DD
    std::vector<std::string> artists; // Несколько авторов релиза

public:
    // Конструкторы
    Release(const std::string& name, const std::vector<std::string>& artists,
        const std::string& label, const std::string& release_date);
    Release(const Release& other); // Конструктор копирования
    Release& operator=(const Release& other); // Оператор присваивания

    // Перегрузка операторов для добавления авторов
    Release& operator+=(const std::string& artist);
    Release operator+(const std::string& artist) const;

    // Объявляем дружественную функцию для перегрузки оператора <<
    friend std::ostream& operator<<(std::ostream& os, const Release& release);

    // Геттеры
    std::string getLabelName() const { return label; }
    std::string getCopyright() const { return copyright; }
    std::string getReleaseDate() const { return release_date; }

    // Сеттеры
    void setLabel(const std::string& newLabel);
    void setCopyright(const std::string& newCopyright);
    void setReleaseDate(const std::string& newDate);

    // Статические методы для работы с жанрами
    static void addGenre(const std::string& genre);
    static void removeGenre(const std::string& genre);
    static const std::vector<std::string>& getAvailableGenres();
    static bool isGenreAvailable(const std::string& genre);

    // Методы для работы с жанром релиза
    void setGenre(const std::string& newGenre);
    std::string getGenre() const { return genre; }

    // Метод для определения типа релиза
    void determineReleaseType();
    std::string getReleaseType() const { return releaseType; }

    // Переопределенные методы
    void printInfo() const override;

    void addTrack(const Track& track);
};