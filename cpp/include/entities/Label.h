#pragma once
#include <string>
#include <vector>
#include "users/Musician.h"

class Musician;

class Label {
private:
    std::string label_ID;
    std::string name;
    std::vector<Musician*> musicians; // Указатели на музыкантов

public:
    Label(const std::string& name);

    // Сеттеры
    void setName(const std::string& newName);

    // Геттеры
    std::string getLabelID() const { return label_ID; }
    std::string getName() const { return name; }
    const std::vector<Musician*>& getMusicians() const { return musicians; }

    // Возврат музыканта по ссылке (с проверкой)
    Musician& getMusicianByRef(const std::string& musicianName);
    const Musician& getMusicianByRef(const std::string& musicianName) const;


    // Методы работы с музыкантами
    void signMusician(Musician& musician);
    bool createReleaseForMusician(Musician& musician,
        const std::string& albumName,
        const std::vector<Track>& tracks,
        const std::string& releaseDate,
        const std::string& genre,
        const std::vector<std::string>& collaborators = {});

    friend std::ostream& operator<<(std::ostream& os, const Label& label);
};