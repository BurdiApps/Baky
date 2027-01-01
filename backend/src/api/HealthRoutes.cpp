#include "api/HealthRoutes.hpp"

// add our health endpoint to the application
void registerHealthRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/api/v1/health")
    ([]() {
        crow::json::wvalue response;

        response["message"] = "BakyAPI is running";
        response["status"] = "ok";

        return response;
    });
}