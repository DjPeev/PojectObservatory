# UML клас-диаграма

Легенда:
- `-` private, `+` public, `$` static
- `*--` композиция (Observatory притежава сесиите чрез `unique_ptr`)
- `o--` агрегация (телата и телескопите се споделят чрез `shared_ptr`)
- `-->` асоциация (сесията сочи към телескоп и тяло)
- `--|>` наследяване
- `..>` зависимост (използва / хвърля)

```mermaid
classDiagram
    direction LR

    class BodyType {
        <<enumeration>>
        Star
        Planet
        Galaxy
        Nebula
        Asteroid
    }

    class TelescopeType {
        <<enumeration>>
        Refractor
        Reflector
        Catadioptric
    }

    class TelescopeStatus {
        <<enumeration>>
        Free
        Busy
        Maintenance
    }

    class CelestialBody {
        -string catalogId_
        -string name_
        -BodyType type_
        -string constellation_
        -double magnitude_
        -double declination_
        -double rightAscension_
        +CelestialBody()
        +CelestialBody(catalogId, name, type, constellation, magnitude, declination, rightAscension)
        +getCatalogId() string
        +getName() string
        +getType() BodyType
        +getConstellation() string
        +getMagnitude() double
        +getDeclination() double
        +getRightAscension() double
        +setCatalogId(string)
        +setName(string)
        +setType(BodyType)
        +setConstellation(string)
        +setMagnitude(double)
        +setDeclination(double)
        +setRightAscension(double)
        +toString() string
        +toCsv() string
        +fromCsv(string line)$ CelestialBody
    }

    class Telescope {
        -string inventoryId_
        -string model_
        -TelescopeType type_
        -double apertureMm_
        -double focalLengthMm_
        -TelescopeStatus status_
        +Telescope()
        +Telescope(inventoryId, model, type, apertureMm, focalLengthMm, status)
        +getInventoryId() string
        +getModel() string
        +getType() TelescopeType
        +getApertureMm() double
        +getFocalLengthMm() double
        +getStatus() TelescopeStatus
        +setInventoryId(string)
        +setModel(string)
        +setType(TelescopeType)
        +setApertureMm(double)
        +setFocalLengthMm(double)
        +setStatus(TelescopeStatus)
        +toString() string
        +toCsv() string
        +fromCsv(string line)$ Telescope
    }

    class ObservationSession {
        -string code_
        -string date_
        -string startTime_
        -string endTime_
        -string astronomer_
        -shared_ptr~Telescope~ telescope_
        -shared_ptr~CelestialBody~ body_
        -double weatherIndex_
        -string notes_
        -validateTimes(start, end) void
        +ObservationSession()
        +ObservationSession(code, date, startTime, endTime, astronomer, telescope, body, weatherIndex, notes)
        +getCode() string
        +getDate() string
        +getStartTime() string
        +getEndTime() string
        +getAstronomer() string
        +getTelescope() shared_ptr~Telescope~
        +getBody() shared_ptr~CelestialBody~
        +getWeatherIndex() double
        +getNotes() string
        +setCode(string)
        +setDate(string)
        +setTimeWindow(start, end)
        +setAstronomer(string)
        +setTelescope(shared_ptr~Telescope~)
        +setBody(shared_ptr~CelestialBody~)
        +setWeatherIndex(double)
        +setNotes(string)
        +startMinutes() int
        +endMinutes() int
        +overlapsWith(date, start, end) bool
        +toString() string
        +toCsv() string
    }

    class Observatory {
        -vector~shared_ptr~CelestialBody~~ bodies_
        -vector~shared_ptr~Telescope~~ telescopes_
        -vector~unique_ptr~ObservationSession~~ sessions_
        +Observatory()
        +Observatory(dataDir)
        +getBodies() vector~shared_ptr~CelestialBody~~
        +getTelescopes() vector~shared_ptr~Telescope~~
        +getSessions() vector~unique_ptr~ObservationSession~~
        +findBody(catalogId) shared_ptr~CelestialBody~
        +findTelescope(inventoryId) shared_ptr~Telescope~
        +addBody(CelestialBody) shared_ptr~CelestialBody~
        +addTelescope(Telescope) shared_ptr~Telescope~
        +scheduleSession(code, date, start, end, astronomer, telescopeId, bodyId, weatherIndex, notes) ObservationSession
        +findConflict(telescopeId, date, start, end) ObservationSession*
        +filterByAstronomer(name) vector~ObservationSession*~
        +filterByBody(catalogId) vector~ObservationSession*~
        +sortBodiesByBrightness() void
        +sortSessionsChronologically() void
        +printBodies(ostream) void
        +printTelescopes(ostream) void
        +printSessions(list, ostream)$ void
        +printLog(ostream) void
        +bodyCount() size_t
        +telescopeCount() size_t
        +sessionCount() size_t
        +saveAll(dir) void
        +loadAll(dir) void
    }

    class runtime_error {
        <<std>>
        +what() const char*
    }

    class TelescopeOverlapException {
        -string telescopeId_
        -string conflictingSessionCode_
        +TelescopeOverlapException(telescopeId, conflictingSessionCode, details)
        +TelescopeOverlapException(message)
        +getTelescopeId() string
        +getConflictingSessionCode() string
    }

    Observatory "1" *-- "0..*" ObservationSession : unique_ptr (притежава)
    Observatory "1" o-- "0..*" CelestialBody : shared_ptr (споделя)
    Observatory "1" o-- "0..*" Telescope : shared_ptr (споделя)
    ObservationSession "0..*" --> "1" Telescope : shared_ptr
    ObservationSession "0..*" --> "1" CelestialBody : shared_ptr
    CelestialBody --> BodyType
    Telescope --> TelescopeType
    Telescope --> TelescopeStatus
    TelescopeOverlapException --|> runtime_error
    Observatory ..> TelescopeOverlapException : throws
```
