#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/********************DO NOT EDIT**********************/
// Function prototype. Defined later.
void read_opinions(string filename); // reads file into opinions vector and updates total_nodes as needed
void read_edges(string filename); // reads file into edge_list, defined later
void build_adj_matrix(); // convert edge_list to adjacency matrix

int total_nodes = 0; // We keep track of the total number of nodes based on largest node id.


/****************************************************************/

/******** Create adjacency matrix and vector of opinions */
// simple vector to hold each node's opinion (0 or 1)
std::vector<int> opinions;

// global adjacency matrix initialized later
std::vector<std::vector<int>> adj;

// edge list: each row contains {s, t}
std::vector<std::vector<int>> edge_list;

void build_adj_matrix()
{
    
    // creates a total_nodes x total_nodes matrix filled with 0s
    adj.resize(total_nodes, vector<int>(total_nodes, 0));

   
    // edge_list[i][0] is s, edge_list[i][1] is t
    for(int i = 0; i < edge_list.size(); i++)
    {
        int s = edge_list[i][0];
        int t = edge_list[i][1];
        adj[s][t] = 1;             //to mark the connection
    }
}

double calculate_fraction_of_ones()
{
   
    // loop through all nodes and count how many have opinion 1
    int count = 0;
    for(int i = 0; i < total_nodes; i++)
    {
        if(opinions[i] == 1)
            count++;
    }
   
    return (double)count / total_nodes;          // divide by total_nodes to get a value between 0 and 1
}

// For a given node, count majority opinion among its neighbours. Tie -> 0.
int get_majority_friend_opinions(int node)
{
    
    // If tie, return 0.
    int count_zero = 0;
    int count_one = 0;
    // check each possible node j — if adj[j][node] == 1, j influences this node
    for(int j = 0; j < total_nodes; j++)
    {
        if(adj[j][node] == 1)  // j influences node
        {
            // tally up their opinion
            if(opinions[j] == 1)
                count_one++;
            else
                count_zero++;
        }
    }
    // return whichever opinion is more common
    if(count_one > count_zero)
        return 1;
    return 0;
}

// Calculate new opinions for all voters and return if anyone's opinion changed
bool update_opinions()
{
  
    // Return true if any node's opinion changed, false otherwise.

    // use a temp vector so all nodes update based on the same round of opinions

    vector<int> new_opinions(total_nodes);
    for(int i = 0; i < total_nodes; i++)
        new_opinions[i] = get_majority_friend_opinions(i);

    // now copy new opinions over and check if anything changed
    bool changed = false;
    for(int i = 0; i < total_nodes; i++)
    {
        if(new_opinions[i] != opinions[i])
            changed = true;
        opinions[i] = new_opinions[i];
    }
    return changed;
}

int main() {
    // no preallocation; vectors grow on demand

    // Read input files
    read_opinions("opinions.txt"); 
    read_edges("edge_list.txt");

    // convert edge list into adjacency matrix once we know total_nodes
    build_adj_matrix();
    
    cout << "Total nodes: " << total_nodes << endl;
    
    // Run simulation
    int max_iterations = 30;
    int iteration = 0;
    bool opinions_changed = true;
    
    // Print initial state
    cout << "Iteration " << iteration << ": fraction of 1's = " 
         << calculate_fraction_of_ones() << endl;
    
    /// (6)  //////////////////////////////////////////////

    // keep looping until no opinion changed or we hit max iterations
        while(opinions_changed && iteration < max_iterations)
    {
        opinions_changed = update_opinions();
        iteration++;
        double fraction = calculate_fraction_of_ones();
        if(!opinions_changed || fraction == 0.0 || fraction == 1.0)     // Stop printing inside the loop if opinions converged or consensus reached,
                                                              // let the post-loop code handle the final print
            break;
        cout << "Iteration " << iteration << ": fraction of 1's = "
            << fraction << endl;
    }
    ////////////////////////////////////////////////////////
    // Print final result
    double final_fraction = calculate_fraction_of_ones();
    cout << "Iteration " << iteration << ": fraction of 1's = " 
         << final_fraction << endl;
    
    if(final_fraction == 1.0)
        cout << "Consensus reached: all 1's" << endl;
    else if(final_fraction == 0.0)
        cout << "Consensus reached: all 0's" << endl;
    else
        cout << "No consensus reached after " << iteration << " iterations" << endl;
    
    return 0;
}


/*********** Functions to read files **************************/ 

// Read opinion vector from file.
void read_opinions(string filename)
{
    ifstream file(filename);
    int id, opinion;
    while(file >> id >> opinion)
    {
        opinions.push_back(opinion);
        if(id >= total_nodes) total_nodes = id+1;
    }
    file.close();
}

// Read edge list from file and update total nodes as needed.
void read_edges(string filename)
{
    ifstream file(filename);
    int s, t;
    
    while(file >> s >> t)
    {
        edge_list.push_back({s, t});
        if(s >= total_nodes) total_nodes = s+1;
        if(t >= total_nodes) total_nodes = t+1;
    }
    file.close();
}

/********************************************************************** */
