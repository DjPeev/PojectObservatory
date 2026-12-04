#include "Utils.h"
#include <sstream>
#include <stdexcept>

std::vector<std::string> splitCsv(const std::string& line, char delim) {
    std::vector<std::string> parts;
    std::string item;
    std::stringstream ss(line);
    while (std::getline(ss, item, delim)) parts.push_back(item);
    if (!line.empty() && line.back() == delim) parts.push_back("");
    return parts;
}

std::string sanitize(std::string s) {
    for (char& c : s) {
        if (c == ',') c = ';';
        else if (c == '\n' || c == '\r') c = ' ';
    }
    return s;
}

static bool digitsOnly(const std::string& s, std::size_t skip1, std::size_t skip2 = 99) {
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (i == skip1 || i == skip2) continue;
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

int timeToMinutes(const std::string& t) {
    if (t.size() != 5 || t[2] != ':' || !digitsOnly(t, 2))
        throw std::invalid_argument("Невалиден час (очакван формат HH:MM): " + t);
    int h = std::stoi(t.substr(0, 2));
    int m = std::stoi(t.substr(3, 2));
    if (h > 23 || m > 59)
        throw std::invalid_argument("Часът е извън допустимия диапазон: " + t);
    return h * 60 + m;
}

void validateDate(const std::string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-' || !digitsOnly(d, 4, 7))
        throw std::invalid_argument("Невалидна дата (очакван формат YYYY-MM-DD): " + d);
    int y = std::stoi(d.substr(0, 4));
    int m = std::stoi(d.substr(5, 2));
    int day = std::stoi(d.substr(8, 2));

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (leap) daysInMonth[1] = 29;

    if (y < 1900 || m < 1 || m > 12 || day < 1 || day > daysInMonth[m - 1])
        throw std::invalid_argument("Невалидна дата: " + d);
}

std::string padRight(const std::string& s, std::size_t width) {
    std::size_t chars = 0;
    for (unsigned char c : s) if ((c & 0xC0) != 0x80) ++chars;
    return chars >= width ? s : s + std::string(width - chars, ' ');
}
