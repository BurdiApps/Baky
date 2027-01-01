#include <catch2/catch_test_macros.hpp>

#include "crow.h"
#include "api/HealthRoutes.hpp"

// create an application with our health endpoint
crow::SimpleApp createTestApp()
{
    crow::SimpleApp app;

    registerHealthRoutes(app);

    return app;
}

// test that our health endpoint returns HTTP 200
TEST_CASE("Health endpoint returns HTTP 200", "[health]")
{
    auto app = createTestApp();

    crow::request req;
    crow::response res;

    req.url = "/api/v1/health";
    req.method = crow::HTTPMethod::GET;

    app.validate();
    app.handle_full(req, res);

    REQUIRE(res.code == 200);
}

// test that our health endpoint returns the correct JSON
TEST_CASE("Health endpoint returns expected JSON", "[health]")
{
    auto app = createTestApp();

    crow::request req;
    crow::response res;

    req.url = "/api/v1/health";
    req.method = crow::HTTPMethod::GET;

    app.validate();
    app.handle_full(req, res);

    auto json = crow::json::load(res.body);

    REQUIRE(json);
    REQUIRE(json["status"].s() == "ok");
    REQUIRE(json["message"].s() == "BakyAPI is running");
}

// test that an unknown endpoint returns HTTP 404
TEST_CASE("Unknown endpoint returns HTTP 404", "[health]")
{
    auto app = createTestApp();

    crow::request req;
    crow::response res;

    req.url = "/api/v1/does-not-exist";
    req.method = crow::HTTPMethod::GET;

    app.validate();
    app.handle_full(req, res);

    REQUIRE(res.code == 404);
}