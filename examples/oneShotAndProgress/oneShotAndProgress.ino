/*
 * One-Shot Timer & Progress Inspection
 *
 * Demonstrates how to use MyTimer in one-shot mode (without auto-restart)
 * and how to query elapsed() and remaining() time while the timer is running.
 *
 * Created 2026 by willygroup
 */

#include <MyTimer.h>

// Create a 5-second one-shot timer
MyTimer countdownTimer(5, TimeUnit::SECS);

// Periodic helper timer to print progress every 500 ms
MyTimer printTimer(500);

void setup()
{
    Serial.begin(9600);

    Serial.println("Starting 5-second one-shot countdown...");
    countdownTimer.start();
    printTimer.start();
}

void loop()
{
    // Print progress every 500 ms while the countdown is active
    if (countdownTimer.isRunning() && printTimer.isExpired(true))
    {
        Serial.print("Elapsed: ");
        Serial.print(countdownTimer.elapsed());
        Serial.print(" ms | Remaining: ");
        Serial.print(countdownTimer.remaining());
        Serial.println(" ms");
    }

    // Check expiration in one-shot mode (autoRestart defaults to false)
    if (countdownTimer.isExpired())
    {
        Serial.println("Countdown finished! Timer is now stopped.");
        printTimer.stop();
    }
}


