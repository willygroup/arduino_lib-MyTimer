/*
 * MyTimer.cpp - Simple non-blocking timer library based on millis()
 * Created by willygroup, 2013
 * Refactored 2026
 */

#include "MyTimer.h"

MyTimer::MyTimer(uint32_t duration, TimeUnit unit)
    : _unit(unit)
{
    _durationMs = toMillis(duration);
}

uint32_t MyTimer::toMillis(uint32_t value) const
{
    return (_unit == TimeUnit::SECS) ? (value * 1000UL) : value;
}

void MyTimer::setTimeUnit(TimeUnit unit)
{
    _unit = unit;
}

void MyTimer::setDuration(uint32_t duration)
{
    _durationMs = toMillis(duration);
}

void MyTimer::start()
{
    _startTime = millis();
    _running = true;
}

void MyTimer::start(uint32_t duration)
{
    setDuration(duration);
    start();
}

void MyTimer::stop()
{
    _running = false;
}

bool MyTimer::isExpired(bool autoRestart)
{
    if (!_running)
    {
        return false;
    }

    uint32_t now = millis();
    if ((now - _startTime) >= _durationMs)
    {
        if (autoRestart)
        {
            // Advance _startTime by exact duration to avoid cumulative drift
            _startTime += _durationMs;
        }
        else
        {
            _running = false;
        }
        return true;
    }

    return false;
}

bool MyTimer::isRunning() const
{
    return _running;
}

uint32_t MyTimer::elapsed() const
{
    if (!_running)
    {
        return 0;
    }
    return millis() - _startTime;
}

uint32_t MyTimer::remaining() const
{
    if (!_running)
    {
        return 0;
    }

    uint32_t el = elapsed();
    return (el >= _durationMs) ? 0 : (_durationMs - el);
}

