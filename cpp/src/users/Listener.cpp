#include "users/Listener.h"
#include <iostream>

Listener::Listener(const std::string& name, const std::string& login,
    const std::string& password, const std::string& email)
    : User(name, login, password, email)
{
    createPlaylist("My Playlist");
}

void Listener::deleteAccount() {
    playlists.clear();
    std::cout << "Account deleted: " << name << " (" << user_ID << ")\n";
}

void Listener::addPlaylist(const Playlist& playlist, const std::string& newName) {
    Playlist copy = playlist; // Используем конструктор копирования
    if (!newName.empty()) {
        copy.setName(newName);
    }
    // Автор остается оригинальным, но можно изменить при необходимости
    playlists.push_back(copy);
    std::cout << "Playlist '" << playlist.getName()
        << "' added to " << name << "'s library\n";
}

void Listener::createPlaylist(const std::string& name) {
    playlists.emplace_back(name, this->name);
    std::cout << "Playlist created: " << name << "\n";
}

void Listener::removePlaylist(const std::string& playlistId) {
    auto it = std::remove_if(playlists.begin(), playlists.end(),
        [&](const Playlist& p) { return p.getPlaylistID() == playlistId; });

    if (it != playlists.end()) {
        playlists.erase(it, playlists.end());
        std::cout << "Playlist removed\n";
    }
    else {
        std::cout << "Playlist not found\n";
    }
}

void Listener::addRelease(const Release& release) {
    Release copy = release; // Используем конструктор копирования
    // Для релизов не меняем никакие данные, так как они должны оставаться неизменными
    releases.push_back(copy);
    std::cout << "Release '" << release.getName()
        << "' added to " << name << "'s library\n";
}

void Listener::removeRelease(const std::string& releaseId) {
    auto it = std::remove_if(releases.begin(), releases.end(),
        [&](const Release& r) { return r.getPlaylistID() == releaseId; });

    if (it != releases.end()) {
        releases.erase(it, releases.end());
        std::cout << "Release removed\n";
    }
    else {
        std::cout << "Release not found\n";
    }
}

Playlist& Listener::getPlaylistByRef(const std::string& playlistId) {
    for (auto& playlist : playlists) {
        if (playlist.getPlaylistID() == playlistId) {
            return playlist; // Возвращаем ссылку на плейлист
        }
    }
    throw std::runtime_error("Playlist not found: " + playlistId);
}

const Playlist& Listener::getPlaylistByRef(const std::string& playlistId) const {
    for (const auto& playlist : playlists) {
        if (playlist.getPlaylistID() == playlistId) {
            return playlist; // Возвращаем константную ссылку на плейлист
        }
    }
    throw std::runtime_error("Playlist not found: " + playlistId);
}

Playlist* Listener::findPlaylist(const std::string& playlistId) {
    for (auto& playlist : playlists) {
        if (playlist.getPlaylistID() == playlistId) {
            return &playlist;
        }
    }
    return nullptr;
}

Release* Listener::findRelease(const std::string& releaseId) {
    for (auto& release : releases) {
        if (release.getPlaylistID() == releaseId) {
            return &release;
        }
    }
    return nullptr;
}

std::ostream& operator<<(std::ostream& os, const Listener& listener) {
    os << "=== Listener Info ===\n"
        << "ID: " << listener.user_ID << "\n"
        << "Name: " << listener.name << "\n"
        << "Login: " << listener.login << "\n"
        << "Email: " << listener.email << "\n"
        << "Playlists: " << listener.playlists.size() << "\n"
        << "Releases: " << listener.releases.size() << "\n";

    os << "\nPlaylists:\n";
    for (const auto& playlist : listener.playlists) {
        os << " - " << playlist.getName()
            << " (ID: " << playlist.getPlaylistID() << ")\n";
    }

    os << "\nReleases:\n";
    for (const auto& release : listener.releases) {
        os << " - " << release.getName()
            << " by " << release.getAuthor()
            << " (ID: " << release.getPlaylistID() << ")\n";
    }
    return os;
}

void Listener::printInfo() const {
    std::cout << *this << std::endl;
}
