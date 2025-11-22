#include <fstream>
#include <iostream>
#include <sstream>
#include <set>
#include <iomanip>
#include "Algorithms.hpp"
#include "Graph.hpp"

using json = nlohmann::json;

//-------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------

// Function to read JSON file
json read_json_file(const std::string &filepath)
{
    std::ifstream file(filepath);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open JSON file: " << filepath << std::endl;
        exit(1);
    }
    json data;
    try
    {
        file >> data;
    }
    catch (const nlohmann::json::exception &e)
    {
        std::cerr << "Error parsing JSON file " << filepath << ": " << e.what() << std::endl;
        exit(1);
    }
    return data;
}

//-------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------

// Function to write JSON output to the Phase-2 directory
void write_json_output(const json &output_data, const std::string &filename = "Phase-2/output.json")
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open output file: " << filename << std::endl;
        return;
    }
    file << std::setw(4) << output_data << std::endl;
    std::cout << "Results written to " << filename << std::endl;
}
//-------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------

json k_shortest_paths(Graph &graph, json &query)
{
    int query_id = query.at("id");
    std::string source = std::to_string(query.at("source").get<int>());
    std::string target = std::to_string(query.at("target").get<int>());
    int k = query.at("k");
    std::string mode = query.at("mode"); // usually "distance"

    return handle_k_shortest_paths_batch(graph, query_id, source, target, k, mode);
}

//-------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------

json k_shortest_paths_heuristic(Graph &graph, json &query)
{
    int query_id = query.at("id");
    std::string source = std::to_string(query.at("source").get<int>());
    std::string target = std::to_string(query.at("target").get<int>());
    int k = query.at("k");

    auto heuristic = query.at("heuristic");
    double overlap_penalty = heuristic.at("overlap_penalty");
    double distance_penalty = heuristic.at("distance_penalty");

    return handle_k_shortest_paths_heuristic_batch(graph, query_id, source, target, k, overlap_penalty, distance_penalty);
}

//-------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------

json approx_shortest_path(Graph &graph, json &query)
{
    json output;
    int query_id = query.at("id");
    long long time_budget_ms = query.at("time_budget_ms");
    double error_pct = query.at("acceptable_error_pct").get<double>();
    double weighted_factor_epsilon = 1.0 + error_pct / 100.0;
    
    // Extract the queries array from the query object
    json queries_data;
    queries_data["queries"] = query.at("queries");  // Extract the queries array
    
    output = handle_approx_shortest_path_batch(graph, query_id, queries_data, time_budget_ms, weighted_factor_epsilon);
    return output;
}

//-------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " <graph_json_file> <queries_json_file>" << std::endl;
        return 1;
    }

    std::string graph_path = argv[1];
    std::string queries_path = argv[2];

    // --- 1. Load Graph ---
    Graph graph;
    if (!graph.load_from_json(graph_path))
    {
        std::cerr << "Failed to load graph. Exiting." << std::endl;
        return 1;
    }

    std::cout << "Precomputing landmarks for ALT heuristic..." << std::endl;
    graph.precompute_landmarks(16);

    // --- 2. Load Queries ---
    json queries_data = read_json_file(queries_path);
    if (!queries_data.contains("meta") || !queries_data.contains("events") || !queries_data["events"].is_array())
    {
        // Fix error message here if desired
        std::cerr << "Queries JSON must contain an array named 'events'." << std::endl;
        return 1;
    }

    // --- 3. Process Queries ---
    // Algorithm algorithm(graph);
    json final_output = nlohmann::json::array();

    for (auto &query : queries_data["events"])
    {
        std::string type = query.at("type");
        json response;
        if (type == "k_shortest_paths")
        {
            int query_id = query.at("id");
            std::string source = std::to_string(query.at("source").get<int>());
            std::string target = std::to_string(query.at("target").get<int>());
            int k = query.at("k");
            std::string mode = query.at("mode");
            response = handle_k_shortest_paths_batch(graph, query_id, source, target, k, mode);
        }
        else if (type == "k_shortest_paths_heuristic")
        {
            int query_id = query.at("id");
            std::string source = std::to_string(query.at("source").get<int>());
            std::string target = std::to_string(query.at("target").get<int>());
            int k = query.at("k");
            auto heuristic = query.at("heuristic");
            double overlap_penalty = heuristic.at("overlap_penalty");
            double distance_penalty = heuristic.at("distance_penalty");

            response = handle_k_shortest_paths_heuristic_batch(graph, query_id, source, target, k, overlap_penalty, distance_penalty);
        }
        else if (type == "approx_shortest_path")
        {     
            response = approx_shortest_path(graph, query);
        }
        else
        {
            std::cerr << "Warning: Unknown query type: " << type << " (ID: " << query.at("id") << ")" << std::endl;
            continue;
        }

        final_output.push_back(response);
    }

    // --- 4. Output Results ---
    write_json_output(final_output);

    return 0;
}