#include "logger.h"
#include "App.h"

App app;

void setup() {
    logger::init();
    logger::info("Boot");
    
    if (app.init()){

        // app.allDOF();
        // app.flatPrecession(15000);
        // app.angledPrecession(10000);

        app.sleep();
    }

    logger::info("Done");
}

void loop() {

}