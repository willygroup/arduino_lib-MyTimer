# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## (v2.0.0) - 2026-12-28

### Added
- Rollover-safe elapsed time calculation using subtraction (`millis() - _startTime`), preventing overflow bugs after ~49.7 days.
- Drift-free periodic mode in `isExpired(true)` by advancing `_startTime` by the exact duration instead of resetting to `millis()`.
- Progress inspection methods: `elapsed()` and `remaining()`.
- `start(uint32_t duration)` overload to update duration and start the timer in a single call.
- Strongly-typed `enum class TimeUnit : uint8_t` (`TimeUnit::MSECS`, `TimeUnit::SECS`) while keeping legacy `MSECS` and `SECS` aliases.
- Cross-architecture compatibility (`architectures=*` in `library.properties`).
- GitHub Actions CI workflow (`.github/workflows/ci.yml`) for `arduino-lint` and multi-board example compilation (AVR and ESP32).
- Local `Makefile` for automated linting, tool installation, and example compilation.
- New example `examples/oneShotAndProgress/oneShotAndProgress.ino` demonstrating one-shot mode and progress tracking.
- `README.md` and `CHANGELOG.md` documentation files.

### Changed
- Renamed core API methods for clarity and idiomatic C++ style:
  - `setAlarm()` -> `start()`
  - `setAlarm(time)` -> `start(duration)`
  - `setAlarmTime(time)` -> `setDuration(duration)`
  - `checkAlarm(setAgain)` -> `isExpired(autoRestart = false)`
  - `cancel()` -> `stop()`
  - `isSetted()` -> `isRunning()`
  - `setMeasureUnit(unit)` -> `setTimeUnit(unit)`
- Stored all durations internally in milliseconds (`uint32_t`) to eliminate truncation inaccuracies when using `TimeUnit::SECS`.
- Consolidated constructors into a single constructor with default arguments and in-class member initialization.
- Updated `keywords.txt` with proper tab separators and added all new methods and types.
- Updated `library.properties` URL to match the repository path and bumped version to `2.0.0`.

### Deprecated
- Legacy v1.0.0 methods (`begin()`, `setAlarm()`, `setAlarmTime()`, `checkAlarm()`, `cancel()`, `isSetted()`, `setMeasureUnit()`) are kept as inline `[[deprecated]]` wrappers for backward compatibility and will be removed in a future major release.

### Fixed
- Fixed integer overflow comparison bug (`millis() >= initTime + alarmTime`) during 32-bit `millis()` rollover.
- Fixed premature expiration when using `SECS` due to integer division truncation (`millis() / 1000`).
- Fixed uninitialized member variables when using the default constructor.
- Removed duplicate `setAlarm` entry in `keywords.txt`.

## (v1.0.0) - 2023-02-27

### Added
- Initial release of `MyTimer` non-blocking timer library based on `millis()`.
- Support for milliseconds (`MSECS`) and seconds (`SECS`).
- Basic alarm methods (`begin`, `setAlarm`, `setAlarmTime`, `checkAlarm`, `cancel`, `isSetted`, `setMeasureUnit`).
- Initial examples (`mytimer_test` and `multipleTimer`).

---
Compare releases on GitHub:
- v2.0.0: https://github.com/willygroup/arduino_lib-MyTimer/compare/v1.0.0...v2.0.0
- v1.0.0: https://github.com/willygroup/arduino_lib-MyTimer/releases/tag/v1.0.0

