#pragma once
#include <stdexcept>
#include <string>

class TelescopeOverlapException : public std::runtime_error {
private:
    std::string telescopeId_;
    std::string conflictingSessionCode_;

public:
    TelescopeOverlapException(const std::string& telescopeId,
                              const std::string& conflictingSessionCode,
                              const std::string& details)
        : std::runtime_error("Конфликт в графика: телескоп " + telescopeId +
                             " е зает от сесия " + conflictingSessionCode + " (" + details + ")"),
          telescopeId_(telescopeId),
          conflictingSessionCode_(conflictingSessionCode) {}

    explicit TelescopeOverlapException(const std::string& message)
        : std::runtime_error(message) {}

    const std::string& getTelescopeId() const { return telescopeId_; }
    const std::string& getConflictingSessionCode() const { return conflictingSessionCode_; }
};
