#pragma once

#include "Edge.hpp"
#include <iostream>
#include <string>
#include <vector>

struct Station {
    int id;
    std::string name;
    std::string line;
    std::vector<Edge> neighbors;
};
