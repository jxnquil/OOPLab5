#pragma once
#include <string>
#include <vector>
#include <ctime>
#include "Track.h"

class Playlist {
protected:
    std::string playlist_ID;
    std::string name;
    std::string author;
    std::vector<Track> tracks;
    int auditions_count;
    std::time_t last_updated; // Время последнего обновления

    bool isMutable = true; // По умолчанию плейлисты можно изменять

public:
    Playlist(const std::string& name, const std::string& author);
    Playlist(const Playlist& other); // Конструктор копирования
    Playlist& operator=(const Playlist& other); // Оператор присваивания

    // Геттеры
    std::string getPlaylistID() const { return playlist_ID; }
    std::string getName() const { return name; }
    std::string getAuthor() const { return author; }
    int getAuditionsCount() const { return auditions_count; }
    int getTracksCount() const { return tracks.size(); }
    std::string getLastUpdated() const; // Возвращает строку с датой


    // Возврат трека по ссылке (с проверкой)
    Track& getTrackByRef(const std::string& trackId);
    const Track& getTrackByRef(const std::string& trackId) const;


    // Сеттеры
    void setName(const std::string& newName);
    void setAuthor(const std::string& newAuthor);

    // Объявляем дружественную функцию для перегрузки оператора <<
    friend std::ostream& operator<<(std::ostream& os, const Playlist& playlist);

    void setMutable(bool canMutate) { isMutable = canMutate; }
    bool getMutable() const { return isMutable; }

    // Методы работы с треками
    void addTrack(const Track& track); // Добавление трека (создается копия)
    bool removeTrack(const std::string& track_ID);
    Track* findTrack(const std::string& track_ID);
    const std::vector<Track>& getTracks() const { return tracks; }

    // Методы прослушивания
    void play() const;
    void incrementAuditions() { auditions_count++; }

    virtual void printInfo() const;
    virtual void update(); // Обновляет дату изменения
};


// Вспомогательная функция для форматирования времени
std::string formatTime(std::time_t time);
