#include "ReporterTask.h"
#include "rtos_config.h"
#include "logger.h"

void reporterTask(void* arg) {
    for (;;) {
        uint32_t notified = ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(5000));
        logger::info("maxExecUs", maxExecUs);
        if(notified){
            vTaskDelete(nullptr);
        }
    }
}