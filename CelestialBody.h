#pragma once
#include <string>

enum class BodyType { Star, Planet, Galaxy, Nebula, Asteroid };

std::string toString(BodyType t);
BodyType parseBodyType(const std::string& s);

class CelestialBody {
private:
    std::string catalogId_;
    std::string name_;
    BodyType type_;
    std::string constellation_;
    double magnitude_;
    double declination_;
    double rightAscension_;

public:
    CelestialBody();
    CelestialBody(const std::string& catalogId, const std::string& name, BodyType type,
                  const std::string& constellation, double magnitude,
                  double declination, double rightAscension);

    const std::string& getCatalogId() const { return catalogId_; }
    const std::string& getName() const { return name_; }
    BodyType getType() const { return type_; }
    const std::string& getConstellation() const { return constellation_; }
    double getMagnitude() const { return magnitude_; }
    double getDeclination() const { return declination_; }
    double getRightAscension() const { return rightAscension_; }

    void setCatalogId(const std::string& v);
    void setName(const std::string& v) { name_ = v; }
    void setType(BodyType v) { type_ = v; }
    void setConstellation(const std::string& v) { constellation_ = v; }
    void setMagnitude(double v) { magnitude_ = v; }
    void setDeclination(double v);
    void setRightAscension(double v);

    std::string toString() const;
    std::string toCsv() const;
    static CelestialBody fromCsv(const std::string& line);
};
