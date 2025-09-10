#pragma once
#include "User.h"
#include "entities/Playlist.h"
#include "entities/Release.h"
#include <vector>

class Listener : public User {
private:
    std::vector<Playlist> playlists;    // Плейлисты пользователя (можно изменять)
    std::vector<Release> releases;      // Релизы (только для прослушивания, нельзя изменять)

public:
    Listener(const std::string& name, const std::string& login,
        const std::string& password, const std::string& email);

    // Переопределенные методы
    void printInfo() const override;
    void deleteAccount() override;

    void addPlaylist(const Playlist& playlist, const std::string& newName = "");
    void createPlaylist(const std::string& name);
    void removePlaylist(const std::string& playlistId);

    // Методы для работы с релизами (только добавление без изменения)
    void addRelease(const Release& release);
    void removeRelease(const std::string& releaseId);

    // Геттеры
    const std::vector<Playlist>& getPlaylists() const { return playlists; }
    const std::vector<Release>& getReleases() const { return releases; }

    // Возврат плейлиста по ссылке (с проверкой)
    Playlist& getPlaylistByRef(const std::string& playlistId);
    const Playlist& getPlaylistByRef(const std::string& playlistId) const;


    Playlist* findPlaylist(const std::string& playlistId);
    Release* findRelease(const std::string& releaseId);

    friend std::ostream& operator<<(std::ostream& os, const Listener& listener);
};