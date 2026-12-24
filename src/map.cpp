#include "map.h"
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <algorithm>
#include <queue>

int Map::cityId(const std::string& name) {
    for (int i = 0; i < (int)cities.size(); i++) {
        if (cities[i] == name) {
            return i;
        }
    }
    cities.push_back(name);
    adj.push_back({});
    return (int)cities.size() - 1;
}

void Map::addRoute(const std::string& a, const std::string& b, int length, Color color) {
    int idA = cityId(a);
    int idB = cityId(b);
    int routeId = (int)routes.size();
    routes.push_back({idA, idB, length, color});
    adj[idA].push_back(routeId);
    adj[idB].push_back(routeId);
}

Color parseColor(const std::string& name) {
    static const std::unordered_map<std::string, Color> colors = {
        {"Red", Color::Red},       {"Orange", Color::Orange}, {"Yellow", Color::Yellow},
        {"Green", Color::Green},   {"Blue", Color::Blue},     {"Pink", Color::Pink},
        {"White", Color::White},   {"Black", Color::Black},   {"Gray", Color::Gray}
    };
    return colors.at(name);
}

void Map::loadRoutes(const std::string& path) {
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string a, b, length, color;
        std::getline(ss, a, ',');
        std::getline(ss, b, ',');
        std::getline(ss, length, ',');
        std::getline(ss, color);
        addRoute(a, b, std::stoi(length), parseColor(color));
    }
}
std::vector<int> Map::shortestPath(int from, int to, const std::vector<int>& cost) const {
    std::vector<int> dist(cities.size(), BLOCKED);
    std::vector<int> via(cities.size(), -1);   // route used to reach each city
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<>> queue;
    dist[from] = 0;
    queue.push({0, from});

    while (!queue.empty()) {
        auto [d, city] = queue.top();
        queue.pop();
        if (d > dist[city]) {
            continue;
        }
        for (int id : adj[city]) {
            int next = (routes[id].a == city) ? routes[id].b : routes[id].a;
            if (cost[id] != BLOCKED && d + cost[id] < dist[next]) {
                dist[next] = d + cost[id];
                via[next] = id;
                queue.push({dist[next], next});
            }
        }
    }

    std::vector<int> path;
    for (int city = to; via[city] != -1;) {
        const Route& r = routes[via[city]];
        path.push_back(via[city]);
        city = (r.a == city) ? r.b : r.a;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

void Map::loadDestinations(const std::string& path) {
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string a, b, points;
        std::getline(ss, a, ',');
        std::getline(ss, b, ',');
        std::getline(ss, points);
        destinations.push_back({cityId(a), cityId(b), std::stoi(points)});
    }
}