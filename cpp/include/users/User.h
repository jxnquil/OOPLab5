#pragma once
#include <string>

class User {
protected:
    std::string user_ID;
    std::string name;
    std::string login;
    std::string password;
    std::string email;



public:
    // Конструктор
    User(const std::string& name, const std::string& login,
        const std::string& password, const std::string& email);

    virtual ~User() = default; // Виртуальный деструктор

    // Геттеры
    std::string getUserID() const { return user_ID; }
    std::string getName() const { return name; }
    std::string getLogin() const { return login; }
    std::string getPassword() const { return password; }
    std::string getEmail() const { return email; }

    // Сеттеры
    void setUserID(const std::string& newID);
    void setName(const std::string& newName);
    void setLogin(const std::string& newLogin);
    void setPassword(const std::string& newPassword);
    void setEmail(const std::string& newEmail);

    // Аутентификация
    bool authenticate(const std::string& inputPassword) const;

    // Виртуальные методы
    virtual void printInfo() const;
    virtual void deleteAccount() = 0; // Чисто виртуальный метод
    // Объявляем дружественную функцию для перегрузки оператора <<
    friend std::ostream& operator<<(std::ostream& os, const User& user);

};