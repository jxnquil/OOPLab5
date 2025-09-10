#include "entities/Release.h"
#include "system/exceptions.h"
#include <iostream>

std::vector<std::string> Release::availableGenres = {
    "Rock", "Metal", "Pop", "Jazz", "Soul", "Classical", "Hip-Hop",
    "Electronic", "Ambient", "Blues", "Country", "R&B", "Reggae"
};

Release::Release(const std::string& name, const std::vector<std::string>& artists,
    const std::string& label, const std::string& release_date)
    : Playlist(name, ""), artists(artists), label(label), release_date(release_date) {
    // Устанавливаем авторов (через запятую)
    std::string authorStr;
    for (size_t i = 0; i < artists.size(); ++i) {
        if (i > 0) authorStr += ", ";
        authorStr += artists[i];
    }
    setAuthor(authorStr);

    copyright = "© " + release_date.substr(0, 4) + " " + label;
    determineReleaseType();
    setMutable(false);
}

Release::Release(const Release& other)
    : Playlist(other), // Вызываем конструктор копирования базового класса
    label(other.label),
    copyright(other.copyright),
    release_date(other.release_date),
    genre(other.genre),
    releaseType(other.releaseType)
{
    // Все поля уже скопированы
}

Release& Release::operator=(const Release& other) {
    if (this != &other) { // Защита от самоприсваивания
        Playlist::operator=(other); // Вызываем оператор присваивания базового класса
        label = other.label;
        copyright = other.copyright;
        release_date = other.release_date;
        genre = other.genre;
        releaseType = other.releaseType;
    }
    return *this; // Возвращаем *this
}

// Перегрузка оператора += для Release
Release& Release::operator+=(const std::string& artist) {
    if (std::find(artists.begin(), artists.end(), artist) == artists.end()) {
        artists.push_back(artist);

        // Обновляем строку авторов
        std::string authorStr;
        for (size_t i = 0; i < artists.size(); ++i) {
            if (i > 0) authorStr += ", ";
            authorStr += artists[i];
        }
        setAuthor(authorStr);
        update();
    }
    return *this;
}

// Перегрузка оператора + для Release
Release Release::operator+(const std::string& artist) const {
    Release newRelease = *this;
    newRelease += artist;
    return newRelease;
}

void Release::setLabel(const std::string& newLabel) {
    if (!newLabel.empty()) {
        label = newLabel;
        update();
    }
}

void Release::setCopyright(const std::string& newCopyright) {
    if (!newCopyright.empty()) {
        copyright = newCopyright;
        update();
    }
}

void Release::setReleaseDate(const std::string& newDate) {
    if (!newDate.empty()) {
        release_date = newDate;
        update();
    }
}

// Статические методы для работы с жанрами
void Release::addGenre(const std::string& genre) {
    if (genre.empty()) {
        throw std::invalid_argument("Genre cannot be empty");
    }

    if (std::find(availableGenres.begin(), availableGenres.end(), genre) == availableGenres.end()) {
        availableGenres.push_back(genre);
    }
    else {
        throw std::invalid_argument("Genre '" + genre + "' already exists");
    }
}

void Release::removeGenre(const std::string& genre) {
    auto it = std::find(availableGenres.begin(), availableGenres.end(), genre);
    if (it != availableGenres.end()) {
        availableGenres.erase(it);
    }
}

const std::vector<std::string>& Release::getAvailableGenres() {
    return availableGenres;
}

bool Release::isGenreAvailable(const std::string& genre) {
    return std::find(availableGenres.begin(), availableGenres.end(), genre) != availableGenres.end();
}

void Release::setGenre(const std::string& newGenre) {
    if (newGenre.empty()) {
        throw std::invalid_argument("Genre cannot be empty");
    }

    if (!isGenreAvailable(newGenre)) {
        throw std::invalid_argument("Genre '" + newGenre + "' is not available");
    }

    genre = newGenre;
    update();
}

void Release::determineReleaseType() {
    int totalDuration = 0;
    for (const auto& track : getTracks()) {
        totalDuration += track.getDuration();
    }

    int trackCount = getTracksCount();

    if (trackCount == 1) {
        releaseType = "single";
    }
    else if (trackCount >= 2 && totalDuration < 1800) { // 30 минут = 1800 секунд
        releaseType = "ep";
    }
    else {
        releaseType = "lp";
    }
}

void Release::printInfo() const {
    std::cout << *this << std::endl;
}

void Release::addTrack(const Track& track) {
    if (!isMutable) {
        throw InvalidOperationException("Cannot add track to immutable release");
    }

    // Вызываем реализацию базового класса
    Playlist::addTrack(track);
}

std::ostream& operator<<(std::ostream& os, const Release& release) {
    os << "=== MUSIC RELEASE ===\n"
        << "Title: " << release.getName() << "\n"
        << "Artist: " << release.getAuthor() << "\n"
        << "Label: " << release.label << "\n"
        << "Release Date: " << release.release_date << "\n"
        << "Genre: " << release.genre << "\n"
        << "Type: " << release.releaseType << "\n"
        << "Copyright: " << release.copyright << "\n"
        << "Tracks: " << release.getTracksCount() << "\n"
        << "Last updated: " << release.getLastUpdated();
    return os;
}