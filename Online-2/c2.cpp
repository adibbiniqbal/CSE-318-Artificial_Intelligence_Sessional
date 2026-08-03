#include <bits/stdc++.h>
using namespace std;

struct Edge
{
    int to;
    int weight;
};

class MaxCutSolver
{
private:
    int vertices, edges;
    vector<vector<Edge>> adj;
    mt19937 rng;

public:
    MaxCutSolver(const string &filename)
    {
        rng.seed(chrono::system_clock::now().time_since_epoch().count());
        load_graph(filename);
    }

    void load_graph(const string &filename)
    {
        ifstream infile(filename);
        if (!infile.is_open())
        {
            std::cerr << "Error opening file: " << filename << std::endl;
            exit(1);
        }

        infile >> vertices >> edges;
        adj.resize(vertices + 1);

        for (int i = 0; i < edges; i++)
        {
            int u, v, w;
            infile >> u >> v >> w;
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        infile.close();
    }

    long long calculate_cut_weight(const std::unordered_set<int> &X)
    {
        long long weight = 0;
        for (int u : X)
        {
            for (const auto &edge : adj[u])
            {
                if (X.find(edge.to) == X.end())
                {
                    weight += edge.weight;
                }
            }
        }
        return weight;
    }

    double randomized_heuristic(int n = 20)
    {
        long long total_weight = 0;
        uniform_int_distribution<int> dist(0, 1);

        for (int i = 0; i < n; i++)
        {
            unordered_set<int> X;
            for (int v = 1; v <= vertices; v++)
            {
                if (dist(rng) == 1)
                {
                    X.insert(v);
                }
            }
            total_weight += calculate_cut_weight(X);
        }
        return static_cast<double>(total_weight) / n;
    }

    unordered_set<int> greedy_heuristic()
    {
        int best_u = 1, best_v = 2, max_w = INT_MIN;
        for (int u = 1; u <= vertices; u++)
        {
            for (const auto &edge : adj[u])
            {
                if (edge.weight > max_w)
                {
                    max_w = edge.weight;
                    best_u = u;
                    best_v = edge.to;
                }
            }
        }

        unordered_set<int> X, Y, unassigned;
        X.insert(best_u);
        Y.insert(best_v);

        for (int i = 1; i <= vertices; i++)
        {
            if (i != best_u && i != best_v)
            {
                unassigned.insert(i);
            }
        }

        while (!unassigned.empty())
        {
            int best_z = -1;
            char target = 'X';
            long long max_gain = LLONG_MIN;

            for (int z : unassigned)
            {
                long long w_X = 0, w_Y = 0;
                for (const auto &edge : adj[z])
                {
                    if (Y.find(edge.to) != Y.end())
                        w_X += edge.weight;
                    if (X.find(edge.to) != X.end())
                        w_Y += edge.weight;
                }

                long long g_val = max(w_X, w_Y);
                if (g_val > max_gain)
                {
                    max_gain = g_val;
                    best_z = z;
                    target = (w_X >= w_Y) ? 'X' : 'Y';
                }
            }

            if (target == 'X')
                X.insert(best_z);
            else
                Y.insert(best_z);
            unassigned.erase(best_z);
        }
        return X;
    }

    // unordered_set<int> semi_greedy_heuristic(double alpha = 0.5)
    // {
    //     int best_u = 1, best_v = 2, max_w = INT_MIN;
    //     for (int u = 1; u <= vertices; u++)
    //     {
    //         for (const auto &edge : adj[u])
    //         {
    //             if (edge.weight > max_w)
    //             {
    //                 max_w = edge.weight;
    //                 best_u = u;
    //                 best_v = edge.to;
    //             }
    //         }
    //     }

    //     unordered_set<int> X, Y;
    //     vector<int> unassigned;
    //     X.insert(best_u);
    //     Y.insert(best_v);

    //     for (int i = 1; i <= vertices; i++)
    //     {
    //         if (i != best_u && i != best_v)
    //         {
    //             unassigned.push_back(i);
    //         }
    //     }

    //     while (!unassigned.empty())
    //     {
    //         vector<long long> g_vals;
    //         vector<char> targets;
    //         long long w_min = LLONG_MAX, w_max = LLONG_MIN;
    //         for (int z : unassigned)
    //         {
    //             long long w_X = 0, w_Y = 0;
    //             for (const auto &edge : adj[z])
    //             {
    //                 if (Y.find(edge.to) != Y.end())
    //                     w_X += edge.weight;
    //                 if (X.find(edge.to) != X.end())
    //                     w_Y += edge.weight;
    //             }

    //             long long g_val = max(w_X, w_Y);
    //             g_vals.push_back(g_val);
    //             targets.push_back((w_X >= w_Y) ? 'X' : 'Y');
    //             w_min = min({w_min, w_X, w_Y});
    //             w_max = max({w_max, w_X, w_Y});
    //         }

    //         double mu = w_min + alpha * (w_max - w_min);
    //         vector<int> rcl_indices;
    //         for (int i = 0; i < unassigned.size(); i++)
    //         {
    //             if (g_vals[i] >= mu)
    //                 rcl_indices.push_back(i);
    //         }
    //         uniform_int_distribution<int> dist(0, rcl_indices.size() - 1);
    //         int selected_idx = rcl_indices[dist(rng)];
    //         int selected_z = unassigned[selected_idx];
    //         if (targets[selected_idx] == 'X')
    //             X.insert(selected_z);
    //         else
    //             Y.insert(selected_z);

    //         unassigned.erase(unassigned.begin() + selected_idx);
    //     }
    //     return X;
    // }

    unordered_set<int> semi_greedy_heuristic(double alpha = 0.5)
    {
        int best_u = 1, best_v = 2, max_w = INT_MIN;
        for (int u = 1; u <= vertices; u++)
        {
            for (const auto &edge : adj[u])
            {
                if (edge.weight > max_w)
                {
                    max_w = edge.weight;
                    best_u = u;
                    best_v = edge.to;
                }
            }
        }

        unordered_set<int> X, Y;
        vector<int> unassigned;
        X.insert(best_u);
        Y.insert(best_v);

        for (int i = 1; i <= vertices; i++)
        {
            if (i != best_u && i != best_v)
            {
                unassigned.push_back(i);
            }
        }

        while (!unassigned.empty())
        {
            vector<long long> g_vals;
            vector<char> targets;
            long long w_min = LLONG_MAX, w_max = LLONG_MIN;
            for (int z : unassigned)
            {
                long long w_X = 0, w_Y = 0;
                for (const auto &edge : adj[z])
                {
                    if (Y.find(edge.to) != Y.end())
                        w_X += edge.weight;
                    if (X.find(edge.to) != X.end())
                        w_Y += edge.weight;
                }

                long long g_val = max(w_X, w_Y);
                g_vals.push_back(g_val);
                targets.push_back((w_X >= w_Y) ? 'X' : 'Y');
                w_min = min({w_min, w_X, w_Y});
                w_max = max({w_max, w_X, w_Y});
            }

            double mu = w_min + alpha * (w_max - w_min);
            vector<int> rcl_indices;
            long long total_rcl_g = 0;

            for (size_t i = 0; i < unassigned.size(); i++)
            {
                if (g_vals[i] >= mu)
                {
                    rcl_indices.push_back(i);
                    total_rcl_g += g_vals[i];
                }
            }

            int selected_idx = -1;

            // Fallback to uniform random selection if total weight is zero
            if (total_rcl_g == 0)
            {
                uniform_int_distribution<int> dist(0, rcl_indices.size() - 1);
                selected_idx = rcl_indices[dist(rng)];
            }
            else
            {
                // Biased selection proportional to g(v)
                uniform_int_distribution<long long> dist(1, total_rcl_g);
                long long random_weight = dist(rng);
                long long cumulative_weight = 0;

                for (int idx : rcl_indices)
                {
                    cumulative_weight += g_vals[idx];
                    if (cumulative_weight >= random_weight)
                    {
                        selected_idx = idx;
                        break;
                    }
                }
            }

            int selected_z = unassigned[selected_idx];
            if (targets[selected_idx] == 'X')
                X.insert(selected_z);
            else
                Y.insert(selected_z);

            unassigned.erase(unassigned.begin() + selected_idx);
        }
        return X;
    }

    pair<long long, int> local_search(const unordered_set<int> &initial_X)
    {
        unordered_set<int> X = initial_X;
        int flips = 0;
        while (true)
        {
            int best_v = -1;
            long long max_delta = 0;

            for (int v = 1; v <= vertices; v++)
            {
                long long sigma_X = 0, sigma_Y = 0;
                for (const auto &edge : adj[v])
                {
                    if (X.find(edge.to) != X.end())
                        sigma_X += edge.weight;
                    else
                        sigma_Y += edge.weight;
                }

                long long delta = (X.find(v) != X.end()) ? (sigma_X - sigma_Y) : (sigma_Y - sigma_X);

                if (delta > max_delta)
                {
                    max_delta = delta;
                    best_v = v;
                }
            }

            if (max_delta > 0 && best_v != -1)
            {
                if (X.find(best_v) != X.end())
                    X.erase(best_v);
                else
                    X.insert(best_v);
                flips++;
            }
            else
            {
                break;
            }
        }
        return {calculate_cut_weight(X), flips};
    }

    long long grasp(int max_iterations = 50, double alpha = 0.5)
    {
        long long best_cut = LLONG_MIN;

        for (int i = 0; i < max_iterations; ++i)
        {
            std::unordered_set<int> constructed_X = semi_greedy_heuristic(alpha);
            auto [local_opt_val, flips] = local_search(constructed_X);
            if (local_opt_val > best_cut)
            {
                best_cut = local_opt_val;
            }
        }
        return best_cut;
    }

    int get_vertices_count()
    {
        return vertices;
    }

    int get_edges_count()
    {
        return edges;
    }
};

// int main()
// {
//     string csv_filename = "2205131.csv";
//     ofstream csv_file(csv_filename);

//     if (!csv_file.is_open())
//     {
//         cerr << "Error creating CSV file!" << endl;
//         return 1;
//     }

//     csv_file << "Problem_Name,|V|,|E|,Simple_Randomized,Simple_Greedy,Semi_Greedy,"
//              << "Local_Search_Iterations,Local_Search_Avg_Value,"
//              << "GRASP_Iterations,GRASP_Best_Value,Known_Best\n";

//     vector<long long> known_best_values = {
//         12078, 12084, 12077, -1, -1, -1, -1, -1, -1, -1,    // G1 - G10
//         627, 621, 645, 3187, 3169, 3172, -1, -1, -1, -1,    // G11 - G20
//         -1, 14123, 14129, 14131, -1, -1, -1, -1, -1, -1,    // G21 - G30
//         -1, 1560, 1537, 1541, 8000, 7996, 8009, -1, -1, -1, // G31 - G40
//         -1, -1, 7027, 7022, 7020, -1, -1, 6000, 6000, 5988, // G41 - G50
//         -1, -1, -1, -1                                      // G51 - G54
//     };

//     cout << "Starting batch processing on 54 benchmark graphs..." << endl;
//     cout << "--------------------------------------------------" << endl;

//     for (int i = 1; i <= 54; ++i)
//     {
//         string filepath = "graph_GRASP/set1/g" + to_string(i) + ".rud";
//         string graph_name = "G" + to_string(i);

//         ifstream test_file(filepath);
//         if (!test_file.good())
//         {
//             cerr << "Skipping " << graph_name << ": File not found at " << filepath << endl;
//             continue;
//         }
//         test_file.close();

//         MaxCutSolver solver(filepath);

//         cout << ">>> Processing " << graph_name << " [V=" << solver.get_vertices_count()
//              << ", E=" << solver.get_edges_count() << "]..." << endl;

//         cout << "    -> Running Simple Randomized Heuristic... " << flush;
//         double randomized_avg = solver.randomized_heuristic(20);
//         cout << "Done! (Avg: " << randomized_avg << ")" << endl;

//         cout << "    -> Running Simple Greedy Heuristic... " << flush;
//         unordered_set<int> greedy_sol = solver.greedy_heuristic();
//         long long greedy_val = solver.calculate_cut_weight(greedy_sol);
//         cout << "Done! (Value: " << greedy_val << ")" << endl;

//         cout << "    -> Running Semi-Greedy Heuristic... " << flush;
//         unordered_set<int> semi_greedy_sol = solver.semi_greedy_heuristic(0.5);
//         long long semi_greedy_val = solver.calculate_cut_weight(semi_greedy_sol);
//         cout << "Done! (Value: " << semi_greedy_val << ")" << endl;

//         cout << "    -> Running Local Search on Greedy solution... " << flush;
//         auto [local_search_val, local_search_iterations] = solver.local_search(greedy_sol);
//         cout << "Done! (Flips: " << local_search_iterations << ", Value: " << local_search_val << ")" << endl;

//         int grasp_iterations = 50;
//         cout << "    -> Executing GRASP (50 iterations)... " << flush;
//         long long grasp_best_val = solver.grasp(grasp_iterations, 0.5);
//         cout << "Done! (Best: " << grasp_best_val << ")" << endl;

//         string known_best_str = "";
//         if (known_best_values[i - 1] != -1)
//         {
//             known_best_str = to_string(known_best_values[i - 1]);
//         }

//         csv_file << graph_name << ","
//                  << solver.get_vertices_count() << ","
//                  << solver.get_edges_count() << ","
//                  << randomized_avg << ","
//                  << greedy_val << ","
//                  << semi_greedy_val << ","
//                  << local_search_iterations << ","
//                  << local_search_val << ","
//                  << grasp_iterations << ","
//                  << grasp_best_val << ","
//                  << known_best_str << "\n";

//         cout << ">>> " << graph_name << " written to CSV." << endl;
//         cout << "--------------------------------------------------" << endl;
//     }

//     csv_file.close();
//     cout << "\nExecution complete! Saved all performance logs to: " << csv_filename << endl;
//     return 0;
// }

int main()
{
    string input_filename = "input.txt";
    string output_filename = "output.txt";

    ifstream test_file(input_filename);
    if (!test_file.good())
    {
        return 1;
    }
    test_file.close();

    MaxCutSolver solver(input_filename);

    double randomized_avg = solver.randomized_heuristic(20);

    unordered_set<int> greedy_sol = solver.greedy_heuristic();
    long long greedy_val = solver.calculate_cut_weight(greedy_sol);

    unordered_set<int> semi_greedy_sol = solver.semi_greedy_heuristic(0.5);
    long long semi_greedy_val = solver.calculate_cut_weight(semi_greedy_sol);

    auto [local_search_val, local_search_iterations] = solver.local_search(greedy_sol);

    int grasp_iterations = 50;
    long long grasp_best_val = solver.grasp(grasp_iterations, 0.5);

    ofstream outfile(output_filename);
    if (!outfile.is_open())
    {
        return 1;
    }

    outfile << "==================================================\n";
    outfile << "Max-Cut Solver Execution Report\n";
    outfile << "Input File: " << input_filename << "\n";
    outfile << "Vertices (|V|): " << solver.get_vertices_count() << "\n";
    outfile << "Edges (|E|): " << solver.get_edges_count() << "\n";
    outfile << "==================================================\n\n";

    outfile << "Algorithm Performance Results:\n";
    outfile << "--------------------------------------------------\n";
    outfile << "Simple Randomized (20 runs avg) : " << randomized_avg << "\n";
    outfile << "Simple Greedy Cut               : " << greedy_val << "\n";
    outfile << "Semi-Greedy Cut (alpha=0.5)     : " << semi_greedy_val << "\n";
    outfile << "Local Search Iterations (Flips) : " << local_search_iterations << "\n";
    outfile << "Local Search Final Cut          : " << local_search_val << "\n";
    outfile << "GRASP Iterations                : " << grasp_iterations << "\n";
    outfile << "GRASP Best Cut Found            : " << grasp_best_val << "\n";
    outfile << "--------------------------------------------------\n";

    outfile.close();
    return 0;
}