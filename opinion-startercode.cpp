#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

/********************DO NOT EDIT**********************/
// Function prototype. Defined later.
void read_opinions(string filename); // reads file into opinions vector and updates total_nodes as needed
void read_edges(string filename); // reads file into edge_list, defined later
void build_adj_matrix(); // Building CSR name retained for simplicity 

int total_nodes = 0; // We keep track of the total number of nodes based on largest node id.


/****************************************************************/


// simple vector to hold each node's opinion (0 or 1)
std::vector<int> opinions;

// global adjacency matrix initialized later
std::vector<std::vector<int>> adj;

// edge list: each row contains {s, t}
std::vector<std::vector<int>> edge_list;


//  CSR (Compressed Sparse Row) 
//  Complexity : O(N + E) vs O(N²) for the matrix


std::vector<int> col;       // flat in-neighbor list
std::vector<int> row_ptr;   // size N+1, prefix sums



// Building CSR structure but the name of the function is not changed from the previous implementation
void build_adj_matrix()
{
    //count in-degree of every node
    // in_degree[t] = number of edges pointing INTO t
    vector<int> in_degree(total_nodes, 0);
    for (int i = 0; i < (int)edge_list.size(); i++)
    {
        int t = edge_list[i][1];   // destination
        in_degree[t]++;
    }

    //build row_ptr via prefix sum
    row_ptr.resize(total_nodes + 1, 0);
    for (int t = 0; t < total_nodes; t++)
        row_ptr[t + 1] = row_ptr[t] + in_degree[t];

  
    int total_edges = row_ptr[total_nodes];
    col.resize(total_edges);


    vector<int> cursor(row_ptr.begin(), row_ptr.end()); // copy of row_ptr

    for (int i = 0; i < (int)edge_list.size(); i++)
    {
        int s = edge_list[i][0];   // source 
        int t = edge_list[i][1];   // destination 
        col[cursor[t]++] = s;      // write s into t's in-neighbor slot
    }

    //free edge_list — no longer needed
    edge_list.clear();
    edge_list.shrink_to_fit();
}


double calculate_fraction_of_ones()
{
    // loop through all nodes and count how many have opinion 1
    int count = 0;
    for (int i = 0; i < total_nodes; i++)
        if (opinions[i] == 1) 
            count++;
    return (double)count / total_nodes; // divide by total_nodes to get a value between 0 and 1
}


// For a given node, find majority opinion among in-neighbors.

// iterate only over actual in-neighbors

int get_majority_friend_opinions(int node)
{
    //  If tie return 0.
    int count_one  = 0;
    int count_zero = 0;

    // in-neighbors of node live at col[ row_ptr[node].. row_ptr[node+1] )
    for (int idx = row_ptr[node]; idx < row_ptr[node + 1]; idx++)
    {
        int neighbor = col[idx];
        if (opinions[neighbor] == 1)
            count_one++;
        else
            count_zero++;
    }

    if (count_one > count_zero) return 1;
    return 0;   
}


// Calculate new opinions for all voters and return if anyone's opinion changed
bool update_opinions()
{
    // Return true if any node's opinion changed, false otherwise.

    // use a temp vector so all nodes update based on the same round of opinions
    vector<int> new_opinions(total_nodes);
    for (int i = 0; i < total_nodes; i++)
        new_opinions[i] = get_majority_friend_opinions(i);
    
    // now copy new opinions over and check if anything changed
    bool changed = false;
    for (int i = 0; i < total_nodes; i++)
    {
        if (new_opinions[i] != opinions[i]) 
            changed = true;
        opinions[i] = new_opinions[i];
    }
    return changed;
}


int main()
{
    // no preallocation; vectors grow on demand

    // Read input files
    read_opinions("opinions.txt");
    read_edges("edge_list.txt");
    build_adj_matrix();   // actually builds CSR now

    cout << "Total nodes: " << total_nodes << endl;
    // Run simulation
    int  max_iterations    = 30;
    int  iteration         = 0;
    bool opinions_changed  = true;
    // Print initial state
    cout << "Iteration " << iteration << ": fraction of 1's = "
         << calculate_fraction_of_ones() << endl;

    /// (6)  //////////////////////////////////////////////

    // keep looping until no opinion changed or we hit max iterations

    while (opinions_changed && iteration < max_iterations)
    {
        opinions_changed = update_opinions();
        iteration++;
        double fraction = calculate_fraction_of_ones();

        if (!opinions_changed || fraction == 0.0 || fraction == 1.0)
            break;

        cout << "Iteration " << iteration << ": fraction of 1's = "
             << fraction << endl;
    }

    ////////////////////////////////////////////////////////
    // Print final result

    double final_fraction = calculate_fraction_of_ones();
    cout << "Iteration " << iteration << ": fraction of 1's = "
         << final_fraction << endl;

    if      (final_fraction == 1.0) cout << "Consensus reached: all 1's" << endl;
    else if (final_fraction == 0.0) cout << "Consensus reached: all 0's" << endl;
    else cout << "No consensus reached after " << iteration << " iterations" << endl;

    return 0;
}


/*********** Functions to read files **************************/ 

// Read opinion vector from file.
void read_opinions(string filename)
{
    ifstream file(filename);
    int id, opinion;
    while (file >> id >> opinion)
    {
        opinions.push_back(opinion);
        if (id >= total_nodes) total_nodes = id + 1;
    }
    file.close();
}

// Read edge list from file and update total nodes as needed.
void read_edges(string filename)
{
    ifstream file(filename);
    int s, t;
    while (file >> s >> t)
    {
        edge_list.push_back({s, t});
        if (s >= total_nodes) total_nodes = s + 1;
        if (t >= total_nodes) total_nodes = t + 1;
    }
    file.close();
}
/********************************************************************** */
