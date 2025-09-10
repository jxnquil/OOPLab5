#include "users/Musician.h"
#include <iostream>

Musician::Musician(const std::string& name, const std::string& login,
    const std::string& password, const std::string& email)
    : User(name, login, password, email) {
}

void Musician::deleteAccount()
{
    releases.clear();
    std::cout << "Musician account deleted: " << name << " (" << user_ID << ")\n";
}

void Musician::addRelease(const Release& release) {
    releases.push_back(release);
}

Release* Musician::findRelease(const std::string& releaseId) {
    for (auto& release : releases) {
        if (release.getPlaylistID() == releaseId) {
            return &release;
        }
    }
    return nullptr;
}

std::ostream& operator<<(std::ostream& os, const Musician& musician) {
    os << "=== Musician Info ===\n"
        << "ID: " << musician.user_ID << "\n"
        << "Name: " << musician.name << "\n"
        << "Releases: " << musician.releases.size() << "\n";

    for (const auto& release : musician.releases) {
        os << " - " << release.getName()
            << " (" << release.getReleaseDate() << ") on "
            << release.getLabelName() << "\n";
    }
    return os;
}

void Musician::printInfo() const {
    std::cout << *this << std::endl;
}