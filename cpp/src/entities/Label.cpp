#include "entities/Label.h"
#include "functions.h"
#include "system/exceptions.h"
#include "users/Musician.h"
#include <algorithm>
#include <iostream>

Label::Label(const std::string& name)
    : label_ID(ID_generator()), name(name) {
}

void Label::setName(const std::string& newName) {
    if (!newName.empty()) {
        name = newName;
    }
}

Musician& Label::getMusicianByRef(const std::string& musicianName) {
    for (auto& musician : musicians) {
        if (musician->getName() == musicianName) {
            return *musician;
        }
    }
    throw UserNotFoundException(musicianName);
}

const Musician& Label::getMusicianByRef(const std::string& musicianName) const {
    for (const auto& musician : musicians) {
        if (musician->getName() == musicianName) {
            return *musician; // Возвращаем константную ссылку на музыканта
        }
    }
    throw std::runtime_error("Musician not found: " + musicianName);
}

void Label::signMusician(Musician& musician) {
    if (std::find(musicians.begin(), musicians.end(), &musician) != musicians.end()) {
        throw InvalidOperationException("Musician already signed to this label");
    }
    musicians.push_back(&musician);
    std::cout << musician.getName() << " signed to " << name << "\n";
}

bool Label::createReleaseForMusician(Musician& musician,
    const std::string& albumName,
    const std::vector<Track>& tracks,
    const std::string& releaseDate,
    const std::string& genre,
    const std::vector<std::string>& collaborators) { // Новый параметр - соавторы

    // Проверяем, что музыкант подписан на этот лейбл
    auto it = std::find(musicians.begin(), musicians.end(), &musician);
    if (it == musicians.end()) {
        std::cout << musician.getName() << " is not signed to " << name << "\n";
        return false;
    }

    // Создаем список авторов (основной музыкант + соавторы)
    std::vector<std::string> artists;
    artists.push_back(musician.getName());
    artists.insert(artists.end(), collaborators.begin(), collaborators.end());

    // Создаем релиз и добавляем его музыканту
    Release newRelease(albumName, artists, name, releaseDate);

    // Устанавливаем жанр
    try {
        newRelease.setGenre(genre);
    }
    catch (const std::exception& e) {
        std::cout << "Error setting genre: " << e.what() << "\n";
        return false;
    }

    for (const auto& track : tracks) {
        newRelease.addTrack(track);
    }

    musician.addRelease(newRelease);
    std::cout << "Album '" << albumName << "' (" << newRelease.getReleaseType()
        << ") released for " << musician.getName() << " on " << name << "\n";
    return true;
}

std::ostream& operator<<(std::ostream& os, const Label& label) {
    os << "=== Label Info ===\n"
        << "ID: " << label.label_ID << "\n"
        << "Name: " << label.name << "\n"
        << "Signed musicians: " << label.musicians.size() << "\n";

    for (const auto& musician : label.musicians) {
        os << " - " << musician->getName() << "\n";
    }
    return os;
}
