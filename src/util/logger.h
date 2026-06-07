#pragma once
#include "linalg.h"

namespace logger 
{
    void init();
    void info(const char* message);
    void info(const char* message, float value);
    void warn(const char* message);
    void warn(const char* message, float value);
    void error(const char* message);
    void error(const char* message, float value);
    void debug(const char* message);
    void debug(const char* message, float value);
    void debug(const char* message, Vec3 vec);
}


