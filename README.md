# MyTimer

A lightweight, rollover-safe, non-blocking timer library for Arduino based on `millis()`.

## Features

- **Non-blocking:** Replaces `delay()` so your `loop()` stays responsive.
- **Rollover-safe:** Safely handles the 32-bit `millis()` overflow (~49.7 days).
- **Drift-free periodic mode:** `isExpired(true)` advances the internal timestamp by the exact interval rather than `millis()`, avoiding cumulative timing drift.
- **Flexible time units:** Supports both milliseconds (`TimeUnit::MSECS`) and seconds (`TimeUnit::SECS`).
- **Progress inspection:** Query `elapsed()`, `remaining()`, and `isRunning()` at any time.

## Installation

### Arduino IDE
1. Download this repository as a `.zip` file.
2. Open the Arduino IDE and go to **Sketch > Include Library > Add .ZIP Library...**
3. Select the downloaded `.zip` file.

### PlatformIO
Add the repository URL to `lib_deps` in your `platformio.ini`:
```ini
lib_deps =
    https://github.com/willygroup/arduino_lib-MyTimer.git
```

## Quick Start

```cpp
#include <MyTimer.h>

MyTimer timer(1000); // 1000 ms

void setup() {
    Serial.begin(9600);
    timer.start();
}

void loop() {
    if (timer.isExpired(true)) { // true = auto-restart
        Serial.println("1 second elapsed!");
    }
}
```

## API Reference

| Method | Description |
| :--- | :--- |
| `MyTimer(duration = 0, unit = TimeUnit::MSECS)` | Constructor. Optionally sets initial duration and time unit. |
| `void start()` | Starts or restarts the timer using the configured duration. |
| `void start(uint32_t duration)` | Updates the duration and immediately starts the timer. |
| `void stop()` | Stops the timer. |
| `void setDuration(uint32_t duration)` | Sets the duration without starting the timer. |
| `void setTimeUnit(TimeUnit unit)` | Sets the unit (`TimeUnit::MSECS` or `TimeUnit::SECS`). |
| `bool isExpired(bool autoRestart = false)` | Returns `true` when the duration has elapsed. If `autoRestart` is `true`, restarts without drift. |
| `bool isRunning() const` | Returns `true` if the timer is currently active. |
| `uint32_t elapsed() const` | Returns elapsed milliseconds since `start()`. |
| `uint32_t remaining() const` | Returns remaining milliseconds until expiration. |

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
