#pragma once

#include "crow.h"

// register our health endpoint with Crow
void registerHealthRoutes(crow::SimpleApp& app);