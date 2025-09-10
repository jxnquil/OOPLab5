#include "functions.h"
#include <random>
#include <sstream>
#include <iomanip>

std::string ID_generator() {
    // »нициализаци€ генератора случайных чисел
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dist(0, 99999999);

    // √енераци€ случайного числа
    int num = dist(gen);

    // ѕреобразование в строку с ведущими нул€ми
    std::ostringstream oss;
    oss << std::setw(8) << std::setfill('0') << num;
    return oss.str();
}