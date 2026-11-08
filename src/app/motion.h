#pragma once
#include "Pose.h"

constexpr Pose NEUTRAL = {0.0f, 0.0f, 0.175f, 0.0f, 0.0f, 0.0f};

// void App::allDOF(){
//     float z_neutral = 0.175f;  // m
//     float delta_pos = 0.045f;  // m
//     // float delta_ang = 0.25f;   // rad
//     float delta_ang = 0.15f;   // rad
//     Pose neutral = {0.0f, 0.0f, z_neutral, 0.0f, 0.0f, 0.0f};
//
//     _platform.setPose(neutral, 400);
// 
//     _platform.setPose({0.0f, 0.0f, 0.162f, 0.0f, 0.0f, 0.0f}, 400);
//     _platform.setPose({0.0f, 0.0f, 0.190f, 0.0f, 0.0f, 0.0f}, 400);
//     _platform.setPose(neutral, 400);
// 
//     _platform.setPose({ delta_pos, 0.0f, z_neutral, 0.0f, 0.0f, 0.0f}, 400);
//     _platform.setPose({-delta_pos, 0.0f, z_neutral, 0.0f, 0.0f, 0.0f}, 400);
//     _platform.setPose(neutral, 400);
//
//     _platform.setPose({0.0f,  delta_pos, z_neutral, 0.0f, 0.0f, 0.0f}, 400);
//     _platform.setPose({0.0f, -delta_pos, z_neutral, 0.0f, 0.0f, 0.0f}, 400);
//     _platform.setPose(neutral, 400);
//
//
//     _platform.setPose({0.0f, 0.0f, z_neutral,  delta_ang, 0.0f, 0.0f}, 400);
//     _platform.setPose({0.0f, 0.0f, z_neutral, -delta_ang, 0.0f, 0.0f}, 400);
//     _platform.setPose(neutral, 400);
//
//     _platform.setPose({0.0f, 0.0f, z_neutral, 0.0f,  delta_ang, 0.0f}, 400);
//     _platform.setPose({0.0f, 0.0f, z_neutral, 0.0f, -delta_ang, 0.0f}, 400);
//     _platform.setPose(neutral, 400);
//
//     _platform.setPose({0.0f, 0.0f, z_neutral, 0.0f, 0.0f,  1.5f*delta_ang}, 400);
//     _platform.setPose({0.0f, 0.0f, z_neutral, 0.0f, 0.0f, -1.5f*delta_ang}, 400);
//     _platform.setPose(neutral, 400);
// }
//
// void App::flatPrecession(uint32_t durationMs){
// 
//     float amplitude = 0.04f; // m
//     float frequency = 0.75f; // Hz
//     float f_update = 50; // Hz
//
//     Pose pose;
//     pose.x = amplitude;
//     pose.y = 0.0f;
//     pose.z = 0.175f;
//     pose.roll = 0.0f;
//     pose.pitch = 0.0f;
//     pose.yaw = 0.0f;
//     _platform.setPose(pose, 1000);
//
//     uint32_t t_start = millis();
//     uint32_t t_last = 0;
//     while (millis() - t_start < durationMs){
//         if(millis() - t_last > 1000/f_update){
//             float t = (millis() - t_start)/1000.0f;
//             pose.x = amplitude * cosf(2.0f*M_PI*frequency*t);
//             pose.y = amplitude * sinf(2.0f*M_PI*frequency*t);
//             _platform.setPoseImmediate(pose);
//             t_last = millis();
//         }
//     }
// }
//
// void App::angledPrecession(uint32_t durationMs){
//
//     float amplitude_pos = 0.03f; // m
//     float amplitude_ang = 0.20f; // rad
//     float frequency = 0.25f; // Hz
//     float f_update = 75; // Hz
//
//     Pose pose;
//     pose.x = amplitude_pos;
//     pose.y = 0.0f;
//     pose.z = 0.175f;
//     pose.roll = 0.0f;
//     pose.pitch = -amplitude_ang;
//     pose.yaw = 0.0f;
//     _platform.setPose(pose, 1000);
//
//     uint32_t t_start = millis();
//     uint32_t t_last = 0;
//     while (millis() - t_start < durationMs){
//         if(millis() - t_last > 1000/f_update){
//             float t = (millis() - t_start)/1000.0f;
//             pose.x = amplitude_pos * cosf(2.0f*M_PI*frequency*t);
//             pose.y = amplitude_pos * sinf(2.0f*M_PI*frequency*t);
//             pose.roll = amplitude_ang * sinf(2.0f*M_PI*frequency*t);
//             pose.pitch = -amplitude_ang * cosf(2.0f*M_PI*frequency*t);
//             _platform.setPoseImmediate(pose);
//             t_last = millis();
//         }
//     }
// }