#pragma once
#include <memory>
#include <string>
#include "CelestialBody.h"
#include "Telescope.h"

class ObservationSession {
private:
    std::string code_;
    std::string date_;
    std::string startTime_;
    std::string endTime_;
    std::string astronomer_;
    std::shared_ptr<Telescope> telescope_;
    std::shared_ptr<CelestialBody> body_;
    double weatherIndex_;
    std::string notes_;

    void validateTimes(const std::string& start, const std::string& end) const;

public:
    ObservationSession();
    ObservationSession(const std::string& code, const std::string& date,
                       const std::string& startTime, const std::string& endTime,
                       const std::string& astronomer,
                       std::shared_ptr<Telescope> telescope,
                       std::shared_ptr<CelestialBody> body,
                       double weatherIndex, const std::string& notes = "");

    const std::string& getCode() const { return code_; }
    const std::string& getDate() const { return date_; }
    const std::string& getStartTime() const { return startTime_; }
    const std::string& getEndTime() const { return endTime_; }
    const std::string& getAstronomer() const { return astronomer_; }
    std::shared_ptr<Telescope> getTelescope() const { return telescope_; }
    std::shared_ptr<CelestialBody> getBody() const { return body_; }
    double getWeatherIndex() const { return weatherIndex_; }
    const std::string& getNotes() const { return notes_; }

    void setCode(const std::string& v) { code_ = v; }
    void setDate(const std::string& v);
    void setTimeWindow(const std::string& start, const std::string& end);
    void setAstronomer(const std::string& v) { astronomer_ = v; }
    void setTelescope(std::shared_ptr<Telescope> v) { telescope_ = std::move(v); }
    void setBody(std::shared_ptr<CelestialBody> v) { body_ = std::move(v); }
    void setWeatherIndex(double v);
    void setNotes(const std::string& v) { notes_ = v; }

    int startMinutes() const;
    int endMinutes() const;

    bool overlapsWith(const std::string& date, const std::string& start, const std::string& end) const;

    std::string toString() const;
    std::string toCsv() const;
};
