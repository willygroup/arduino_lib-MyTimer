/*
 * Multiple Timer
 *
 * Shows multiple non-blocking timers running concurrently using
 * both milliseconds and seconds as time units.
 *
 * Created 2013-10-12 by willygroup
 * Updated 2026
 */

#include <MyTimer.h>

MyTimer oneSecond(1000);                        // 1000 ms
MyTimer oneAndHalfSeconds(1500);                // 1500 ms
MyTimer fiveSeconds(5, TimeUnit::SECS);         // 5 seconds

void setup()
{
    Serial.begin(9600);

    oneSecond.start();
    oneAndHalfSeconds.start();
    fiveSeconds.start();
}

void loop()
{
    if (oneSecond.isExpired(true))
    {
        Serial.print(millis());
        Serial.println(" ms :: oneSecond expired");
    }

    if (oneAndHalfSeconds.isExpired(true))
    {
        Serial.print(millis());
        Serial.println(" ms :: oneAndHalfSeconds expired");
    }

    if (fiveSeconds.isExpired(true))
    {
        Serial.print(millis());
        Serial.println(" ms :: fiveSeconds expired");
    }
}

