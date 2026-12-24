#include <iostream>
#include "map.h"

int main() {
    Map map;
    map.loadRoutes("data/routes.csv");
    std::cout << map.cities.size() << " cities, " << map.routes.size() << " routes\n";
    for (int city = 0; city < (int)map.cities.size(); city++) {
        std::cout << map.cities[city] << " (" << map.adj[city].size() << " routes)\n";
        for (int id : map.adj[city]) {
            const Route& r = map.routes[id];
            int other = (r.a == city) ? r.b : r.a;
            std::cout << "  " << map.cities[other] << ", length " << r.length << "\n";
        }
    }
}