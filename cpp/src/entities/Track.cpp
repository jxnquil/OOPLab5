#include "entities/Track.h"
#include <iomanip>
#include <sstream>
#include <iostream>

Track::Track(const std::string& title, const std::string& artist, int duration)
    : track_ID(ID_generator()), title(title), duration(duration) {
    artists.push_back(artist);
}

Track::Track(const std::string& title, const std::vector<std::string>& artists, int duration)
    : track_ID(ID_generator()), title(title), artists(artists), duration(duration) {
}

// Конструктор копирования
Track::Track(const Track& other)
    : track_ID(ID_generator()), // Генерируем новый ID при копировании
    title(other.title),
    artists(other.artists), // Копируем вектор авторов
    duration(other.duration) {
}

// Оператор присваивания
Track& Track::operator=(const Track& other) {
    if (this != &other) { // Защита от самоприсваивания
        title = other.title;
        artists = other.artists;
        duration = other.duration;
        // ID не копируем - оставляем оригинальный
    }
    return *this; // Возвращаем *this
}

std::string Track::getArtists() const {
    std::string result;
    for (size_t i = 0; i < artists.size(); ++i) {
        if (i > 0) result += ", ";
        result += artists[i];
    }
    return result;
}

void Track::setTitle(const std::string& newTitle) {
    if (newTitle.empty()) {
        throw std::invalid_argument("Track title cannot be empty");
    }
    title = newTitle;
}

void Track::addArtist(const std::string& newArtist) {
    if (newArtist.empty()) {
        throw std::invalid_argument("Artist name cannot be empty");
    }
    if (std::find(artists.begin(), artists.end(), newArtist) == artists.end()) {
        artists.push_back(newArtist);
    }
}

void Track::setDuration(int newDuration) {
    if (newDuration <= 0) {
        throw std::invalid_argument("Duration must be positive: " + std::to_string(newDuration));
    }
    if (newDuration > 3600) { // 1 hour
        throw std::invalid_argument("Duration too long: " + std::to_string(newDuration));
    }
    duration = newDuration;
}

// Перегрузка оператора +=
Track& Track::operator+=(const std::string& artist) {
    addArtist(artist);
    return *this;
}

// Перегрузка оператора +
Track Track::operator+(const std::string& artist) const {
    Track newTrack = *this;
    newTrack.addArtist(artist);
    return newTrack;
}

// Определение дружественной функции
std::ostream& operator<<(std::ostream& os, const Track& track) {
    os << track.title << " - ";
    for (size_t i = 0; i < track.artists.size(); ++i) {
        if (i != 0) os << ", ";
        os << track.artists[i];
    }
    os << " [" << formatDuration(track.duration) << "]";
    return os;
}

void Track::printInfo() const {
    std::cout << *this << std::endl;
}

std::string formatDuration(int seconds) {
    int mins = seconds / 60;
    int secs = seconds % 60;
    std::ostringstream oss;
    oss << mins << ":" << std::setw(2) << std::setfill('0') << secs;
    return oss.str();
}