#pragma once
#include <string>
#include <vector>

enum class Color {Red,Orange,Yellow,Green,Blue,Pink,White,Black,Gray};

struct Route{
    int a,b;
    int length;
    Color color;
};

struct Map{
    std::vector<std::string> cities;
    std::vector<Route> routes;
    std::vector<std::vector<int>> adj;
    int cityId(const std::string& name);
    void addRoute(const std::string& a, const std::string& b, int length, Color color);
    void loadRoutes(const std::string& path);
};

Color parseColor(const std::string& name);