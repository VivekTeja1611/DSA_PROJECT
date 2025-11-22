#include "Algorithms.hpp"
#include "Graph.hpp"
using json = nlohmann::json;
using namespace std::chrono;
using NodeId = std::string;

//-------------------------------------------------------------------------------------------------------------
// HELPER FUNCTIONS AND STRUCTURES
//-------------------------------------------------------------------------------------------------------------

// Tuple for Priority Queue: (f_score, node_id)
using PQueueElement = std::pair<double, NodeId>;
struct Cand
{
    double cost;
    std::vector<int> path;
};

struct CandCmp
{
    bool operator()(const Cand &a, const Cand &b) const
    {
        if (a.cost != b.cost)
            return a.cost > b.cost; // lower cost first
        return a.path > b.path;     // tie-break by path
    }
};

static inline std::string serialize_path(const std::vector<int> &p)
{
    std::string s;
    s.reserve(p.size() * 4);
    for (size_t i = 0; i < p.size(); ++i)
    {
        if (i)
            s.push_back(',');
        s += std::to_string(p[i]);
    }
    return s;
}

static double path_cost_min_parallel(const Graph &g,
                                     const std::vector<int> &nodes,
                                     const std::string &mode)
{
    double total = 0.0;
    for (size_t i = 0; i + 1 < nodes.size(); ++i)
    {
        std::string u = std::to_string(nodes[i]);
        std::string v = std::to_string(nodes[i + 1]);

        auto it = g.get_adj_list().find(u);
        if (it == g.get_adj_list().end())
            return std::numeric_limits<double>::infinity();

        double best = std::numeric_limits<double>::infinity();
        for (const auto &e : it->second)
        {
            if (e.to_node_id == v)
            {
                double w = (mode == "time") ? e.average_time_sec : e.distance;
                if (std::isfinite(w))
                    best = std::min(best, w);
            }
        }
        if (!std::isfinite(best))
            return best;
        total += best;
    }
    return total;
}

//-------------------------------------------------------------------------------------------------------------
// YEN'S ALGORITHM STRUCTURES
//-------------------------------------------------------------------------------------------------------------

struct Path
{
    double cost;
    std::vector<std::string> nodes;

    bool operator<(const Path &other) const
    {
        if (cost != other.cost)
            return cost < other.cost;
        return nodes < other.nodes;
    }

    bool operator==(const Path &other) const
    {
        return nodes == other.nodes;
    }
};

// Helper function for priority queue to get min-heap behavior
struct PathCompare
{
    bool operator()(const Path &a, const Path &b) const
    {
        return a.cost > b.cost; // For min-heap (lower cost first)
    }
};

// For storing banned edges
struct EdgeKey
{
    std::string from;
    std::string to;

    bool operator==(const EdgeKey &other) const
    {
        return from == other.from && to == other.to;
    }
};

struct EdgeKeyHash
{
    std::size_t operator()(const EdgeKey &key) const
    {
        return std::hash<std::string>{}(key.from) ^ (std::hash<std::string>{}(key.to) << 1);
    }
};

//-------------------------------------------------------------------------------------------------------------
// APPROX SHORTEST PATH
//-------------------------------------------------------------------------------------------------------------

/**
 * @brief Finds the approximate shortest path distance using Weighted A* (A* with epsilon).
 * @param graph The loaded graph object.
 * @param source The starting node ID.
 * @param target The destination node ID.
 * @param time_limit_ms Maximum milliseconds allowed for this single query.
 * @return The approximate minimum cost or infinity if unreachable or timeout.
 */
double run_weighted_a_star(Graph &graph, const NodeId &source, const NodeId &target, long long time_limit_ms)
{
    if (source == target)
        return 0.0;

    if (!graph.get_nodes().count(source) || !graph.get_nodes().count(target))
    {
        return std::numeric_limits<double>::infinity();
    }

    // Min-Heap based on f_score
    std::priority_queue<PQueueElement, std::vector<PQueueElement>, std::greater<PQueueElement>> pq;

    // g_score: Actual cost from source to node
    std::unordered_map<NodeId, double> g_score;
    g_score[source] = 0.0;

    // visited: Set of nodes that have been fully processed
    std::unordered_set<NodeId> visited;

    double h_s = graph.euclidean_distance(source, target);

    double f_s_approx = g_score[source] + h_s * graph.WEIGHTED_FACTOR;
    pq.push({f_s_approx, source});
    size_t nodes_explored = 0;
    auto algo_start_time = high_resolution_clock::now();

    while (!pq.empty())
    {
        auto current_algo_time = high_resolution_clock::now();
        auto elapsed_ms = duration_cast<milliseconds>(current_algo_time - algo_start_time).count();
        if (elapsed_ms > time_limit_ms)
        {
            std::cerr << "WARNING: A* time limit exceeded (" << elapsed_ms << "ms > " << time_limit_ms << "ms). Returning infinity." << std::endl;
            return std::numeric_limits<double>::infinity();
        }
        double f_score_u = pq.top().first;
        NodeId u = pq.top().second;
        pq.pop();
        if (visited.count(u) > 0)
        {
            continue;
        }
        visited.insert(u);

        // Get the g_score for this node
        if (g_score.find(u) == g_score.end())
        {
            continue;
        }

        double g_score_u = g_score.at(u);
        if (u == target)
        {
            return g_score.at(u);
        }

        // Iterate through neighbors
        if (graph.get_adj_list().count(u))
        {
            try
            {
                for (const auto &edge : graph.get_adj_list().at(u))
                {
                    NodeId v = edge.to_node_id;
                    // Use average_time_sec as the edge cost for shortest time paths
                    double edge_cost = edge.distance;

                    double tentative_g_score = g_score.at(u) + edge_cost;

                    // Relaxation condition
                    if (g_score.find(v) == g_score.end() || tentative_g_score < g_score.at(v))
                    {
                        g_score[v] = tentative_g_score;

                        double h_v = graph.euclidean_distance(v, target);

                        double f_v_approx = g_score.at(v) + h_v * graph.WEIGHTED_FACTOR;
                        pq.push({f_v_approx, v});
                    }
                }
            }
            catch (const std::exception &e)
            {
                std::cerr << "ERROR in neighbor iteration: " << e.what() << std::endl;
                throw;
            }
        }
    }
    return std::numeric_limits<double>::infinity();
}

//-------------------------------------------------------------------------------------------------------------
// BATCH QUERY HANDLER WITH TIME BUDGET
//-------------------------------------------------------------------------------------------------------------

/**
 * @brief Processes a batch of Approximate Shortest Path queries with a strict time budget.
 * @param graph The loaded graph object.
 * @param query_id The ID for the overall batch query output.
 * @param queries_json The list of source/target pairs to process.
 * @param time_budget_ms The maximum time allowed for the entire batch.
 * @param mode The optimization criteria ("time" or "distance").
 * @param weighted_factor_epsilon The tunable approximation factor (e.g., 1.05).
 * @return A JSON object containing the results and the overall query ID.
 */
json handle_approx_shortest_path_batch(
    Graph &graph,
    int query_id,
    const json &queries_json,
    long long time_budget_ms,
    double weighted_factor_epsilon)
{
    // Set the tunable factor for approximation (e.g., 1.05)
    graph.WEIGHTED_FACTOR = weighted_factor_epsilon;
    const json &path_pairs = queries_json.at("queries");
    std::vector<double> distances;
    // Start the high-resolution timer for the entire batch
    auto batch_start_time = high_resolution_clock::now();

    for (const auto &query_json : path_pairs)
    {
        // --- 1. Check remaining time budget ---
        auto current_time = high_resolution_clock::now();
        auto elapsed_ms = duration_cast<milliseconds>(current_time - batch_start_time).count();
        long long remaining_ms = time_budget_ms - elapsed_ms;

        if (remaining_ms <= 0)
        {
            // Budget exhausted - stop processing remaining queries
            std::cerr << "WARNING: Time budget exhausted (" << elapsed_ms << "ms >= " << time_budget_ms << "ms). Stopping batch processing." << std::endl;
            break;
        }

        // --- 2. Process Query with allocated time ---
        try
        {
            NodeId source;
            NodeId target;
            if (query_json.at("source").is_number())
            {
                int source_int = query_json.at("source").get<int>();
                source = std::to_string(source_int);
            }
            else if (query_json.at("source").is_string())
            {
                source = query_json.at("source").get<std::string>();
            }
            if (query_json.at("target").is_number())
            {
                int target_int = query_json.at("target").get<int>();
                target = std::to_string(target_int);
            }
            else if (query_json.at("target").is_string())
            {
                target = query_json.at("target").get<std::string>();
            }

            // Run the Weighted A* search with remaining time
            double distance = run_weighted_a_star(graph, source, target, remaining_ms);
            distances.push_back(distance);
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error processing individual query: " << e.what() << std::endl;
            distances.push_back(std::numeric_limits<double>::infinity()); // Mark as failed
        }
    }

    // 3. Construct Output JSON
    // Round all distances to 2 decimal places
    json distances_rounded = json::array();
    for (double dist : distances)
    {
        if (std::isinf(dist))
        {
            distances_rounded.push_back(99999.0);
        }
        else
        {
            // Round to 2 decimal places
            double rounded = std::round(dist * 100.0) / 100.0;
            distances_rounded.push_back(rounded);
        }
    }

    json output = {
        {"id", query_id},
        {"distances", distances_rounded}};

    return output;
}

//-------------------------------------------------------------------------------------------------------------
// K SHORTEST PATH USING YEN'S ALGORITHM WITH ALT HEURISTIC
//-------------------------------------------------------------------------------------------------------------

/**
 * @brief Run A* search with ALT heuristic for Yen's algorithm
 */
Path run_astar_alt(Graph &graph, const std::string &source, const std::string &target,
                   const std::unordered_set<EdgeKey, EdgeKeyHash> &banned_edges = {})
{
    if (source == target)
    {
        return {0.0, {source}};
    }

    using PQueueElement = std::pair<double, std::string>;
    std::priority_queue<PQueueElement, std::vector<PQueueElement>, std::greater<PQueueElement>> pq;

    std::unordered_map<std::string, double> g_score;
    std::unordered_map<std::string, std::string> came_from;
    std::unordered_set<std::string> closed_set;

    g_score[source] = 0.0;

    double h_source;
    if (graph.is_landmarks_initialized())
    {
        h_source = graph.get_landmark_heuristic_exact(source, target);
    }
    else
    {
        h_source = graph.euclidean_distance(source, target);
    }

    pq.push({h_source, source});

    while (!pq.empty())
    {
        auto [f_score, current] = pq.top();
        pq.pop();

        if (closed_set.count(current))
            continue;
        closed_set.insert(current);

        if (current == target)
        {
            // Reconstruct path
            std::vector<std::string> path;
            std::string node = target;
            while (node != source)
            {
                path.push_back(node);
                node = came_from[node];
            }
            path.push_back(source);
            std::reverse(path.begin(), path.end());
            return {g_score[target], path};
        }

        if (!graph.get_adj_list().count(current))
            continue;

        for (const auto &edge : graph.get_adj_list().at(current))
        {
            EdgeKey edge_key{current, edge.to_node_id};
            if (banned_edges.count(edge_key))
                continue;

            std::string neighbor = edge.to_node_id;
            double tentative_g_score = g_score[current] + edge.distance;

            if (!g_score.count(neighbor) || tentative_g_score < g_score[neighbor])
            {
                came_from[neighbor] = current;
                g_score[neighbor] = tentative_g_score;

                double h_neighbor;
                if (graph.is_landmarks_initialized())
                {
                    h_neighbor = graph.get_landmark_heuristic_exact(neighbor, target);
                }
                else
                {
                    h_neighbor = graph.euclidean_distance(neighbor, target);
                }

                double f_score_neighbor = tentative_g_score + h_neighbor;
                pq.push({f_score_neighbor, neighbor});
            }
        }
    }

    return {std::numeric_limits<double>::infinity(), {}};
}

/**
 * @brief Yen's algorithm for k-shortest paths
 */
json handle_k_shortest_paths_batch(
    Graph &graph,
    int query_id,
    const std::string &source,
    const std::string &target,
    int k,
    const std::string &mode)
{

    std::vector<Path> A;                                         // k-shortest paths
    std::priority_queue<Path, std::vector<Path>, PathCompare> B; // candidate paths (min-heap for easy access to best)

    // 1. Find the shortest path
    Path first_path = run_astar_alt(graph, source, target);
    if (first_path.cost == std::numeric_limits<double>::infinity())
    {
        // No path exists
        json output = {
            {"id", query_id},
            {"paths", json::array()}};
        return output;
    }

    A.push_back(first_path);

    for (int ki = 1; ki < k; ki++)
    {
        if (A.empty())
            break;

        Path prev_path = A.back();

        // Spur node ranges from first node to next-to-last node in previous path
        for (size_t i = 0; i < prev_path.nodes.size() - 1; i++)
        {
            std::string spur_node = prev_path.nodes[i];
            std::vector<std::string> root_path(prev_path.nodes.begin(), prev_path.nodes.begin() + i + 1);

            // Remove edges from root path that are part of previous shortest paths
            std::unordered_set<EdgeKey, EdgeKeyHash> banned_edges;
            for (const auto &path : A)
            {
                if (path.nodes.size() > i && std::equal(root_path.begin(), root_path.end(), path.nodes.begin()))
                {
                    banned_edges.insert({path.nodes[i], path.nodes[i + 1]});
                }
            }

            // Remove nodes from root path (except spur node)
            // This is handled implicitly by using banned edges

            // Find spur path from spur node to target
            Path spur_path = run_astar_alt(graph, spur_node, target, banned_edges);

            if (spur_path.cost != std::numeric_limits<double>::infinity())
            {
                // Combine root path and spur path
                std::vector<std::string> total_path = root_path;
                total_path.insert(total_path.end(), spur_path.nodes.begin() + 1, spur_path.nodes.end());

                // Calculate total cost
                double total_cost = 0.0;
                for (size_t j = 0; j < total_path.size() - 1; j++)
                {
                    const auto &edges = graph.get_adj_list().at(total_path[j]);
                    for (const auto &edge : edges)
                    {
                        if (edge.to_node_id == total_path[j + 1])
                        {
                            total_cost += edge.distance;
                            break;
                        }
                    }
                }

                Path candidate{total_cost, total_path};

                // Check if candidate is new
                bool is_new = true;
                for (const auto &existing : A)
                {
                    if (existing == candidate)
                    {
                        is_new = false;
                        break;
                    }
                }
                if (is_new)
                {
                    // Convert priority_queue to vector to check contents
                    std::vector<Path> temp;
                    while (!B.empty())
                    {
                        temp.push_back(B.top());
                        B.pop();
                    }
                    for (const auto &existing_candidate : temp)
                    {
                        if (existing_candidate == candidate)
                        {
                            is_new = false;
                        }
                    }
                    // Restore the priority queue
                    for (const auto &item : temp)
                    {
                        B.push(item);
                    }
                }

                if (is_new)
                {
                    B.push(candidate);
                }
            }
        }

        if (B.empty())
        {
            break; // No more candidates
        }

        // Add the best candidate to A
        A.push_back(B.top());
        B.pop();

        // Keep B size manageable - remove worst candidates if too many
        if (B.size() > k * 2)
        {
            std::vector<Path> temp;
            for (int i = 0; i < k && !B.empty(); i++)
            {
                temp.push_back(B.top());
                B.pop();
            }
            // Clear and restore only the best k candidates
            while (!B.empty())
                B.pop();
            for (const auto &item : temp)
            {
                B.push(item);
            }
        }
    }

    // Prepare output
    json paths_array = json::array();
    for (const auto &path : A)
    {
        if (path.cost == std::numeric_limits<double>::infinity())
            continue;

        json path_obj;
        path_obj["cost"] = std::round(path.cost * 100.0) / 100.0; // Round to 2 decimal places

        json nodes_array = json::array();
        for (const auto &node : path.nodes)
        {
            // Convert back to integer IDs if they were stored as integers
            try
            {
                nodes_array.push_back(std::stoi(node));
            }
            catch (...)
            {
                nodes_array.push_back(node);
            }
        }
        path_obj["path"] = nodes_array;

        paths_array.push_back(path_obj);
    }

    json output = {
        {"id", query_id},
        {"paths", paths_array}};

    return output;
}

//-------------------------------------------------------------------------------------------------------------
// K SHORTEST PATH WITH HEURISTIC (GREEDY SELECTION)
//-------------------------------------------------------------------------------------------------------------

/**
 * @brief Greedy selection of diverse paths minimizing total system penalty
 */
std::vector<int> greedy_path_selection(const std::vector<Graph::Path> &candidates, int k, double overlap_threshold) {
    if (candidates.empty() || k <= 0) return {};
    
    std::vector<int> selected;
    std::vector<bool> used(candidates.size(), false);
    
    // Helper function to calculate overlap between two paths
    auto calculate_overlap = [](const Graph::Path &p1, const Graph::Path &p2) {
        std::unordered_set<std::string> edges1, edges2;
        
        // Convert paths to edge sets
        for (size_t i = 0; i < p1.nodes.size() - 1; i++) {
            edges1.insert(p1.nodes[i] + "-" + p1.nodes[i+1]);
        }
        for (size_t i = 0; i < p2.nodes.size() - 1; i++) {
            edges2.insert(p2.nodes[i] + "-" + p2.nodes[i+1]);
        }
        
        // Calculate overlap percentage
        int common_edges = 0;
        for (const auto &edge : edges1) {
            if (edges2.count(edge)) common_edges++;
        }
        
        return (double)common_edges / std::max(edges1.size(), edges2.size());
    };
    
    // Helper function to calculate total penalty for a selection
    auto calculate_total_penalty = [&](const std::vector<int> &selection) {
        double total_penalty = 0.0;
        
        for (int idx : selection) {
            const auto &path = candidates[idx];
            
            // Distance penalty = percentage difference from shortest + 0.1
            double shortest_cost = candidates[0].cost; // First path is shortest
            double distance_penalty = ((path.cost - shortest_cost) / shortest_cost) + 0.1;
            
            // Overlap penalty = count of paths with overlap > threshold
            double overlap_penalty = 0.0;
            for (int other_idx : selection) {
                if (other_idx != idx) {
                    double overlap = calculate_overlap(path, candidates[other_idx]);
                    if (overlap > overlap_threshold / 100.0) {
                        overlap_penalty += 1.0;
                    }
                }
            }
            
            total_penalty += overlap_penalty * distance_penalty;
        }
        
        return total_penalty;
    };
    
    // Step 1: Start with shortest path
    selected.push_back(0);
    used[0] = true;
    
    // Step 2: Greedily add paths that minimize penalty increase
    while (selected.size() < k && selected.size() < candidates.size()) {
        double min_penalty_increase = std::numeric_limits<double>::max();
        int best_candidate = -1;
        double current_penalty = calculate_total_penalty(selected);
        
        for (int i = 0; i < candidates.size(); i++) {
            if (used[i]) continue;
            
            std::vector<int> new_selection = selected;
            new_selection.push_back(i);
            double new_penalty = calculate_total_penalty(new_selection);
            double penalty_increase = new_penalty - current_penalty;
            
            if (penalty_increase < min_penalty_increase) {
                min_penalty_increase = penalty_increase;
                best_candidate = i;
            }
        }
        
        if (best_candidate != -1) {
            selected.push_back(best_candidate);
            used[best_candidate] = true;
        } else {
            break;
        }
    }
    
    return selected;
}

/**
 * @brief K Shortest Paths with Heuristic (Diverse Path Selection)
 */
json handle_k_shortest_paths_heuristic_batch(
    Graph &graph,
    int query_id,
    const std::string &source,
    const std::string &target,
    int k,
    double overlap_penalty,
    double distance_penalty) 
{
    // Step 1: Generate candidate paths using Yen's algorithm (more than k)
    int num_candidates = std::min(30, k * 6); // Generate more candidates for diversity
    auto exact_result = handle_k_shortest_paths_batch(graph, query_id, source, target, num_candidates, "distance");
    
    if (!exact_result.contains("paths") || exact_result["paths"].empty()) {
        return {{"id", query_id}, {"paths", json::array()}};
    }
    
    // Step 2: Convert JSON paths to Graph::Path objects
    std::vector<Graph::Path> candidates;
    for (const auto &path_json : exact_result["paths"]) {
        Graph::Path path;
        path.cost = path_json["cost"];
        for (const auto &node : path_json["path"]) {
            path.nodes.push_back(std::to_string(node.get<int>()));
        }
        candidates.push_back(path);
    }
    
    // Step 3: Use greedy selection to choose diverse paths
    auto selected_indices = greedy_path_selection(candidates, k, overlap_penalty);
    
    // Step 4: Prepare output
    json paths_array = json::array();
    for (int idx : selected_indices) {
        const auto &path = candidates[idx];
        
        json path_obj;
        path_obj["cost"] = std::round(path.cost * 100.0) / 100.0;
        
        json nodes_array = json::array();
        for (const auto &node : path.nodes) {
            try {
                nodes_array.push_back(std::stoi(node));
            } catch (...) {
                nodes_array.push_back(node);
            }
        }
        path_obj["path"] = nodes_array;
        paths_array.push_back(path_obj);
    }
    
    return {
        {"id", query_id},
        {"paths", paths_array}
    };
}