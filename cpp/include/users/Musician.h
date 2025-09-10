#pragma once
#include "users/User.h"
#include "entities/Release.h"
#include <vector>

class Musician : public User {
private:
    std::vector<Release> releases; // Релизы музыканта

public:
    Musician(const std::string& name, const std::string& login,
        const std::string& password, const std::string& email);

    void printInfo() const override;
    void deleteAccount() override;  // Добавлено объявление

    // Методы работы с релизами
    void addRelease(const Release& release);
    const std::vector<Release>& getReleases() const { return releases; }
    Release* findRelease(const std::string& releaseId);

    friend std::ostream& operator<<(std::ostream& os, const Musician& musician);
};