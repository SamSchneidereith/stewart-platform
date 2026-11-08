#pragma once
#include <stdint.h>

const uint32_t PERIOD = 20;
const uint8_t  PRIORITY_CONTROL_TASK    = 5;
const uint8_t  PRIORITY_SEQUENCER_TASK  = 3;
const uint8_t  PRIORITY_REPORTER_TASK   = 1;
const uint32_t STACK_SIZE = 4096;
const uint8_t  CORE = 1;

extern volatile uint32_t maxExecUs;