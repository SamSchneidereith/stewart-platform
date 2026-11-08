#include "App.h"
#include "logger.h"

App app;

void setup() {
    logger::init();
    logger::info("Boot");
    
    if (app.init()){
        app.sleep();
    }

    logger::info("Done");
}

void loop() {

}