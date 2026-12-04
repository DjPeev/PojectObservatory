#include "ObservationSession.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include "Utils.h"

void ObservationSession::validateTimes(const std::string& start, const std::string& end) const {
    if (timeToMinutes(start) >= timeToMinutes(end))
        throw std::invalid_argument("Началният час трябва да е преди крайния");
}

ObservationSession::ObservationSession()
    : code_(""), date_("1970-01-01"), startTime_("00:00"), endTime_("00:01"),
      astronomer_(""), telescope_(nullptr), body_(nullptr), weatherIndex_(0.0), notes_("") {}

ObservationSession::ObservationSession(const std::string& code, const std::string& date,
                                       const std::string& startTime, const std::string& endTime,
                                       const std::string& astronomer,
                                       std::shared_ptr<Telescope> telescope,
                                       std::shared_ptr<CelestialBody> body,
                                       double weatherIndex, const std::string& notes)
    : code_(code), date_(date), startTime_(startTime), endTime_(endTime),
      astronomer_(astronomer), telescope_(std::move(telescope)), body_(std::move(body)),
      weatherIndex_(0.0), notes_(notes) {
    if (code.empty()) throw std::invalid_argument("Кодът на сесията не може да е празен");
    if (astronomer.empty()) throw std::invalid_argument("Липсва отговорен астроном");
    if (!telescope_ || !body_) throw std::invalid_argument("Сесията изисква телескоп и небесно тяло");
    validateDate(date);
    validateTimes(startTime, endTime);
    setWeatherIndex(weatherIndex);
}

void ObservationSession::setDate(const std::string& v) {
    validateDate(v);
    date_ = v;
}

void ObservationSession::setTimeWindow(const std::string& start, const std::string& end) {
    validateTimes(start, end);
    startTime_ = start;
    endTime_ = end;
}

void ObservationSession::setWeatherIndex(double v) {
    if (v < 0.0 || v > 10.0) throw std::invalid_argument("Метеорологичният индекс трябва да е в [0, 10]");
    weatherIndex_ = v;
}

int ObservationSession::startMinutes() const { return timeToMinutes(startTime_); }
int ObservationSession::endMinutes() const { return timeToMinutes(endTime_); }

bool ObservationSession::overlapsWith(const std::string& date, const std::string& start,
                                      const std::string& end) const {
    if (date != date_) return false;
    return timeToMinutes(start) < endMinutes() && startMinutes() < timeToMinutes(end);
}

std::string ObservationSession::toString() const {
    std::ostringstream os;
    os << "[" << code_ << "] " << date_ << " " << startTime_ << "-" << endTime_
       << " | " << astronomer_
       << " | " << telescope_->getInventoryId() << " (" << telescope_->getModel() << ")"
       << " | " << body_->getCatalogId() << " " << body_->getName()
       << " | метео " << std::fixed << std::setprecision(1) << weatherIndex_ << "/10";
    if (!notes_.empty()) os << " | " << notes_;
    return os.str();
}

std::string ObservationSession::toCsv() const {
    std::ostringstream os;
    os << std::setprecision(10) << sanitize(code_) << ',' << date_ << ',' << startTime_ << ','
       << endTime_ << ',' << sanitize(astronomer_) << ',' << sanitize(telescope_->getInventoryId())
       << ',' << sanitize(body_->getCatalogId()) << ',' << weatherIndex_ << ',' << sanitize(notes_);
    return os.str();
}
