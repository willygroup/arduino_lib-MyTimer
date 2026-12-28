/*
 * MyTimer Test
 *
 * Simple example showing a periodic non-blocking timer in action.
 *
 * Created 2013-10-12 by willygroup
 * Updated 2026
 */

#include <MyTimer.h>

// Create a 1000 ms (1 second) timer
MyTimer t1(1000);

void setup()
{
    Serial.begin(9600);
    t1.start();
}

void loop()
{
    // Pass true to automatically restart the timer without drift
    if (t1.isExpired(true))
    {
        Serial.print(millis());
        Serial.println(" ms :: Timer expired");
    }
}

