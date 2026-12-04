#pragma once
#include <string>
#include <vector>

std::vector<std::string> splitCsv(const std::string& line, char delim = ',');

std::string sanitize(std::string s);

int timeToMinutes(const std::string& t);

void validateDate(const std::string& d);

std::string padRight(const std::string& s, std::size_t width);
