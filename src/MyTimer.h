/*
 * MyTimer.h - Simple non-blocking timer library based on millis()
 * Created by willygroup, 2013
 * Refactored 2026
 */

#ifndef MYTIMER_H
#define MYTIMER_H

#include <Arduino.h>

/**
 * @brief Supported time units for timer duration.
 */
enum class TimeUnit : uint8_t
{
    MSECS,
    SECS
};

// Legacy aliases kept for backward compatibility
constexpr TimeUnit MSECS = TimeUnit::MSECS;
constexpr TimeUnit SECS = TimeUnit::SECS;

/**
 * @brief Non-blocking timer class based on millis().
 *
 * Handles 32-bit unsigned integer rollover safely and prevents
 * cumulative drift when used in periodic (auto-restart) mode.
 */
class MyTimer
{
public:
    /**
     * @brief Construct a new MyTimer object.
     * @param duration Timer duration in the specified time unit (default: 0).
     * @param unit Time unit for the duration (default: TimeUnit::MSECS).
     */
    MyTimer(uint32_t duration = 0, TimeUnit unit = TimeUnit::MSECS);

    /**
     * @brief Start or restart the timer using the configured duration.
     */
    void start();

    /**
     * @brief Set a new duration and immediately start the timer.
     * @param duration New timer duration in the configured time unit.
     */
    void start(uint32_t duration);

    /**
     * @brief Stop and reset the timer.
     */
    void stop();

    /**
     * @brief Set the timer duration without starting it.
     * @param duration Timer duration in the configured time unit.
     */
    void setDuration(uint32_t duration);

    /**
     * @brief Set the time unit used for subsequent duration settings.
     * @param unit TimeUnit::MSECS or TimeUnit::SECS.
     */
    void setTimeUnit(TimeUnit unit);

    /**
     * @brief Check if the timer has expired.
     * @param autoRestart If true, automatically restarts the timer without drift.
     * @return true if the timer expired during this check, false otherwise.
     */
    bool isExpired(bool autoRestart = false);

    /**
     * @brief Check whether the timer is currently running.
     * @return true if running, false if stopped or expired.
     */
    bool isRunning() const;

    /**
     * @brief Get the elapsed time in milliseconds since the timer started.
     * @return Elapsed time in milliseconds (0 if not running).
     */
    uint32_t elapsed() const;

    /**
     * @brief Get the remaining time in milliseconds before expiration.
     * @return Remaining time in milliseconds (0 if expired or not running).
     */
    uint32_t remaining() const;

    // --- Deprecated methods for backward compatibility ---

    [[deprecated("Use start() instead")]]
    void begin() { stop(); }

    [[deprecated("Use start() instead")]]
    void setAlarm() { start(); }

    [[deprecated("Use start(duration) instead")]]
    void setAlarm(uint32_t time) { start(time); }

    [[deprecated("Use setDuration(duration) instead")]]
    void setAlarmTime(uint32_t time) { setDuration(time); }

    [[deprecated("Use isExpired(autoRestart) instead")]]
    bool checkAlarm(bool setAgain = false) { return isExpired(setAgain); }

    [[deprecated("Use stop() instead")]]
    void cancel() { stop(); }

    [[deprecated("Use isRunning() instead")]]
    bool isSetted() const { return isRunning(); }

    [[deprecated("Use setTimeUnit(unit) instead")]]
    void setMeasureUnit(TimeUnit unit) { setTimeUnit(unit); }

private:
    uint32_t _durationMs = 0;
    uint32_t _startTime = 0;
    TimeUnit _unit = TimeUnit::MSECS;
    bool _running = false;

    /**
     * @brief Convert a duration value into milliseconds based on _unit.
     * @param value Duration value in the configured unit.
     * @return Equivalent duration in milliseconds.
     */
    uint32_t toMillis(uint32_t value) const;
};

#endif // MYTIMER_H

