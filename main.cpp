#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
#include "Exceptions.h"
#include "Observatory.h"

namespace {

std::string ask(const std::string& prompt) {
    std::cout << prompt << ": ";
    std::string s;
    std::getline(std::cin, s);
    return s;
}

double askDouble(const std::string& prompt) {
    return std::stod(ask(prompt));
}

BodyType askBodyType() {
    std::cout << "Тип: 1) Star 2) Planet 3) Galaxy 4) Nebula 5) Asteroid\n";
    switch (std::stoi(ask("Избор"))) {
        case 1: return BodyType::Star;
        case 2: return BodyType::Planet;
        case 3: return BodyType::Galaxy;
        case 4: return BodyType::Nebula;
        case 5: return BodyType::Asteroid;
    }
    throw std::invalid_argument("Невалиден избор за тип");
}

TelescopeType askTelescopeType() {
    std::cout << "Тип: 1) Рефрактор 2) Рефлектор 3) Катадиоптричен\n";
    switch (std::stoi(ask("Избор"))) {
        case 1: return TelescopeType::Refractor;
        case 2: return TelescopeType::Reflector;
        case 3: return TelescopeType::Catadioptric;
    }
    throw std::invalid_argument("Невалиден избор за тип");
}

TelescopeStatus askStatus() {
    std::cout << "Статус: 1) Свободен 2) Зает 3) В профилактика\n";
    switch (std::stoi(ask("Избор"))) {
        case 1: return TelescopeStatus::Free;
        case 2: return TelescopeStatus::Busy;
        case 3: return TelescopeStatus::Maintenance;
    }
    throw std::invalid_argument("Невалиден избор за статус");
}

void seedDemoData(Observatory& obs) {
    obs.addBody(CelestialBody("M31", "Андромеда", BodyType::Galaxy, "Andromeda", 3.44, 41.27, 0.71));
    obs.addBody(CelestialBody("M42", "Орион (мъглявина)", BodyType::Nebula, "Orion", 4.0, -5.39, 5.59));
    obs.addBody(CelestialBody("M45", "Плеяди", BodyType::Star, "Taurus", 1.6, 24.12, 3.79));
    obs.addBody(CelestialBody("NGC7000", "Северна Америка", BodyType::Nebula, "Cygnus", 4.0, 44.33, 20.98));
    obs.addBody(CelestialBody("JUP", "Юпитер", BodyType::Planet, "Gemini", -2.2, 22.0, 7.5));

    obs.addTelescope(Telescope("T-01", "Sky-Watcher 120ED", TelescopeType::Refractor, 120, 900));
    obs.addTelescope(Telescope("T-02", "Celestron C8", TelescopeType::Catadioptric, 203, 2032));
    obs.addTelescope(Telescope("T-03", "Dobsonian 12\"", TelescopeType::Reflector, 305, 1500,
                               TelescopeStatus::Maintenance));
}

void printMenu() {
    std::cout << "\n===== Астрономическа обсерватория =====\n"
                 " 1. Добави небесно тяло\n"
                 " 2. Добави телескоп\n"
                 " 3. Насрочи наблюдателна сесия\n"
                 " 4. Каталог по яркост\n"
                 " 5. Списък телескопи\n"
                 " 6. Сесии по астроном\n"
                 " 7. Сесии по наблюдаван обект\n"
                 " 8. Дневник на наблюденията\n"
                 " 9. Запис във файлове (CSV)\n"
                 "10. Зареждане от файлове (CSV)\n"
                 " 0. Изход\n";
}

}

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    const std::string dataDir = (argc > 1) ? argv[1] : "data";
    Observatory obs;

    try {
        obs = Observatory(dataDir);
        std::cout << "Заредени данни от '" << dataDir << "'.\n";
    } catch (const std::exception& e) {
        seedDemoData(obs);
        std::cout << "Данните не бяха заредени (" << e.what() << ").\n"
                  << "Заредени са примерни записи.\n";
    }

    while (true) {
        printMenu();
        std::string choice = ask("Избор");
        if (!std::cin) break;
        try {
            if (choice == "0") break;
            else if (choice == "1") {
                std::string id = ask("Каталожен номер (M/NGC/IC)");
                std::string name = ask("Име");
                BodyType type = askBodyType();
                std::string con = ask("Съзвездие");
                double mag = askDouble("Звездна величина");
                double dec = askDouble("Деклинация (-90..90)");
                double ra = askDouble("Ректасцензия (0..24)");
                obs.addBody(CelestialBody(id, name, type, con, mag, dec, ra));
                std::cout << "Добавено.\n";
            } else if (choice == "2") {
                std::string id = ask("Инвентарен номер");
                std::string model = ask("Модел");
                TelescopeType type = askTelescopeType();
                double ap = askDouble("Апертура (мм)");
                double fl = askDouble("Фокусно разстояние (мм)");
                TelescopeStatus st = askStatus();
                obs.addTelescope(Telescope(id, model, type, ap, fl, st));
                std::cout << "Добавено.\n";
            } else if (choice == "3") {
                std::string code = ask("Код на сесията");
                std::string date = ask("Дата (YYYY-MM-DD)");
                std::string start = ask("Начален час (HH:MM)");
                std::string end = ask("Краен час (HH:MM)");
                std::string astr = ask("Астроном");
                std::string tel = ask("Телескоп (инв. номер)");
                std::string body = ask("Обект (каталожен номер)");
                double weather = askDouble("Метео индекс (0-10)");
                std::string notes = ask("Бележки");
                const auto& s = obs.scheduleSession(code, date, start, end, astr, tel, body, weather, notes);
                std::cout << "Насрочена: " << s.toString() << '\n';
            } else if (choice == "4") {
                obs.sortBodiesByBrightness();
                obs.printBodies();
            } else if (choice == "5") {
                obs.sortTelescopesByAperture();
                obs.printTelescopes();
            } else if (choice == "6") {
                Observatory::printSessions(obs.filterByAstronomer(ask("Астроном")));
            } else if (choice == "7") {
                Observatory::printSessions(obs.filterByBody(ask("Каталожен номер")));
            } else if (choice == "8") {
                obs.sortSessionsChronologically();
                obs.printLog();
            } else if (choice == "9") {
                obs.saveAll(dataDir);
                std::cout << "Записано в '" << dataDir << "'.\n";
            } else if (choice == "10") {
                obs.loadAll(dataDir);
                std::cout << "Заредено от '" << dataDir << "'.\n";
            } else {
                std::cout << "Непознат избор.\n";
            }
        } catch (const TelescopeOverlapException& e) {
            std::cout << "ГРЕШКА (припокриване): " << e.what() << '\n';
            std::cout << "Телескоп " << e.getTelescopeId() << " е зает от сесия "
                      << e.getConflictingSessionCode()
                      << ". Изберете друг телескоп или друг час.\n";
        } catch (const std::exception& e) {
            std::cout << "ГРЕШКА: " << e.what() << '\n';
        }
    }
    std::cout << "Довиждане!\n";
    return 0;
}
