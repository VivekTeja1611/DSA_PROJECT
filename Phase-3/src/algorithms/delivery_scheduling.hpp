#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include "../Graph.hpp"
#include "tsp.hpp"

/**
 * Delivery Scheduling Algorithm for Phase 3
 *
 * Problem: Given n delivery boys at a depot and m orders (each with pickup and dropoff),
 * minimize total delivery time (sum of individual completion times).
 *
 * Objective 1: Minimize total delivery time (sum of all completion times)
 * Objective 2: Minimize maximum delivery time (makespan)
 */

struct SchedulingResult
{
    std::vector<DeliveryRoute> assignments;
    double total_delivery_time = 0.0;  // Sum of all delivery completion times
    double max_delivery_time = 0.0;    // Maximum completion time among all drivers
    double total_distance = 0.0;       // Total distance traveled
};

class DeliveryScheduler
{
private:
    Graph &graph;
    TSPSolver tsp_solver;
    int num_drivers;
    std::string depot_node;
    std::vector<Order> orders;

public:
    DeliveryScheduler(Graph &g, int num_drivers, const std::string &depot)
        : graph(g), tsp_solver(g), num_drivers(num_drivers), depot_node(depot) {}

    // Main scheduling algorithm using greedy assignment + TSP optimization
    SchedulingResult schedule_deliveries(const std::vector<Order> &orders_list);

private:
    // Greedy assignment: assign orders to drivers to balance load
    std::vector<std::vector<int>> greedy_order_assignment(const std::vector<Order> &orders);

    // Given assigned orders, optimize the route for each driver
    DeliveryRoute optimize_driver_route(
        const std::string &depot,
        const std::vector<int> &assigned_orders);

    // Calculate completion time for a specific route
    double calculate_completion_time(const std::vector<std::string> &route);

    // Check if order constraints are satisfied (pickup before dropoff)
    bool is_valid_route(const std::vector<std::string> &route, const std::vector<int> &order_ids);

    // Calculate time from depot to first location and between locations
    double calculate_path_time(const std::vector<std::string> &path);
};
