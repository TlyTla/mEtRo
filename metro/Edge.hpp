#pragma once

#include <iostream>
#include <string>

struct Edge {
    int to_station;
    int time;
    std::string line_name; // Название линии для информации
};