#pragma once
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "CelestialBody.h"
#include "ObservationSession.h"
#include "Telescope.h"

class Observatory {
private:
    std::vector<std::shared_ptr<CelestialBody>> bodies_;
    std::vector<std::shared_ptr<Telescope>> telescopes_;
    std::vector<std::unique_ptr<ObservationSession>> sessions_;

public:
    Observatory() = default;
    explicit Observatory(const std::string& dataDir);

    Observatory(const Observatory&) = delete;
    Observatory& operator=(const Observatory&) = delete;
    Observatory(Observatory&&) = default;
    Observatory& operator=(Observatory&&) = default;

    const std::vector<std::shared_ptr<CelestialBody>>& getBodies() const { return bodies_; }
    const std::vector<std::shared_ptr<Telescope>>& getTelescopes() const { return telescopes_; }
    const std::vector<std::unique_ptr<ObservationSession>>& getSessions() const { return sessions_; }

    std::shared_ptr<CelestialBody> findBody(const std::string& catalogId) const;
    std::shared_ptr<Telescope> findTelescope(const std::string& inventoryId) const;
    std::shared_ptr<CelestialBody> addBody(const CelestialBody& body);
    std::shared_ptr<Telescope> addTelescope(const Telescope& telescope);

    const ObservationSession& scheduleSession(const std::string& code, const std::string& date,
                                              const std::string& start, const std::string& end,
                                              const std::string& astronomer,
                                              const std::string& telescopeId,
                                              const std::string& bodyId,
                                              double weatherIndex, const std::string& notes = "");

    const ObservationSession* findConflict(const std::string& telescopeId, const std::string& date,
                                           const std::string& start, const std::string& end) const;

    std::vector<const ObservationSession*> filterByAstronomer(const std::string& name) const;
    std::vector<const ObservationSession*> filterByBody(const std::string& catalogId) const;

    void sortBodiesByBrightness();
    void sortTelescopesByAperture();
    void sortSessionsChronologically();

    void printBodies(std::ostream& os = std::cout) const;
    void printTelescopes(std::ostream& os = std::cout) const;
    static void printSessions(const std::vector<const ObservationSession*>& list,
                              std::ostream& os = std::cout);
    void printLog(std::ostream& os = std::cout) const;

    std::size_t bodyCount() const { return bodies_.size(); }
    std::size_t telescopeCount() const { return telescopes_.size(); }
    std::size_t sessionCount() const { return sessions_.size(); }

    void saveAll(const std::string& dir) const;
    void loadAll(const std::string& dir);
};
