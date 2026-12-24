#include "map.h"
#include <fstream>
#include <sstream>
#include <unordered_map>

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