#include <Arduino.h>
#include "logger.h"

void logger::init() {
    Serial.begin(115200);
}

void logger::info(const char* message) {
    Serial.print("[INFO] ");
    Serial.println(message);
}

void logger::info(const char* message, float value) {
    Serial.print("[INFO] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.println(value);
}

void logger::warn(const char* message) {
    Serial.print("[WARNING] ");
    Serial.println(message);
}

void logger::warn(const char* message, float value) {
    Serial.print("[WARNING] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.println(value);
}

void logger::error(const char* message) {
    Serial.print("[ERROR] ");
    Serial.println(message);
}

void logger::error(const char* message, float value) {
    Serial.print("[ERROR] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.println(value);
}

void logger::debug(const char* message) {
    Serial.print("[DEBUG] ");
    Serial.println(message);
}

void logger::debug(const char* message, float value) {
    Serial.print("[DEBUG] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.println(value);
}

void logger::debug(const char* message, Vec3 vec) {
    Serial.print("[DEBUG] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.print("x = ");
    Serial.print(vec.x);
    Serial.print(", y = ");
    Serial.print(vec.y);
    Serial.print(", z = ");
    Serial.println(vec.z);
}