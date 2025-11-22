#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <utility>
#include <limits>
#include "../Graph.hpp"

/**
 * TSP (Travelling Salesman Problem) Heuristics
 * For Phase 3: Delivery Scheduling
 *
 * Implements various algorithms to solve TSP variants:
 * - Nearest Neighbor
 * - 2-opt Local Search
 * - Christofides Approximation (simplified)
 */

struct Order
{
    int order_id;
    std::string pickup_node;
    std::string dropoff_node;
};

struct DeliveryRoute
{
    std::vector<std::string> route;           // Sequence of nodes (including depot)
    std::vector<int> order_ids;                // Orders assigned to this route
    double total_time = 0.0;                   // Total time in seconds
    double total_distance = 0.0;               // Total distance in meters
};

class TSPSolver
{
private:
    Graph &graph;
    // Cache for shortest path distances
    std::unordered_map<std::string, std::unordered_map<std::string, double>> distance_cache;

public:
    TSPSolver(Graph &g) : graph(g) {}

    // Nearest Neighbor heuristic for TSP
    // Returns a tour starting from depot_node visiting all locations
    std::vector<std::string> nearest_neighbor_tsp(
        const std::string &depot_node,
        const std::vector<std::string> &locations);

    // 2-opt local search improvement
    std::vector<std::string> two_opt_improvement(
        const std::string &depot_node,
        std::vector<std::string> tour,
        int max_iterations = 100);

    // Calculate total time for a given route
    double calculate_route_time(const std::vector<std::string> &route);

    // Calculate total distance for a given route
    double calculate_route_distance(const std::vector<std::string> &route);

    // Get shortest path distance between two nodes (with caching)
    double get_distance(const std::string &from, const std::string &to);

    // Get shortest path nodes between two nodes
    std::vector<std::string> get_path_nodes(const std::string &from, const std::string &to);

private:
    // Helper: Calculate distance between two consecutive points in a tour
    void compute_tour_metrics(const std::vector<std::string> &tour, double &total_distance, double &total_time);
};
