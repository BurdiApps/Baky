// testing api and build which did work
// #include <iostream>

// int main() {
//     std::cout << "BakyAPI starting..." << std::endl;
//     return 0;
// }

// ======================================================

#include "crow.h"

int main()
{
    crow::SimpleApp app;

    CROW_ROUTE(app, "/api/v1/health")
    ([](){
        crow::json::wvalue response;

        response["status"] = "ok";
        response["message"] = "BakyAPI is running";

        return response;
    });

    // Run the server on localhost:8420
    app.bindaddr("127.0.0.1")
    .port(8420)
    .run();
}