#include "CelestialBody.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include "Utils.h"

std::string toString(BodyType t) {
    switch (t) {
        case BodyType::Star:     return "Star";
        case BodyType::Planet:   return "Planet";
        case BodyType::Galaxy:   return "Galaxy";
        case BodyType::Nebula:   return "Nebula";
        case BodyType::Asteroid: return "Asteroid";
    }
    return "Unknown";
}

BodyType parseBodyType(const std::string& s) {
    if (s == "Star")     return BodyType::Star;
    if (s == "Planet")   return BodyType::Planet;
    if (s == "Galaxy")   return BodyType::Galaxy;
    if (s == "Nebula")   return BodyType::Nebula;
    if (s == "Asteroid") return BodyType::Asteroid;
    throw std::invalid_argument("Непознат тип небесно тяло: " + s);
}

CelestialBody::CelestialBody()
    : catalogId_(""), name_(""), type_(BodyType::Star), constellation_(""),
      magnitude_(0.0), declination_(0.0), rightAscension_(0.0) {}

CelestialBody::CelestialBody(const std::string& catalogId, const std::string& name, BodyType type,
                             const std::string& constellation, double magnitude,
                             double declination, double rightAscension)
    : catalogId_(catalogId), name_(name), type_(type), constellation_(constellation),
      magnitude_(magnitude), declination_(0.0), rightAscension_(0.0) {
    setCatalogId(catalogId);
    setDeclination(declination);
    setRightAscension(rightAscension);
}

void CelestialBody::setCatalogId(const std::string& v) {
    if (v.empty()) throw std::invalid_argument("Каталожният номер не може да е празен");

    bool IsNGC = v.rfind("NGC",0)==0;
    bool IsM = v.rfind("M",0)==0;
    bool IsIC = v.rfind("IC",0)==0;
    if (!IsNGC&&!IsM&&!IsIC&&type_!= BodyType::Planet){
        throw std::invalid_argument("Номерът трябва да започва с NGC,M или IC: " + v);
    }

    catalogId_ = v;
}

void CelestialBody::setDeclination(double v) {
    if (v < -90.0 || v > 90.0) throw std::invalid_argument("Деклинацията трябва да е в [-90, 90]");
    declination_ = v;
}

void CelestialBody::setRightAscension(double v) {
    if (v < 0.0 || v >= 24.0) throw std::invalid_argument("Ректасцензията трябва да е в [0, 24)");
    rightAscension_ = v;
}

std::string CelestialBody::toString() const {
    std::ostringstream os;
    os << std::left << padRight(catalogId_, 9) << padRight(name_, 20)
       << padRight(::toString(type_), 10) << padRight(constellation_, 14)
       << "mag " << std::fixed << std::setprecision(2) << std::setw(6) << magnitude_
       << " Dec " << std::setw(7) << declination_ << " RA " << rightAscension_ << "h";
    return os.str();
}

std::string CelestialBody::toCsv() const {
    std::ostringstream os;
    os << std::setprecision(10) << sanitize(catalogId_) << ',' << sanitize(name_) << ','
       << ::toString(type_) << ',' << sanitize(constellation_) << ',' << magnitude_ << ','
       << declination_ << ',' << rightAscension_;
    return os.str();
}

CelestialBody CelestialBody::fromCsv(const std::string& line) {
    auto p = splitCsv(line);
    if (p.size() != 7) throw std::invalid_argument("Невалиден ред за небесно тяло: " + line);
    return CelestialBody(p[0], p[1], parseBodyType(p[2]), p[3],
                         std::stod(p[4]), std::stod(p[5]), std::stod(p[6]));
}
