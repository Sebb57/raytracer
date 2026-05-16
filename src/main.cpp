/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** main.cpp
*/

#include "Math.hpp"
#include "RayTracer.hpp"
#include "RayTracer/Color.hpp"
#include <chrono>
#include <cmath>
#include <iostream>
#include <algorithm>
#include <limits>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <memory>
#include "constants.hpp"
#include "RayTracer/Engine.hpp"
#include <exception>
#include <iostream>
#include <fstream>
#include <string>

static void print_help(const char *program_name)
{
    std::cout << "USAGE: " << program_name << " <config_file>" << std::endl;
    std::cout << "       " << program_name << " -h | --help" << std::endl;
    std::cout << std::endl;
    std::cout << "DESCRIPTION:" << std::endl;
    std::cout << "  Renders a 3D scene using raytracing" << std::endl;
    std::cout << std::endl;
    std::cout << "ARGUMENTS:" << std::endl;
    std::cout << "  config_file    Path to the configuration file" << std::endl;
    std::cout << std::endl;
    std::cout << "OPTIONS:" << std::endl;
    std::cout << "  -h, --help     Display this help message and exit" << std::endl;
}

static bool is_file_readable(const std::string& filepath)
{
    std::ifstream file(filepath);
    return file.good();
}

int main(const int ac, const char *av[])
{
    if (ac == 2 && (std::string(av[1]) == "-h" || std::string(av[1]) == "--help")) {
        print_help(av[0]);
        return SUCCESS;
    }

    if (ac != 2) {
        std::cerr << "Error: Invalid number of arguments\n" << std::endl;
        print_help(av[0]);
        return FAILURE;
    }

    std::string config_file = av[1];
    if (!is_file_readable(config_file)) {
        std::cerr << "Error: Cannot open config file '" << config_file << "'" << std::endl;
        return FAILURE;
    }

    try {
        RayTracer::Engine engine(config_file);
        auto start = std::chrono::high_resolution_clock::now();
        engine.start();
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "time to render: " << duration.count() << std::endl;
        engine.display();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return FAILURE;
    }

    return SUCCESS;
}
