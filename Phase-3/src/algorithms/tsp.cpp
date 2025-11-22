#include "tsp.hpp"
#include <algorithm>
#include <cmath>

double TSPSolver::get_distance(const std::string &from, const std::string &to)
{
    if (distance_cache[from].count(to) > 0) {
        return distance_cache[from][to];
    }

    double dist = graph.get_shortest_path_distance(from, to);
    distance_cache[from][to] = dist;
    return dist;
}

std::vector<std::string> TSPSolver::get_path_nodes(const std::string &from, const std::string &to)
{
    return graph.get_shortest_path_nodes(from, to);
}

std::vector<std::string> TSPSolver::nearest_neighbor_tsp(
    const std::string &depot_node,
    const std::vector<std::string> &locations)
{
    if (locations.empty()) {
        return {depot_node};
    }

    std::vector<std::string> tour;
    std::vector<bool> visited(locations.size(), false);

    tour.push_back(depot_node);
    std::string current = depot_node;

    // Visit all locations using nearest neighbor heuristic
    for (size_t i = 0; i < locations.size(); ++i) {
        int nearest_idx = -1;
        double min_dist = std::numeric_limits<double>::infinity();

        for (size_t j = 0; j < locations.size(); ++j) {
            if (!visited[j]) {
                double dist = get_distance(current, locations[j]);
                if (dist < min_dist) {
                    min_dist = dist;
                    nearest_idx = j;
                }
            }
        }

        if (nearest_idx == -1) break;

        visited[nearest_idx] = true;
        current = locations[nearest_idx];
        tour.push_back(current);
    }

    // Return to depot
    tour.push_back(depot_node);

    return tour;
}

std::vector<std::string> TSPSolver::two_opt_improvement(
    const std::string &depot_node,
    std::vector<std::string> tour,
    int max_iterations)
{
    if (tour.size() <= 3) return tour;

    bool improved = true;
    int iterations = 0;

    while (improved && iterations < max_iterations) {
        improved = false;
        iterations++;

        for (size_t i = 1; i < tour.size() - 2; ++i) {
            for (size_t j = i + 1; j < tour.size() - 1; ++j) {
                // Calculate current distances
                double d1 = get_distance(tour[i - 1], tour[i]);
                double d2 = get_distance(tour[j], tour[j + 1]);
                double current_cost = d1 + d2;

                // Calculate swapped distances
                double d3 = get_distance(tour[i - 1], tour[j]);
                double d4 = get_distance(tour[i], tour[j + 1]);
                double new_cost = d3 + d4;

                // If improvement found, reverse the segment
                if (new_cost < current_cost - 1e-6) {
                    std::reverse(tour.begin() + i, tour.begin() + j + 1);
                    improved = true;
                }
            }
        }
    }

    return tour;
}

double TSPSolver::calculate_route_time(const std::vector<std::string> &route)
{
    double total_time = 0.0;
    for (size_t i = 0; i < route.size() - 1; ++i) {
        std::vector<std::string> path = get_path_nodes(route[i], route[i + 1]);
        for (size_t j = 0; j < path.size() - 1; ++j) {
            double edge_dist = graph.get_shortest_path_distance(path[j], path[j + 1]);
            if (graph.get_adj_list().count(path[j])) {
                for (const auto &edge : graph.get_adj_list().at(path[j])) {
                    if (edge.to_node_id == path[j + 1]) {
                        total_time += edge.average_time_sec;
                        break;
                    }
                }
            }
        }
    }
    return total_time;
}

double TSPSolver::calculate_route_distance(const std::vector<std::string> &route)
{
    double total_distance = 0.0;
    for (size_t i = 0; i < route.size() - 1; ++i) {
        total_distance += get_distance(route[i], route[i + 1]);
    }
    return total_distance;
}
