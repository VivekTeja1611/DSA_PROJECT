#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <limits>
#include <cmath>
#include <optional>
#include "json.hpp"
using json = nlohmann::json;

/**
 * Node and Edge definitions using explicit units:
 *  - distance: meters
 *  - average_time_sec: seconds
 *  - speed_ms: meters / second
 */

struct Node
{
    std::string id;
    double lat = 0.0;
    double lon = 0.0;
    std::vector<std::string> pois; // stored normalized to lowercase
};

struct Edge
{
    int id = -1;                   // exported edge id (integer)
    std::string to_node_id;        // destination node id (string)
    double distance = 0.0;         // meters
    double average_time_sec = 0.0; // seconds
    bool is_oneway = false;
    std::string road_type;
    double speed_ms = 0.0;             // meters/second
    std::vector<double> speed_profile; // 96 speed values (15-min intervals) in m/s
};

class Graph
{
private:
    std::unordered_map<std::string, std::vector<Edge>> adj_list;
    std::unordered_map<std::string, Node> nodes;
    // For pre-processing
    std::unordered_map<std::string, std::vector<std::string>> poi_index; // poi -> node_ids
    bool is_preprocessed = false;
    std::unordered_map<std::string, std::unordered_map<std::string, double>> distance_matrix;
    std::unordered_map<std::string, std::unordered_map<std::string, std::vector<std::string>>> path_matrix;
    bool is_distance_precomputed = false;

    // Default metadata per edge id, used for re-adding removed edges
    struct EdgeDefaults
    {
        std::string u; // from node id
        std::string v; // to node id
        bool is_oneway = false;
        std::string road_type;
        double distance = 0.0;         // meters
        double average_time_sec = 0.0; // seconds
    };
    std::unordered_map<int, EdgeDefaults> edge_defaults_; // edge_id → defaults

public:
    Graph() = default;
    // pre-processing
    void preprocess();
    const std::vector<std::string> &get_nodes_with_poi(const std::string &poi) const;
    double euclidean_distance_from_coords(double lat, double lon, const std::string &node_id) const;

    void precompute_all_pairs_shortest_paths();

    // Access precomputed data
    double get_precomputed_distance(const std::string& from, const std::string& to) const;
    const std::vector<std::string>& get_precomputed_path(const std::string& from, const std::string& to) const;

    // Check if precomputed
    bool is_precomputed() const { return is_distance_precomputed; }

    // Core functions
    bool load_from_json(const std::string &graph_json_file_path);
    double euclidean_distance(const std::string &id1, const std::string &id2) const;
    double get_shortest_path_distance(const std::string &from, const std::string &to);
    std::vector<std::string> get_shortest_path_nodes(const std::string &from, const std::string &to);

    // Accessors
    const std::unordered_map<std::string, std::vector<Edge>> &get_adj_list() const { return adj_list; }
    const std::unordered_map<std::string, Node> &get_nodes() const { return nodes; }
    bool node_exists(const std::string &node_id) const { return nodes.count(node_id) > 0; }
    int get_node_count() const { return nodes.size(); }
    int get_edge_count() const;

    // Utilities
    std::string find_nearest_node_id(double lat, double lon) const;
};
