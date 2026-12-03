#include <clocale>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

class Song {
public:
    Song(const std::string& title, const std::string& performer, int durationSeconds)
        : title{title}, performer{performer}, durationSeconds{durationSeconds} {
        ++count;
        std::cout << "Песня создана: " << title << std::endl;
    }

    ~Song() {
        std::cout << "Песня удалена: " << title << std::endl;
        --count;
    }

    // Копирование запрещено, чтобы счётчик точно отражал число существующих песен.
    Song(const Song&) = delete;
    Song& operator=(const Song&) = delete;

    void printInfo() const {
        const int minutes = durationSeconds / 60;
        const int seconds = durationSeconds % 60;

        std::cout << "Название: " << title
                  << " | Исполнитель: " << performer
                  << " | Длительность: " << minutes << ':'
                  << std::setw(2) << std::setfill('0') << seconds
                  << std::setfill(' ') << std::endl;
    }

    static int getCount() {
        return count;
    }

private:
    std::string title;
    std::string performer;
    int durationSeconds;
    static int count; // Общее количество существующих объектов Song.
};

int Song::count = 0;

class Playlist {
public:
    explicit Playlist(const std::string& name) : name{name} {
        std::cout << "Плейлист создан: " << name << std::endl;
    }

    ~Playlist() {
        std::cout << "Плейлист удалён: " << name << std::endl;
        // Песни не удаляются: плейлист хранит только указатели на них.
    }

    void addSong(Song* song) {
        if (song == nullptr) {
            std::cout << "Нельзя добавить пустую песню!" << std::endl;
            return;
        }

        for (Song* currentSong : songs) {
            if (currentSong == song) {
                std::cout << "Эта песня уже есть в плейлисте!" << std::endl;
                return;
            }
        }

        songs.push_back(song); // Агрегация: плейлист не владеет объектом Song.
        std::cout << "Песня добавлена в плейлист." << std::endl;
    }

    void removeSong(Song* song) {
        if (song == nullptr) {
            std::cout << "Нельзя удалить пустую песню!" << std::endl;
            return;
        }

        for (auto it = songs.begin(); it != songs.end(); ++it) {
            if (*it == song) {
                songs.erase(it); // Удаляется указатель из списка, но не сама песня.
                std::cout << "Песня удалена из плейлиста." << std::endl;
                return;
            }
        }

        std::cout << "Такой песни нет в плейлисте!" << std::endl;
    }

    void printInfo() const {
        std::cout << "Плейлист: " << name << std::endl;

        if (songs.empty()) {
            std::cout << "Плейлист пуст!" << std::endl;
            return;
        }

        std::cout << "Список песен:" << std::endl;
        for (const Song* song : songs) {
            song->printInfo();
        }
    }

private:
    std::string name;
    std::vector<Song*> songs; // Агрегация: песни существуют независимо от плейлиста.
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
  //  std::setlocale(LC_ALL, "");

    std::cout << "========== СОЗДАНИЕ ПЕСЕН ==========" << std::endl;
    std::cout << "Песен до создания: " << Song::getCount() << std::endl;

    {
        Song song1{"Change (In the House of Flies)", "Deftones", 296};
        Song song2{"Digital Bath", "Deftones", 254};
        Song song3{"Be Quiet and Drive (Far Away)", "Deftones", 321};

        std::cout << "Количество существующих песен: "
                  << Song::getCount() << std::endl;

        {
            std::cout << "\n========== СОЗДАНИЕ ПЛЕЙЛИСТА ==========" << std::endl;
            Playlist playlist{"Избранное"};

            std::cout << "\n========== ДОБАВЛЕНИЕ ПЕСЕН ==========" << std::endl;
            playlist.addSong(&song1);
            playlist.addSong(&song2);
            playlist.addSong(&song3);
            playlist.addSong(&song2); // Проверка повторного добавления.
            playlist.addSong(nullptr); // Проверка nullptr.

            playlist.printInfo();

            std::cout << "\n========== УДАЛЕНИЕ ПЕСНИ ИЗ ПЛЕЙЛИСТА ==========" << std::endl;
            playlist.removeSong(&song3);
            playlist.removeSong(&song3); // Проверка удаления отсутствующей песни.
            playlist.removeSong(nullptr);

            std::cout << "\nПесня после удаления из плейлиста всё ещё существует:" << std::endl;
            song3.printInfo();

            std::cout << "\n========== СОЗДАНИЕ ПУСТОГО ПЛЕЙЛИСТА ==========" << std::endl;
            Playlist emptyPlaylist{"Пустой плейлист"};
            emptyPlaylist.printInfo();
        } // Плейлисты уничтожаются, но объекты Song продолжают существовать.

        std::cout << "\n========== ПРОВЕРКА АГРЕГАЦИИ ==========" << std::endl;
        std::cout << "Плейлист уничтожен, но песни существуют:" << std::endl;
        song1.printInfo();
        song2.printInfo();
        song3.printInfo();

        std::cout << "Количество песен после уничтожения плейлиста: "
                  << Song::getCount() << std::endl;

        std::cout << "\n========== ПРОВЕРКА СТАТИЧЕСКОГО СЧЁТЧИКА ==========" << std::endl;
        std::cout << "Песен до создания временной: " << Song::getCount() << std::endl;

        {
            Song temporarySong{"Временная композиция", "Тестовый исполнитель", 185};
            std::cout << "Песен после создания временной: "
                      << Song::getCount() << std::endl;
        }

        std::cout << "Песен после удаления временной: " << Song::getCount() << std::endl;
    }

    std::cout << "\n========== ПРОВЕРКА ПОСЛЕ УНИЧТОЖЕНИЯ ПЕСЕН ==========" << std::endl;
    std::cout << "Количество существующих песен: " << Song::getCount() << std::endl;

    std::cout << "\n========== ЗАВЕРШЕНИЕ ПРОГРАММЫ ==========" << std::endl;
    return 0;
}
