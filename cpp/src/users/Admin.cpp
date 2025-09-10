#include "users/Admin.h"
#include <iostream>

Admin::Admin(const std::string& name, const std::string& login,
    const std::string& password, const std::string& email)
    : User(name, login, password, email) {
}

void Admin::deleteAccount()
{
    std::cout << "Admin account deleted: " << name << " (" << user_ID << ")\n";
}

Label* Admin::createLabel(const std::string& name) {
    return new Label(name);
}

Label& Admin::getLabelRef(Label* label) {
    if (label == nullptr) {
        throw std::invalid_argument("Label pointer is null");
    }
    return *label; // Возвращаем ссылку на лейбл
}

std::ostream& operator<<(std::ostream& os, const Admin& admin) {
    os << "=== Admin Info ===\n"
        << "ID: " << admin.user_ID << "\n"
        << "Name: " << admin.name << "\n";
    return os;
}

void Admin::printInfo() const {
    std::cout << *this << std::endl;
}
