#include "Graph.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include <queue>
#include <chrono>

constexpr double LAT_TO_METER = 111000.0; // approximate degrees → meters

// helper: lowercase a string in-place
static inline void to_lower_inplace(std::string &s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return std::tolower(c); });
}

// helper: extract road_type from JSON
static inline std::string extract_road_type(const json &json_val) {
    if (json_val.is_string()) {
        return json_val.get<std::string>();
    } else if (json_val.is_array() && json_val.size() > 0) {
        return json_val[0].get<std::string>();
    }
    return "";
}

bool Graph::load_from_json(const std::string &graph_json_file_path)
{
    std::ifstream ifs(graph_json_file_path);
    if (!ifs.is_open()) {
        std::cerr << "Error: could not open graph file: " << graph_json_file_path << std::endl;
        return false;
    }

    json data;
    try {
        ifs >> data;
    } catch (const json::parse_error &e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
        return false;
    }

    // Parse nodes
    if (!data.contains("nodes") || !data["nodes"].is_array()) {
        std::cerr << "Error: JSON missing 'nodes' array." << std::endl;
        return false;
    }

    nodes.clear();
    for (size_t i = 0; i < data["nodes"].size(); ++i) {
        try {
            const auto &node_json = data["nodes"][i];
            Node node;
            node.id = node_json.at("id").is_number()
                        ? std::to_string(node_json.at("id").get<int>())
                        : node_json.at("id").get<std::string>();
            node.lat = node_json.at("lat").get<double>();
            node.lon = node_json.at("lon").get<double>();

            if (node_json.contains("pois") && node_json["pois"].is_array()) {
                for (size_t j = 0; j < node_json["pois"].size(); ++j) {
                    const auto &p = node_json["pois"][j];
                    if (!p.is_string()) continue;
                    std::string poi = p.get<std::string>();
                    to_lower_inplace(poi);
                    node.pois.push_back(poi);
                }
            }
            nodes[node.id] = std::move(node);
        } catch (const json::exception &e) {
            std::cerr << "Error parsing node " << i << ": " << e.what() << std::endl;
        }
    }

    // Parse edges
    if (!data.contains("edges") || !data["edges"].is_array()) {
        std::cerr << "Error: JSON missing 'edges' array." << std::endl;
        return false;
    }

    adj_list.clear();
    edge_defaults_.clear();

    for (size_t i = 0; i < data["edges"].size(); ++i) {
        try {
            const auto &edge_json = data["edges"][i];
            std::string u = edge_json.at("u").is_number() ? std::to_string(edge_json.at("u").get<int>()) : edge_json.at("u").get<std::string>();
            std::string v = edge_json.at("v").is_number() ? std::to_string(edge_json.at("v").get<int>()) : edge_json.at("v").get<std::string>();
            int edge_id = edge_json.value("id", -1);
            bool oneway = edge_json.value("oneway", false);
            double length_m = edge_json.value("length", 0.0);
            double avg_time_s = edge_json.value("average_time", 0.0);

            std::string road_type;
            if (edge_json.contains("road_type")) {
                road_type = extract_road_type(edge_json.at("road_type"));
            }

            if (!nodes.count(u) || !nodes.count(v)) {
                std::cerr << "Warning: edge references unknown node: " << u << " -> " << v << std::endl;
                continue;
            }

            edge_defaults_[edge_id] = EdgeDefaults{u, v, oneway, road_type, length_m, avg_time_s};

            Edge e_uv;
            e_uv.id = edge_id;
            e_uv.to_node_id = v;
            e_uv.distance = length_m;
            e_uv.average_time_sec = avg_time_s;
            e_uv.is_oneway = oneway;
            e_uv.road_type = road_type;
            e_uv.speed_ms = (avg_time_s > 0.0) ? (length_m / avg_time_s) : 0.0;

            adj_list[u].push_back(e_uv);

            if (!oneway) {
                Edge e_vu = e_uv;
                e_vu.to_node_id = u;
                adj_list[v].push_back(e_vu);
            }
        } catch (const json::exception &e) {
            std::cerr << "Error parsing edge " << i << ": " << e.what() << std::endl;
        }
    }

    std::cerr << "Graph loaded. Nodes: " << nodes.size()
              << ", adjacency entries: " << adj_list.size() << std::endl;
    return true;
}

double Graph::euclidean_distance(const std::string &id1, const std::string &id2) const
{
    if (!nodes.count(id1) || !nodes.count(id2))
        return std::numeric_limits<double>::infinity();

    const Node &n1 = nodes.at(id1);
    const Node &n2 = nodes.at(id2);

    double d_lat = (n1.lat - n2.lat) * LAT_TO_METER;
    double d_lon = (n1.lon - n2.lon) * (LAT_TO_METER * std::cos(M_PI * n1.lat / 180.0));
    return std::sqrt(d_lat*d_lat + d_lon*d_lon);
}

std::string Graph::find_nearest_node_id(double lat, double lon) const
{
    std::string nearest = "";
    double min_dist = std::numeric_limits<double>::infinity();

    for (const auto &[node_id, node] : nodes) {
        double d_lat = (node.lat - lat) * LAT_TO_METER;
        double d_lon = (node.lon - lon) * (LAT_TO_METER * std::cos(M_PI * node.lat / 180.0));
        double dist = std::sqrt(d_lat*d_lat + d_lon*d_lon);
        if (dist < min_dist) {
            min_dist = dist;
            nearest = node_id;
        }
    }
    return nearest;
}

// Dijkstra's algorithm for shortest path
double Graph::get_shortest_path_distance(const std::string &from, const std::string &to)
{
    if (!node_exists(from) || !node_exists(to)) {
        return std::numeric_limits<double>::infinity();
    }
    if (from == to) return 0.0;

    std::unordered_map<std::string, double> dist;
    std::unordered_map<std::string, bool> visited;

    for (const auto &[node_id, _] : nodes) {
        dist[node_id] = std::numeric_limits<double>::infinity();
    }
    dist[from] = 0.0;

    auto cmp = [&dist](const std::string &a, const std::string &b) {
        return dist[a] > dist[b];
    };
    std::priority_queue<std::string, std::vector<std::string>, decltype(cmp)> pq(cmp);
    pq.push(from);

    while (!pq.empty()) {
        std::string u = pq.top();
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        if (u == to) return dist[to];

        if (!adj_list.count(u)) continue;
        for (const auto &edge : adj_list.at(u)) {
            std::string v = edge.to_node_id;
            double new_dist = dist[u] + edge.distance;
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                pq.push(v);
            }
        }
    }

    return dist[to];
}

std::vector<std::string> Graph::get_shortest_path_nodes(const std::string &from, const std::string &to)
{
    if (!node_exists(from) || !node_exists(to)) {
        return {};
    }
    if (from == to) return {from};

    std::unordered_map<std::string, double> dist;
    std::unordered_map<std::string, std::string> parent;
    std::unordered_map<std::string, bool> visited;

    for (const auto &[node_id, _] : nodes) {
        dist[node_id] = std::numeric_limits<double>::infinity();
        parent[node_id] = "";
    }
    dist[from] = 0.0;

    auto cmp = [&dist](const std::string &a, const std::string &b) {
        return dist[a] > dist[b];
    };
    std::priority_queue<std::string, std::vector<std::string>, decltype(cmp)> pq(cmp);
    pq.push(from);

    while (!pq.empty()) {
        std::string u = pq.top();
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        if (u == to) break;

        if (!adj_list.count(u)) continue;
        for (const auto &edge : adj_list.at(u)) {
            std::string v = edge.to_node_id;
            double new_dist = dist[u] + edge.distance;
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                parent[v] = u;
                pq.push(v);
            }
        }
    }

    // Reconstruct path
    std::vector<std::string> path;
    std::string current = to;
    while (!current.empty()) {
        path.push_back(current);
        current = parent[current];
    }
    std::reverse(path.begin(), path.end());
    return path;
}

void Graph::precompute_all_pairs_shortest_paths()
{
    std::cerr << "Precomputing all-pairs shortest paths..." << std::endl;

    for (const auto &[from_node, _] : nodes) {
        for (const auto &[to_node, __] : nodes) {
            distance_matrix[from_node][to_node] = get_shortest_path_distance(from_node, to_node);
            path_matrix[from_node][to_node] = get_shortest_path_nodes(from_node, to_node);
        }
    }
    is_distance_precomputed = true;
    std::cerr << "Precomputation complete." << std::endl;
}

double Graph::get_precomputed_distance(const std::string& from, const std::string& to) const
{
    if (!is_distance_precomputed) return std::numeric_limits<double>::infinity();
    if (distance_matrix.count(from) && distance_matrix.at(from).count(to)) {
        return distance_matrix.at(from).at(to);
    }
    return std::numeric_limits<double>::infinity();
}

const std::vector<std::string>& Graph::get_precomputed_path(const std::string& from, const std::string& to) const
{
    static const std::vector<std::string> empty;
    if (!is_distance_precomputed) return empty;
    if (path_matrix.count(from) && path_matrix.at(from).count(to)) {
        return path_matrix.at(from).at(to);
    }
    return empty;
}

int Graph::get_edge_count() const
{
    int count = 0;
    for (const auto &[_, edges] : adj_list) {
        count += edges.size();
    }
    return count;
}

void Graph::preprocess()
{
    std::cerr << "Preprocessing graph..." << std::endl;
    is_preprocessed = true;
}

const std::vector<std::string> &Graph::get_nodes_with_poi(const std::string &poi) const
{
    static const std::vector<std::string> empty;
    if (poi_index.count(poi)) {
        return poi_index.at(poi);
    }
    return empty;
}

double Graph::euclidean_distance_from_coords(double lat, double lon, const std::string &node_id) const
{
    if (!node_exists(node_id)) return std::numeric_limits<double>::infinity();
    const Node &n = nodes.at(node_id);
    double d_lat = (n.lat - lat) * LAT_TO_METER;
    double d_lon = (n.lon - lon) * (LAT_TO_METER * std::cos(M_PI * n.lat / 180.0));
    return std::sqrt(d_lat*d_lat + d_lon*d_lon);
}
