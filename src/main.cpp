#include <iostream>
#include "map.h"

int main() {
    Map map;
    map.loadRoutes("data/routes.csv");
    std::vector<int> cost;
    for (const Route& r : map.routes) {
        cost.push_back(r.length);
    }
    map.loadDestinations("data/destinations.csv");
    for (const Destination& d : map.destinations) {
        int trains = 0;
        for (int id : map.shortestPath(d.a, d.b, cost)) {
            trains += cost[id];
        }
        std::cout << map.cities[d.a] << " - " << map.cities[d.b] << ": "
                << d.points << " points, " << trains << " trains\n";
    }
    std::cout << map.destinations.size() << " destinations, " << map.cities.size() << " cities\n";
}