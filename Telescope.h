#pragma once
#include <string>

enum class TelescopeType { Refractor, Reflector, Catadioptric };
enum class TelescopeStatus { Free, Busy, Maintenance };

std::string toString(TelescopeType t);
std::string toString(TelescopeStatus s);
TelescopeType parseTelescopeType(const std::string& s);
TelescopeStatus parseTelescopeStatus(const std::string& s);

class Telescope {
private:
    std::string inventoryId_;
    std::string model_;
    TelescopeType type_;
    double apertureMm_;
    double focalLengthMm_;
    TelescopeStatus status_;

public:
    Telescope();
    Telescope(const std::string& inventoryId, const std::string& model, TelescopeType type,
              double apertureMm, double focalLengthMm,
              TelescopeStatus status = TelescopeStatus::Free);

    const std::string& getInventoryId() const { return inventoryId_; }
    const std::string& getModel() const { return model_; }
    TelescopeType getType() const { return type_; }
    double getApertureMm() const { return apertureMm_; }
    double getFocalLengthMm() const { return focalLengthMm_; }
    TelescopeStatus getStatus() const { return status_; }

    void setInventoryId(const std::string& v);
    void setModel(const std::string& v) { model_ = v; }
    void setType(TelescopeType v) { type_ = v; }
    void setApertureMm(double v);
    void setFocalLengthMm(double v);
    void setStatus(TelescopeStatus v) { status_ = v; }

    std::string toString() const;
    std::string toCsv() const;
    static Telescope fromCsv(const std::string& line);
};
