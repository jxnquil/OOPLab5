#pragma once
#include "User.h"
#include "entities/Label.h"

class Admin : public User {
public:
    Admin(const std::string& name, const std::string& login,
        const std::string& password, const std::string& email);

    void printInfo() const override;
    void deleteAccount() override;  // Добавлено объявление

    // Возвращает указатель на созданный лейбл
    Label* createLabel(const std::string& name);

    // Возврат лейбла по ссылке
    Label& getLabelRef(Label* label);

    friend std::ostream& operator<<(std::ostream& os, const Admin& admin);
};