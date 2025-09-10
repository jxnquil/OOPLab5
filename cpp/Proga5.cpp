#include <iostream>
#include <vector>
#include "users/Admin.h"
#include "users/Listener.h"
#include "users/Musician.h"
#include "entities/Label.h"
#include "entities/Release.h"
#include "entities/Track.h"
#include "system/Player.h"
#include "functions.h"
#include "system/exceptions.h"

int main() {
    setlocale(LC_ALL, "Rus");
    try {
        // Инициализация генератора случайных чисел
        srand(time(nullptr));

        std::cout << "=== Демонстрация музыкальной платформы ===\n";

        // ================== Демонстрация статических полей и методов ==================
        std::cout << "\n1. Демонстрация статических полей и методов:\n";

        // Статические методы Release для работы с жанрами
        std::cout << "Доступные жанры: ";
        for (const auto& genre : Release::getAvailableGenres()) {
            std::cout << genre << " ";
        }
        std::cout << "\n";

        // Добавление нового жанра
        Release::addGenre("Folk");
        std::cout << "После добавления Folk: ";
        for (const auto& genre : Release::getAvailableGenres()) {
            std::cout << genre << " ";
        }
        std::cout << "\n";

        // Статические методы Player
        std::cout << "Текущий режим проигрывания: " << Player::getPlayModeName() << "\n";
        Player::setPlayMode(Player::PlayMode::SHUFFLE);
        std::cout << "Новый режим проигрывания: " << Player::getPlayModeName() << "\n";

        // ================== Создание объектов ==================
        std::cout << "\n2. Создание объектов:\n";

        // Статические объекты
        Admin staticAdmin("Static Admin", "admin_static", "admin_pass", "admin@mail.com");

        // Динамические объекты
        Listener* dynamicListener = new Listener("Dynamic Listener", "listener_dyn", "list_pass", "list@mail.com");
        Musician* dynamicMusician = new Musician("Dynamic Musician", "musician_dyn", "mus_pass", "mus@mail.com");

        // Массив пользователей
        User* users[3];
        users[0] = new Admin("Array Admin", "admin_arr", "admin_pwd", "admin@mail.com");
        users[1] = new Listener("Array Listener", "listener_arr", "list_pwd", "list@mail.com");
        users[2] = new Musician("Array Musician", "musician_arr", "mus_pwd", "mus@mail.com");

        // ================== Демонстрация перегрузки операторов ==================
        std::cout << "\n3. Демонстрация перегрузки операторов:\n";

        // Перегрузка операторов для Track
        Track track1("Song One", "Artist A", 180);
        Track track2 = track1 + "Artist B";  // operator+
        track2 += "Artist C";               // operator+=

        std::cout << "Оригинальный трек: " << track1 << "\n";
        std::cout << "Совместный трек: " << track2 << "\n";

        // Перегрузка оператора <<
        std::cout << "Вывод трека: " << track1 << "\n";
        std::cout << "Вывод пользователя: " << *users[0] << "\n";

        // ================== Демонстрация конструкторов копирования и операторов присваивания ==================
        std::cout << "\n4. Демонстрация конструкторов копирования и операторов присваивания:\n";

        // Конструктор копирования Track
        Track trackCopy(track1);
        std::cout << "Скопированный трек: " << trackCopy << "\n";

        // Оператор присваивания Track
        Track trackAssigned("Temp", "Temp Artist", 100);
        trackAssigned = track1;
        std::cout << "Присвоенный трек: " << trackAssigned << "\n";

        // Конструктор копирования Playlist
        Playlist originalPlaylist("My Playlist", "User");
        Playlist copiedPlaylist(originalPlaylist);
        std::cout << "Скопированный плейлист: " << copiedPlaylist.getName() << "\n";

        // ================== Демонстрация возврата через указатель и ссылку ==================
        std::cout << "\n5. Демонстрация возврата через указатель и ссылку:\n";

        // Возврат через указатель (Admin::createLabel)
        Admin* admin = dynamic_cast<Admin*>(users[0]);
        Label* labelPtr = nullptr;
        if (admin) {
            labelPtr = admin->createLabel("Epic Records");
            std::cout << "Создан лейбл (указатель): " << labelPtr->getName() << "\n";
        }

        // Возврат через ссылку (Admin::getLabelRef)
        if (admin && labelPtr) {
            Label& labelRef = admin->getLabelRef(labelPtr);
            std::cout << "Ссылка на лейбл: " << labelRef.getName() << "\n";

            // Изменение через ссылку
            labelRef.setName("Epic Records Renamed");
            std::cout << "Переименованный лейбл: " << labelRef.getName() << "\n";
        }

        // ================== Демонстрация работы с std::string ==================
        std::cout << "\n6. Демонстрация работы с std::string:\n";

        std::string artistName = "John Doe";
        std::string featuredArtist = " feat. Jane Smith";
        std::string fullArtistName = artistName + featuredArtist;

        std::cout << "Имя артиста: " << artistName << "\n";
        std::cout << "Приглашенный артист: " << featuredArtist << "\n";
        std::cout << "Полное имя артиста: " << fullArtistName << "\n";
        std::cout << "Длина имени: " << fullArtistName.length() << "\n";
        std::cout << "Подстрока: " << fullArtistName.substr(0, 8) << "\n";

        // ================== Демонстрация использования this ==================
        std::cout << "\n7. Демонстрация использования 'this':\n";

        // Использование this демонстрируется в сеттерах Playlist
        Playlist playlist("Test Playlist", "Test Author");
        playlist.setName("Renamed Playlist");  // Внутри использует this->name
        playlist.setAuthor("New Author");      // Внутри использует this->author

        std::cout << "Плейлист после использования сеттеров: " << playlist.getName()
            << " от " << playlist.getAuthor() << "\n";

        // ================== Демонстрация обработки исключений ==================
        std::cout << "\n8. Демонстрация обработки исключений:\n";

        // 1. Неверная аутентификация
        try {
            User* testUser = dynamic_cast<User*>(users[0]);
            if (testUser) {
                bool authResult = testUser->authenticate("wrong_password");
                std::cout << "Результат аутентификации: " << authResult << "\n";
            }
        }
        catch (const AuthenticationException& e) {
            std::cerr << "Ошибка аутентификации: " << e.what() << "\n";
        }

        // 2. Неверные входные данные
        try {
            Track invalidTrack("", "Artist", 180); // Пустое название
        }
        catch (const std::invalid_argument& e) {
            std::cerr << "Неверный аргумент: " << e.what() << "\n";
        }

        try {
            Track invalidTrack("Title", "Artist", -5); // Отрицательная длительность
        }
        catch (const std::invalid_argument& e) {
            std::cerr << "Неверный аргумент: " << e.what() << "\n";
        }

        // 3. Работа с несуществующими объектами
        try {
            if (labelPtr) {
                // Попытка получить несуществующего музыканта
                Musician& musician = labelPtr->getMusicianByRef("nonexistent_musician");
            }
        }
        catch (const UserNotFoundException& e) {
            std::cerr << "Ошибка пользователя: " << e.what() << "\n";
        }

        // 4. Недопустимая операция
        try {
            if (dynamicMusician) {
                // Создаем релиз
                std::vector<Track> tracks = { Track("Track 1", "Artist", 180) };
                Release release("Album", { dynamicMusician->getName() }, "Label", "2024-01-01");

                // Попытка изменить неизменяемый релиз
                release.addTrack(Track("New Track", "Artist", 200));
            }
        }
        catch (const InvalidOperationException& e) {
            std::cerr << "Ошибка операции: " << e.what() << "\n";
        }

        // ================== Демонстрация дружественных функций ==================
        std::cout << "\n9. Демонстрация дружественных функций:\n";

        // Дружественная функция operator<< уже демонстрировалась выше
        std::cout << "Вывод трека с помощью дружественной функции: " << track1 << "\n";
        std::cout << "Вывод плейлиста с помощью дружественной функции: " << playlist << "\n";

        // ================== Основная функциональность ==================
        std::cout << "\n10. Демонстрация основной функциональности:\n";

        // Админ создает лейбл
        if (admin && labelPtr) {
            // Лейбл подписывает музыканта
            Musician* musician = dynamic_cast<Musician*>(users[2]);
            if (musician) {
                labelPtr->signMusician(*musician);

                // Создаем треки для релиза
                std::vector<Track> tracks = {
                    Track("Summer Breeze", musician->getName(), 210),
                    Track("Ocean Waves", musician->getName(), 195)
                };

                // Лейбл создает релиз для музыканта
                if (labelPtr->createReleaseForMusician(
                    *musician,
                    "Summer Vibes",
                    tracks,
                    "2024-06-15",
                    "Pop"))
                {
                    std::cout << "Релиз успешно создан\n";
                }
            }
        }

        // Слушатель создает плейлист
        Listener* listener = dynamic_cast<Listener*>(users[1]);
        if (listener) {
            listener->createPlaylist("My Favorites");

            // Добавляем релиз в коллекцию слушателя
            if (dynamicMusician && !dynamicMusician->getReleases().empty()) {
                const Release& release = dynamicMusician->getReleases()[0];
                listener->addRelease(release);
                std::cout << "Релиз добавлен в коллекцию слушателя\n";
            }
        }

        // ================== Освобождение памяти ==================
        std::cout << "\n11. Очистка:\n";

        delete dynamicListener;
        delete dynamicMusician;
        delete labelPtr;

        for (int i = 0; i < 3; i++) {
            delete users[i];
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Неперехваченное исключение в main: " << e.what() << std::endl;
        return 1;
    }
    catch (...) {
        std::cerr << "Неизвестное исключение в main" << std::endl;
        return 1;
    }

    return 0;
}