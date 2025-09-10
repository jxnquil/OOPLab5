#include "entities/Playlist.h"
#include "functions.h"
#include "system/exceptions.h"  
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>

Playlist::Playlist(const std::string& name, const std::string& author)
    : playlist_ID(ID_generator()), name(name), author(author),
    auditions_count(0) {
    update(); // Устанавливаем текущее время
}

Playlist::Playlist(const Playlist& other)
    : playlist_ID(ID_generator()), // Генерируем новый ID
    name(other.name),
    author(other.author), // Копируем оригинального автора
    tracks(other.tracks), // Копируем треки
    auditions_count(0)    // Сбрасываем счетчик прослушиваний
{
    update(); // Обновляем время создания
}

Playlist& Playlist::operator=(const Playlist& other) {
    if (this != &other) { // Защита от самоприсваивания
        name = other.name;
        author = other.author;
        tracks = other.tracks;
        auditions_count = 0; // Сбрасываем счетчик
        update(); // Обновляем время
        // ID не меняем - оставляем существующий
    }
    return *this; // Возвращаем *this
}

void Playlist::setName(const std::string& name) {
    if (!name.empty()) {
        this->name = name; // Используем this для устранения неоднозначности
        update();
    }
}

void Playlist::setAuthor(const std::string& author) {
    if (!author.empty()) {
        this->author = author; // Используем this для устранения неоднозначности
        update();
    }
}

void Playlist::addTrack(const Track& track) {
    if (!isMutable) {
        throw InvalidOperationException("Cannot add track to immutable playlist");
    }

    Track trackCopy = track;
    tracks.push_back(trackCopy);
    update();
}

bool Playlist::removeTrack(const std::string& track_ID) {
    if (!isMutable) {
        throw InvalidOperationException("Cannot remove track from immutable playlist");
    }

    auto it = std::remove_if(tracks.begin(), tracks.end(),
        [&](const Track& t) { return t.getTrackID() == track_ID; });

    if (it != tracks.end()) {
        tracks.erase(it, tracks.end());
        update();
        return true;
    }

    throw TrackNotFoundException(track_ID);
}

Track* Playlist::findTrack(const std::string& track_ID) {
    for (auto& track : tracks) {
        if (track.getTrackID() == track_ID) {
            return &track;
        }
    }
    return nullptr;
}

/*
void Playlist::play() const {
    std::cout << "\nPlaying playlist: " << name << "\n";
    for (const auto& track : tracks) {
        std::cout << " - ";
        track.printInfo();
        std::cout << "\n";
    }
    std::cout << "Total duration: "
        << formatDuration(std::accumulate(tracks.begin(), tracks.end(), 0,
            [](int sum, const Track& t) { return sum + t.getDuration(); }))
        << "\n";
}
*/

std::ostream& operator<<(std::ostream& os, const Playlist& playlist) {
    os << "Playlist ID: " << playlist.playlist_ID << "\n"
        << "Name: " << playlist.name << "\n"
        << "Author: " << playlist.author << "\n"
        << "Tracks: " << playlist.tracks.size() << "\n"
        << "Auditions: " << playlist.auditions_count << "\n"
        << "Last updated: " << playlist.getLastUpdated();
    return os;
}

// Обновляем метод printInfo для использования оператора <<
void Playlist::printInfo() const {
    std::cout << *this << std::endl;
}

void Playlist::update() {
    last_updated = std::time(nullptr);
}

std::string Playlist::getLastUpdated() const {
    return formatTime(last_updated);
}

Track& Playlist::getTrackByRef(const std::string& trackId) {
    for (auto& track : tracks) {
        if (track.getTrackID() == trackId) {
            return track;
        }
    }
    throw TrackNotFoundException(trackId);
}

const Track& Playlist::getTrackByRef(const std::string& trackId) const {
    for (const auto& track : tracks) {
        if (track.getTrackID() == trackId) {
            return track; // Возвращаем константную ссылку на трек
        }
    }
    throw std::runtime_error("Track not found: " + trackId);
}

std::string formatTime(std::time_t time) {
    if (time == 0) {
        return "Not set";
    }

    char buffer[20];
    struct tm* timeinfo;

    // Попытка использовать безопасные функции
#ifdef _WIN32
    struct tm newtime;
    if (localtime_s(&newtime, &time) != 0) return "Invalid time";
    timeinfo = &newtime;
#else
    struct tm newtime;
    if (!localtime_r(&time, &newtime)) return "Invalid time";
    timeinfo = &newtime;
#endif

    if (std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", timeinfo) == 0) {
        return "Format error";
    }

    return std::string(buffer);
}