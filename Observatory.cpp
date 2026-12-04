#include "Observatory.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include "Exceptions.h"
#include "Utils.h"

Observatory::Observatory(const std::string& dataDir) {
    loadAll(dataDir);
}

std::shared_ptr<CelestialBody> Observatory::findBody(const std::string& catalogId) const {
    auto it = std::find_if(bodies_.begin(), bodies_.end(),
        [&](const std::shared_ptr<CelestialBody>& b) { return b->getCatalogId() == catalogId; });
    return it == bodies_.end() ? nullptr : *it;
}

std::shared_ptr<Telescope> Observatory::findTelescope(const std::string& inventoryId) const {
    auto it = std::find_if(telescopes_.begin(), telescopes_.end(),
        [&](const std::shared_ptr<Telescope>& t) { return t->getInventoryId() == inventoryId; });
    return it == telescopes_.end() ? nullptr : *it;
}

std::shared_ptr<CelestialBody> Observatory::addBody(const CelestialBody& body) {
    if (findBody(body.getCatalogId()))
        throw std::invalid_argument("Небесно тяло с номер " + body.getCatalogId() + " вече съществува");
    auto p = std::make_shared<CelestialBody>(body);
    bodies_.push_back(p);
    return p;
}

std::shared_ptr<Telescope> Observatory::addTelescope(const Telescope& telescope) {
    if (findTelescope(telescope.getInventoryId()))
        throw std::invalid_argument("Телескоп с номер " + telescope.getInventoryId() + " вече съществува");
    auto p = std::make_shared<Telescope>(telescope);
    telescopes_.push_back(p);
    return p;
}

const ObservationSession& Observatory::scheduleSession(
        const std::string& code, const std::string& date,
        const std::string& start, const std::string& end,
        const std::string& astronomer, const std::string& telescopeId,
        const std::string& bodyId, double weatherIndex, const std::string& notes) {
    auto telescope = findTelescope(telescopeId);
    if (!telescope) throw std::invalid_argument("Непознат телескоп: " + telescopeId);
    auto body = findBody(bodyId);
    if (!body) throw std::invalid_argument("Непознато небесно тяло: " + bodyId);
    if (telescope->getStatus() == TelescopeStatus::Maintenance)
        throw std::invalid_argument("Телескоп " + telescopeId + " е в профилактика");

    for (const auto& s : sessions_)
        if (s->getCode() == code)
            throw std::invalid_argument("Сесия с код " + code + " вече съществува");

    auto session = std::make_unique<ObservationSession>(
        code, date, start, end, astronomer, telescope, body, weatherIndex, notes);

    if (const ObservationSession* c = findConflict(telescopeId, date, start, end))
        throw TelescopeOverlapException(telescopeId, c->getCode(),
            c->getDate() + " " + c->getStartTime() + "-" + c->getEndTime());

    sessions_.push_back(std::move(session));
    return *sessions_.back();
}

const ObservationSession* Observatory::findConflict(const std::string& telescopeId,
                                                    const std::string& date,
                                                    const std::string& start,
                                                    const std::string& end) const {
    for (const auto& s : sessions_)
        if (s->getTelescope()->getInventoryId() == telescopeId && s->overlapsWith(date, start, end))
            return s.get();
    return nullptr;
}

std::vector<const ObservationSession*> Observatory::filterByAstronomer(const std::string& name) const {
    std::vector<const ObservationSession*> out;
    for (const auto& s : sessions_)
        if (s->getAstronomer() == name) out.push_back(s.get());
    return out;
}

std::vector<const ObservationSession*> Observatory::filterByBody(const std::string& catalogId) const {
    std::vector<const ObservationSession*> out;
    for (const auto& s : sessions_)
        if (s->getBody()->getCatalogId() == catalogId) out.push_back(s.get());
    return out;
}

void Observatory::sortBodiesByBrightness() {
    std::sort(bodies_.begin(), bodies_.end(),
        [](const std::shared_ptr<CelestialBody>& a, const std::shared_ptr<CelestialBody>& b) {
            return a->getMagnitude() < b->getMagnitude();
        });
}

void Observatory::sortTelescopesByAperture() {
    std::sort(telescopes_.begin(), telescopes_.end(),
        [](const std::shared_ptr<Telescope>& a, const std::shared_ptr<Telescope>& b) {
            return a->getApertureMm() > b->getApertureMm();
        });
}

void Observatory::sortSessionsChronologically() {
    std::sort(sessions_.begin(), sessions_.end(),
        [](const std::unique_ptr<ObservationSession>& a, const std::unique_ptr<ObservationSession>& b) {
            if (a->getDate() != b->getDate()) return a->getDate() < b->getDate();
            return a->startMinutes() < b->startMinutes();
        });
}

void Observatory::printBodies(std::ostream& os) const {
    os << "--- Каталог на небесните тела (" << bodies_.size() << ") ---\n";
    for (const auto& b : bodies_) os << b->toString() << '\n';
}

void Observatory::printTelescopes(std::ostream& os) const {
    os << "--- Телескопи (" << telescopes_.size() << ") ---\n";
    for (const auto& t : telescopes_)
        os << t->toString() << "  сесии: " << (t.use_count() - 1) << '\n';
}

void Observatory::printSessions(const std::vector<const ObservationSession*>& list, std::ostream& os) {
    if (list.empty()) os << "(няма сесии)\n";
    for (const auto* s : list) os << s->toString() << '\n';
}

void Observatory::printLog(std::ostream& os) const {
    std::vector<const ObservationSession*> view;
    for (const auto& s : sessions_) view.push_back(s.get());
    os << "--- Дневник на наблюденията (" << view.size() << ") ---\n";
    printSessions(view, os);
}

void Observatory::saveAll(const std::string& dir) const {
    namespace fs = std::filesystem;
    fs::create_directories(dir);

    std::ofstream fBodies(fs::path(dir) / "bodies.csv");
    std::ofstream fTelescopes(fs::path(dir) / "telescopes.csv");
    std::ofstream fSessions(fs::path(dir) / "sessions.csv");
    if (!fBodies || !fTelescopes || !fSessions)
        throw std::runtime_error("Неуспешно отваряне на файл за запис в " + dir);

    fBodies << "catalogId,name,type,constellation,magnitude,declination,rightAscension\n";
    for (const auto& b : bodies_) fBodies << b->toCsv() << '\n';
    fTelescopes << "inventoryId,model,type,apertureMm,focalLengthMm,status\n";
    for (const auto& t : telescopes_) fTelescopes << t->toCsv() << '\n';
    fSessions << "code,date,start,end,astronomer,telescopeId,bodyId,weatherIndex,notes\n";
    for (const auto& s : sessions_) fSessions << s->toCsv() << '\n';
}

void Observatory::loadAll(const std::string& dir) {
    namespace fs = std::filesystem;
    Observatory tmp;

    auto readLines = [&](const char* file) {
        std::ifstream in(fs::path(dir) / file);
        if (!in) throw std::runtime_error(std::string("Не може да се отвори файл: ") + file);
        std::vector<std::string> lines;
        std::string line;
        std::getline(in, line);
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) lines.push_back(line);
        }
        return lines;
    };

    for (const auto& l : readLines("bodies.csv")) tmp.addBody(CelestialBody::fromCsv(l));
    for (const auto& l : readLines("telescopes.csv")) tmp.addTelescope(Telescope::fromCsv(l));
    for (const auto& l : readLines("sessions.csv")) {
        auto p = splitCsv(l);
        if (p.size() != 9) throw std::invalid_argument("Невалиден ред за сесия: " + l);
        tmp.scheduleSession(p[0], p[1], p[2], p[3], p[4], p[5], p[6], std::stod(p[7]), p[8]);
    }
    *this = std::move(tmp);
}
