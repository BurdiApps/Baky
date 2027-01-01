// testing api and build which did work
// #include <iostream>

// int main() {
//     std::cout << "BakyAPI starting..." << std::endl;
//     return 0;
// }

// ======================================================

#include "crow.h"
#include "api/HealthRoutes.hpp"

int main()
{
    // create Crow application
    crow::SimpleApp app;

    // register our health endpoint
    registerHealthRoutes(app);

    // run the server on localhost:8420
    app.bindaddr("127.0.0.1")
        .port(8420)
        .run();

    return 0;
}