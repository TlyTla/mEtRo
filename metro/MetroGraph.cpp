#include "MetroGraph.h"

MetroGraph::MetroGraph() {
    initializeLineNames();
}

void MetroGraph::initializeLineNames() {
    line_names = {
        {"1", "Сокольническая"},
        {"2", "Замоскворецкая"},
        {"3", "Арбатско-Покровская"},
        {"4", "Филёвская"},
        {"5", "Кольцевая"}
    };
}

bool MetroGraph::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return false;
    }

    std::string line;
    bool reading_transfers = false;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            if (line.find("ПЕРЕСАДКИ") != std::string::npos) {
                reading_transfers = true;
            }
            continue;
        }

        std::istringstream iss(line);
        std::string from_str, to_str, time_str;

        if (std::getline(iss, from_str, ';') &&
            std::getline(iss, to_str, ';') &&
            std::getline(iss, time_str, ';')) {

            int from_id = std::stoi(from_str);
            int to_id = std::stoi(to_str);
            int time = std::stoi(time_str);

            std::string from_line = std::to_string((from_id - 1) / 50 + 1);
            std::string to_line = std::to_string((to_id - 1) / 50 + 1);

            if (stations.find(from_id) == stations.end()) {
                addStation(from_id, from_line);
            }
            if (stations.find(to_id) == stations.end()) {
                addStation(to_id, to_line);
            }

            addConnection(from_id, to_id, time, reading_transfers);
        }
    }

    file.close();
    std::cout << "Граф метро успешно загружен. Станций: " << stations.size() << std::endl;
    return true;
}

void MetroGraph::addStation(int id, const std::string& line) {
    std::string line_name = getLineName(line);
    std::string station_name = "Станция " + std::to_string(id) + " (" + line_name + ")";

    stations[id] = { id, station_name, line_name, {} };
}

void MetroGraph::addConnection(int from, int to, int time, bool is_transfer) {
    std::string line_name = is_transfer ? "Пересадка" : getLineName(stations[from].line);

    stations[from].neighbors.push_back({ to, time, line_name });
    stations[to].neighbors.push_back({ from, time, line_name }); 
}

std::vector<int> MetroGraph::findShortestPath(int start, int end) {
    if (stations.find(start) == stations.end() || stations.find(end) == stations.end()) {
        std::cerr << "Станции не найдены!" << std::endl;
        return {};
    }

    std::unordered_map<int, int> dist;
    std::unordered_map<int, int> prev;
    std::priority_queue<std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>>> pq;

    for (const auto& station : stations) {
        dist[station.first] = std::numeric_limits<int>::max();
    }
    dist[start] = 0;
    pq.push({ 0, start });

    while (!pq.empty()) {
        int current_dist = pq.top().first;
        int current_station = pq.top().second;
        pq.pop();

        if (current_dist > dist[current_station]) {
            continue;
        }

        for (const Edge& edge : stations[current_station].neighbors) {
            int new_dist = current_dist + edge.time;
            if (new_dist < dist[edge.to_station]) {
                dist[edge.to_station] = new_dist;
                prev[edge.to_station] = current_station;
                pq.push({ new_dist, edge.to_station });
            }
        }
    }

    std::vector<int> path;
    if (dist[end] == std::numeric_limits<int>::max()) {
        std::cout << "Путь не найден!" << std::endl;
        return path;
    }

    for (int at = end; at != start; at = prev[at]) {
        path.push_back(at);
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());

    std::cout << "Общее время в пути: " << dist[end] << " минут" << std::endl;
    return path;
}

std::vector<int> MetroGraph::findShortestPathWithTransfers(int start, int end) {
    return findShortestPath(start, end);
}

void MetroGraph::printPath(const std::vector<int>& path) {
    if (path.empty()) {
        std::cout << "Путь не найден!" << std::endl;
        return;
    }

    std::cout << "\n    ОПТИМАЛЬНЫЙ МАРШРУТ    " << std::endl;

    std::string current_line = stations[path[0]].line;
    std::cout << "Начало: " << stations[path[0]].name << std::endl;

    int total_time = 0;
    int segment_time = 0;

    for (size_t i = 1; i < path.size(); ++i) {
        int from = path[i - 1];
        int to = path[i];

        int segment_time = 0;
        std::string connection_type = "Линия";

        for (const Edge& edge : stations[from].neighbors) {
            if (edge.to_station == to) {
                segment_time = edge.time;
                connection_type = edge.line_name;
                break;
            }
        }

        std::string new_line = stations[to].line;

        if (new_line != current_line) {
            std::cout << "├── Пересадка на " << new_line << " линию ("
                << segment_time << " мин)" << std::endl;
            current_line = new_line;
        }
        else {
            std::cout << "├── " << stations[to].name << " ("
                << segment_time << " мин)" << std::endl;
        }

        total_time += segment_time;
    }

    std::cout << "Конец: " << stations[path.back()].name << std::endl;
    std::cout << "Общее время: " << total_time << " минут" << std::endl;
}

std::string MetroGraph::getStationInfo(int station_id) {
    if (stations.find(station_id) != stations.end()) {
        return stations[station_id].name;
    }
    return "Станция не найдена";
}

std::string MetroGraph::getLineName(const std::string& line_code) {
    if (line_names.find(line_code) != line_names.end()) {
        return line_names[line_code];
    }
    return "Линия " + line_code;
}

void MetroGraph::printAllStations() {
    std::cout << "\n        СТАНЦИИ МЕТРО    " << std::endl;

    std::unordered_map<std::string, std::vector<int>> lines;
    for (const auto& station : stations) {
        lines[station.second.line].push_back(station.first);
    }

    for (const auto& line : lines) {
        std::cout << "\n" << line.first << " линия:" << std::endl;
        for (int station_id : line.second) {
            std::cout << "  " << station_id << " - "
                << stations[station_id].name << std::endl;
        }
    }
}