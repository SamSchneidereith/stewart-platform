#include <Arduino.h>
#include "logger.h"

static SemaphoreHandle_t logMutex;

void logger::init() {
    Serial.begin(115200);
    logMutex = xSemaphoreCreateMutex();

}

void logger::info(const char* message) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[INFO] ");
    Serial.println(message);
    xSemaphoreGive(logMutex);
}

void logger::info(const char* message, float value) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[INFO] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.println(value);
    xSemaphoreGive(logMutex);
}

void logger::warn(const char* message) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[WARNING] ");
    Serial.println(message);
    xSemaphoreGive(logMutex);
}

void logger::warn(const char* message, float value) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[WARNING] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.println(value);
    xSemaphoreGive(logMutex);
}

void logger::error(const char* message) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[ERROR] ");
    Serial.println(message);
    xSemaphoreGive(logMutex);
}

void logger::error(const char* message, float value) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[ERROR] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.println(value);
    xSemaphoreGive(logMutex);
}

void logger::debug(const char* message) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[DEBUG] ");
    Serial.println(message);
    xSemaphoreGive(logMutex);
}

void logger::debug(const char* message, float value) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[DEBUG] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.println(value);
    xSemaphoreGive(logMutex);
}

void logger::debug(const char* message, Vec3 vec) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[DEBUG] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.print("x = ");
    Serial.print(vec.x);
    Serial.print(", y = ");
    Serial.print(vec.y);
    Serial.print(", z = ");
    Serial.println(vec.z);
    xSemaphoreGive(logMutex);
}

void logger::debug(const char* message, ServoAngles angles) {
    xSemaphoreTake(logMutex, portMAX_DELAY);
    Serial.print("[DEBUG] ");
    Serial.print(message);
    Serial.print(": ");
    Serial.print("0 = ");
    Serial.print(angles.angles[0]);
    Serial.print(", 1 = ");
    Serial.print(angles.angles[1]);
    Serial.print(", 2 = ");
    Serial.print(angles.angles[2]);
    Serial.print(", 3 = ");
    Serial.print(angles.angles[3]);
    Serial.print(", 4 = ");
    Serial.print(angles.angles[4]);
    Serial.print(", 5 = ");
    Serial.println(angles.angles[5]);
    xSemaphoreGive(logMutex);
}