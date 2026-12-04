#include "Telescope.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include "Utils.h"

std::string toString(TelescopeType t) {
    switch (t) {
        case TelescopeType::Refractor:    return "Refractor";
        case TelescopeType::Reflector:    return "Reflector";
        case TelescopeType::Catadioptric: return "Catadioptric";
    }
    return "Unknown";
}

std::string toString(TelescopeStatus s) {
    switch (s) {
        case TelescopeStatus::Free:        return "Free";
        case TelescopeStatus::Busy:        return "Busy";
        case TelescopeStatus::Maintenance: return "Maintenance";
    }
    return "Unknown";
}

TelescopeType parseTelescopeType(const std::string& s) {
    if (s == "Refractor")    return TelescopeType::Refractor;
    if (s == "Reflector")    return TelescopeType::Reflector;
    if (s == "Catadioptric") return TelescopeType::Catadioptric;
    throw std::invalid_argument("Непознат тип телескоп: " + s);
}

TelescopeStatus parseTelescopeStatus(const std::string& s) {
    if (s == "Free")        return TelescopeStatus::Free;
    if (s == "Busy")        return TelescopeStatus::Busy;
    if (s == "Maintenance") return TelescopeStatus::Maintenance;
    throw std::invalid_argument("Непознат статус на телескоп: " + s);
}

Telescope::Telescope()
    : inventoryId_(""), model_(""), type_(TelescopeType::Refractor),
      apertureMm_(0.0), focalLengthMm_(0.0), status_(TelescopeStatus::Free) {}

Telescope::Telescope(const std::string& inventoryId, const std::string& model, TelescopeType type,
                     double apertureMm, double focalLengthMm, TelescopeStatus status)
    : inventoryId_(inventoryId), model_(model), type_(type),
      apertureMm_(0.0), focalLengthMm_(0.0), status_(status) {
    if (inventoryId.empty()) throw std::invalid_argument("Инвентарният номер не може да е празен");
    setApertureMm(apertureMm);
    setFocalLengthMm(focalLengthMm);
}

void Telescope::setInventoryId(const std::string& v) {
    if (v.empty()) throw std::invalid_argument("Инвентарният номер не може да е празен");
    inventoryId_ = v;
}

void Telescope::setApertureMm(double v) {
    if (v <= 0.0) throw std::invalid_argument("Апертурата трябва да е положителна");
    apertureMm_ = v;
}

void Telescope::setFocalLengthMm(double v) {
    if (v <= 0.0) throw std::invalid_argument("Фокусното разстояние трябва да е положително");
    focalLengthMm_ = v;
}

std::string Telescope::toString() const {
    std::ostringstream os;
    os << std::left << padRight(inventoryId_, 8) << padRight(model_, 24)
       << padRight(::toString(type_), 14) << "D=" << std::setw(5) << apertureMm_
       << "mm f=" << std::setw(6) << focalLengthMm_ << "mm  [" << ::toString(status_) << "]";
    return os.str();
}

std::string Telescope::toCsv() const {
    std::ostringstream os;
    os << std::setprecision(10) << sanitize(inventoryId_) << ',' << sanitize(model_) << ','
       << ::toString(type_) << ',' << apertureMm_ << ',' << focalLengthMm_ << ','
       << ::toString(status_);
    return os.str();
}

Telescope Telescope::fromCsv(const std::string& line) {
    auto p = splitCsv(line);
    if (p.size() != 6) throw std::invalid_argument("Невалиден ред за телескоп: " + line);
    return Telescope(p[0], p[1], parseTelescopeType(p[2]),
                     std::stod(p[3]), std::stod(p[4]), parseTelescopeStatus(p[5]));
}
