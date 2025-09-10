#include "users/User.h"
#include "functions.h"
#include "system/exceptions.h"
#include <iostream>

// Конструктор с инициализацией ID
User::User(const std::string& name, const std::string& login,
    const std::string& password, const std::string& email)
    : user_ID(ID_generator()), name(name), login(login),
    password(password), email(email) {
}

// Сеттеры
void User::setName(const std::string& newName) {
    if (!newName.empty()) this->name = newName;
}

void User::setLogin(const std::string& newLogin) {
    if (!newLogin.empty()) this->login = newLogin;
}

void User::setPassword(const std::string& newPassword) {
    if (newPassword.empty()) {
        throw std::invalid_argument("Password cannot be empty");
    }
    if (newPassword.length() < 6) {
        throw AuthenticationException("Password must be at least 6 characters long");
    }
    password = newPassword;
}

void User::setEmail(const std::string& newEmail) {
    if (newEmail.empty()) {
        throw std::invalid_argument("Email cannot be empty");
    }
    if (newEmail.find('@') == std::string::npos) {
        throw std::invalid_argument("Invalid email format: " + newEmail);
    }
    email = newEmail;
}

void User::setUserID(const std::string& newID) {
    if (!newID.empty()) this->user_ID = newID;
}

// Аутентификация
bool User::authenticate(const std::string& inputPassword) const {
    if (inputPassword.empty()) {
        throw AuthenticationException("Empty password provided");
    }
    return password == inputPassword;
}

// Вывод информации
void User::printInfo() const {
    std::cout << *this << std::endl;
}

std::ostream& operator<<(std::ostream& os, const User& user) {
    os << "=== User Information ===\n"
        << "ID: " << user.user_ID << "\n"
        << "Name: " << user.name << "\n"
        << "Login: " << user.login << "\n"
        << "Email: " << user.email << "\n"
        << "------------------------";
    return os;
}