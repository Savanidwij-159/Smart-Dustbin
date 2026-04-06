/*
 * Project: Smart Dustbin
 * Board: Arduino Nano
 * Author: Dwij Savani
 * Description:
 * Automatic dustbin lid opens using ultrasonic sensor and servo motor.
 */

#include <Servo.h>

/* Pin Definitions */
#define TRIG_PIN 9
#define ECHO_PIN 10
#define SERVO_PIN 6

/* Global Variables */
Servo dustbinServo;
long duration;
int distance;

/* Function to measure distance */
int getDistance()
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    duration = pulseIn(ECHO_PIN, HIGH);
    distance = duration * 0.034 / 2;

    return distance;
}

/* Setup Function */
void setup()
{
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    dustbinServo.attach(SERVO_PIN);
    dustbinServo.write(0);   // Lid closed

    Serial.begin(9600);
}

/* Main Loop */
void loop()
{
    int dist = getDistance();
    Serial.print("Distance: ");
    Serial.println(dist);

    /* Check if object is near */
    if (dist > 0 && dist < 20)
    {
        dustbinServo.write(90);   // Open lid
        delay(3000);              // Keep open for 3 sec
    }
    else
    {
        dustbinServo.write(0);    // Close lid
    }

    delay(200);
}
