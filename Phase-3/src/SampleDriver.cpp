#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <algorithm>
#include "Graph.hpp"
#include "algorithms/delivery_scheduling.hpp"

using json = nlohmann::json;

json read_json_file(const std::string &filepath)
{
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open JSON file: " << filepath << std::endl;
        exit(1);
    }
    json data;
    try {
        file >> data;
    } catch (const json::exception &e) {
        std::cerr << "Error parsing JSON file " << filepath << ": " << e.what() << std::endl;
        exit(1);
    }
    return data;
}

int main(int argc, char *argv[])
{
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <graph.json> <queries.json> <output.json>" << std::endl;
        exit(1);
    }

    std::string graph_file = argv[1];
    std::string queries_file = argv[2];
    std::string output_file = argv[3];

    // Load graph
    Graph graph;
    if (!graph.load_from_json(graph_file)) {
        std::cerr << "Failed to load graph." << std::endl;
        exit(1);
    }

    std::cerr << "Graph loaded successfully." << std::endl;

    // Read queries
    json queries_data = read_json_file(queries_file);

    json results_data;
    results_data["meta"] = queries_data["meta"];
    results_data["results"] = json::array();

    // Process each query
    if (queries_data.contains("events") && queries_data["events"].is_array()) {
        for (const auto &query : queries_data["events"]) {
            try {
                auto start_time = std::chrono::high_resolution_clock::now();

                json result;
                result["id"] = query["id"];

                // Parse delivery scheduling query
                std::vector<Order> orders;
                int num_drivers = 1;
                std::string depot_node = "0";

                if (query.contains("orders") && query["orders"].is_array()) {
                    for (const auto &order_json : query["orders"]) {
                        Order order;
                        order.order_id = order_json["order_id"].get<int>();
                        order.pickup_node = std::to_string(order_json["pickup"].get<int>());
                        order.dropoff_node = std::to_string(order_json["dropoff"].get<int>());
                        orders.push_back(order);
                    }
                }

                if (query.contains("fleet")) {
                    num_drivers = query["fleet"]["num_delievery_guys"].get<int>();
                    depot_node = std::to_string(query["fleet"]["depot_node"].get<int>());
                }

                // Run delivery scheduling
                DeliveryScheduler scheduler(graph, num_drivers, depot_node);
                SchedulingResult scheduling_result = scheduler.schedule_deliveries(orders);

                // Build output
                json assignments_array = json::array();
                for (size_t i = 0; i < scheduling_result.assignments.size(); ++i) {
                    const auto &route = scheduling_result.assignments[i];
                    json assignment;
                    assignment["driver_id"] = i;

                    json route_array = json::array();
                    for (const auto &node : route.route) {
                        try {
                            route_array.push_back(std::stoi(node));
                        } catch (...) {
                            route_array.push_back(node);
                        }
                    }
                    assignment["route"] = route_array;
                    assignment["order_ids"] = route.order_ids;

                    assignments_array.push_back(assignment);
                }

                result["assignments"] = assignments_array;

                json metrics;
                metrics["total_delivery_time_s"] = scheduling_result.total_delivery_time;
                metrics["max_delivery_time_s"] = scheduling_result.max_delivery_time;
                metrics["total_distance_m"] = scheduling_result.total_distance;

                result["metrics"] = metrics;

                auto end_time = std::chrono::high_resolution_clock::now();
                auto processing_time = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
                result["processing_time"] = processing_time;

                results_data["results"].push_back(result);

            } catch (const std::exception &e) {
                std::cerr << "Error processing query " << query.value("id", -1) << ": " << e.what() << std::endl;
                json error_result;
                error_result["id"] = query.value("id", -1);
                error_result["error"] = e.what();
                results_data["results"].push_back(error_result);
            }
        }
    }

    // Write output
    std::ofstream out_file(output_file);
    if (!out_file.is_open()) {
        std::cerr << "Error: Could not open output file: " << output_file << std::endl;
        exit(1);
    }

    try {
        out_file << results_data.dump(4) << std::endl;
        out_file.close();
        std::cerr << "Results written to " << output_file << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Error writing output: " << e.what() << std::endl;
        exit(1);
    }

    return 0;
}
