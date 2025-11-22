#include "delivery_scheduling.hpp"
#include <algorithm>
#include <numeric>
#include <cmath>

SchedulingResult DeliveryScheduler::schedule_deliveries(const std::vector<Order> &orders_list)
{
    orders = orders_list;
    SchedulingResult result;

    if (orders.empty()) {
        result.total_delivery_time = 0.0;
        result.max_delivery_time = 0.0;
        result.total_distance = 0.0;
        return result;
    }

    // Step 1: Greedy assignment of orders to drivers
    std::vector<std::vector<int>> assignments = greedy_order_assignment(orders);

    // Step 2: Optimize each driver's route
    double total_time = 0.0;
    double max_time = 0.0;
    double total_distance = 0.0;

    for (int driver_id = 0; driver_id < num_drivers && driver_id < (int)assignments.size(); ++driver_id) {
        if (assignments[driver_id].empty()) {
            continue;
        }

        DeliveryRoute route = optimize_driver_route(depot_node, assignments[driver_id]);
        route.total_distance = tsp_solver.calculate_route_distance(route.route);

        // Calculate completion time for this driver
        double completion_time = calculate_completion_time(route.route);
        route.total_time = completion_time;

        total_time += completion_time;
        max_time = std::max(max_time, completion_time);
        total_distance += route.total_distance;

        result.assignments.push_back(route);
    }

    result.total_delivery_time = total_time;
    result.max_delivery_time = max_time;
    result.total_distance = total_distance;

    return result;
}

std::vector<std::vector<int>> DeliveryScheduler::greedy_order_assignment(const std::vector<Order> &orders)
{
    std::vector<std::vector<int>> assignments(num_drivers);

    // Simple greedy: assign orders in round-robin or by load balancing
    // For now, use round-robin to distribute orders
    for (size_t i = 0; i < orders.size(); ++i) {
        int driver_idx = i % num_drivers;
        assignments[driver_idx].push_back(i);
    }

    return assignments;
}

DeliveryRoute DeliveryScheduler::optimize_driver_route(
    const std::string &depot,
    const std::vector<int> &assigned_orders)
{
    DeliveryRoute result;
    result.order_ids = assigned_orders;

    // Collect all locations needed (pickup and dropoff for each order)
    std::vector<std::string> locations;
    for (int order_idx : assigned_orders) {
        locations.push_back(orders[order_idx].pickup_node);
        locations.push_back(orders[order_idx].dropoff_node);
    }

    // Remove duplicates
    std::sort(locations.begin(), locations.end());
    locations.erase(std::unique(locations.begin(), locations.end()), locations.end());

    // Use nearest neighbor heuristic
    std::vector<std::string> tour = tsp_solver.nearest_neighbor_tsp(depot, locations);

    // Apply 2-opt improvement
    tour = tsp_solver.two_opt_improvement(depot, tour, 50);

    // Verify that pickup comes before dropoff for each order
    while (!is_valid_route(tour, assigned_orders)) {
        // Try to fix the route by reordering
        bool found_fix = false;
        for (size_t i = 0; i < tour.size() && !found_fix; ++i) {
            for (size_t j = i + 1; j < tour.size() && !found_fix; ++j) {
                std::swap(tour[i], tour[j]);
                if (is_valid_route(tour, assigned_orders)) {
                    found_fix = true;
                    break;
                }
                std::swap(tour[i], tour[j]); // swap back if not valid
            }
        }
        if (!found_fix) break;
    }

    result.route = tour;
    return result;
}

bool DeliveryScheduler::is_valid_route(const std::vector<std::string> &route, const std::vector<int> &order_ids)
{
    // For each order, pickup node must come before dropoff node in the route
    for (int order_idx : order_ids) {
        const Order &order = orders[order_idx];

        int pickup_pos = -1, dropoff_pos = -1;
        for (size_t i = 0; i < route.size(); ++i) {
            if (route[i] == order.pickup_node) pickup_pos = i;
            if (route[i] == order.dropoff_node) dropoff_pos = i;
        }

        // Both must exist and pickup must come before dropoff
        if (pickup_pos == -1 || dropoff_pos == -1 || pickup_pos >= dropoff_pos) {
            return false;
        }
    }
    return true;
}

double DeliveryScheduler::calculate_completion_time(const std::vector<std::string> &route)
{
    double total_time = 0.0;

    // Traverse the route and sum up edge times
    for (size_t i = 0; i < route.size() - 1; ++i) {
        std::vector<std::string> path = tsp_solver.get_path_nodes(route[i], route[i + 1]);

        for (size_t j = 0; j < path.size() - 1; ++j) {
            // Find the edge from path[j] to path[j+1]
            const auto &adj = graph.get_adj_list();
            if (adj.count(path[j])) {
                for (const auto &edge : adj.at(path[j])) {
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

double DeliveryScheduler::calculate_path_time(const std::vector<std::string> &path)
{
    double total_time = 0.0;
    const auto &adj = graph.get_adj_list();

    for (size_t i = 0; i < path.size() - 1; ++i) {
        if (adj.count(path[i])) {
            for (const auto &edge : adj.at(path[i])) {
                if (edge.to_node_id == path[i + 1]) {
                    total_time += edge.average_time_sec;
                    break;
                }
            }
        }
    }
    return total_time;
}
