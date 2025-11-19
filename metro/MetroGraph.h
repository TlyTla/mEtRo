#ifndef METRO_GRAPH_H
#define METRO_GRAPH_H



#include "Station.hpp"
#include "Edge.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <limits>
#include <fstream>
#include <sstream>
#include <algorithm>



class MetroGraph {
private:
    std::unordered_map<int, Station> stations;
    std::unordered_map<std::string, std::string> line_names;

    void initializeLineNames();

public:
    MetroGraph();
    bool loadFromFile(const std::string& filename);
    void addStation(int id, const std::string& line);
    void addConnection(int from, int to, int time, bool is_transfer = false);
    std::vector<int> findShortestPath(int start, int end);
    std::vector<int> findShortestPathWithTransfers(int start, int end);
    void printPath(const std::vector<int>& path);
    std::string getStationInfo(int station_id);
    std::string getLineName(const std::string& line_code);
    void printAllStations();
};

#endif