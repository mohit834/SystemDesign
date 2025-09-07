#include <bits/stdc++.h>
using namespace std;

// Simple Load Balancer Implementation
// Structure
// Each server will be represented as a node
// Each node will have its replicas as virtual nodes
// All the nodes will be mapped to a hash ring
// Each request will be mapped to a point on the hash ring
// The request will be served by the first server node found in a clockwise direction

class ConsistenHashRing  {
    private:
        // ring: map from 64 bit hash -> Node id
        map<uint64_t, string> hash_ring; // Hash ring mapping
        // Node to virtual nodes mapping
        unordered_map<string, vector<uint64_t>> node_to_virtuals; // Node to its virtual nodes
        size_t replicas; // Number of virtual nodes per server
        hash<string>hasher; // Hash function

        uint64_t hash_str(const string& s) const{
            return static_cast<uint64_t>(hasher(s));
        }
    
    public:
        explicit ConsistenHashRing(size_t replicas_ = 3) : replicas(replicas_) {}

        // Add a node to the hash ring
        void add_node(const string& node){
            if(node_to_virtuals.find(node) != node_to_virtuals.end()){
                // Node already exists
                cout << "Node already exists\n";
                return;
            }

            vector<uint64_t> virtuals;
            for(size_t i = 0; i < replicas; ++i){
                string virtual_node = node+"#"+to_string(i);
                uint64_t hash = hash_str(virtual_node);
                hash_ring[hash] = node;
                virtuals.push_back(hash);
            }
            node_to_virtuals[node] = move(virtuals);
        }

        // Remove a node from the hash ring and its virtual nodes
        void remove_node(const string& node){
            auto it = node_to_virtuals.find(node);
            if(it == node_to_virtuals.end()){
                // Node does not exist
                cout << "Node does not exist\n";
                return;
            }
            for(uint64_t h: it -> second){
                hash_ring.erase(h);
            }
            node_to_virtuals.erase(it);
        }

        // Return a node for the given key
        string get_node(const string& key)const {
            if(hash_ring.empty()){
                // Throw an error or something
                return "";
            }

            uint64_t hash = hash_str(key);
            auto it = hash_ring.lower_bound(hash);
            if(it == hash_ring.end()){
                it = hash_ring.begin();
            }
            return it-> second;
        }

        // Number of virtual nodes in the ring
        size_t virtual_node_count() const {
            return hash_ring.size();
        }

        // list nodes in the ring
        vector<string> list_nodes() const {
            vector<string> nodes;
            for(const auto& pair: node_to_virtuals){
                nodes.push_back(pair.first);
            }
            return nodes;
        }
};

// Test code

int main(){
    ConsistenHashRing ring(3); // 3 virtual nodes per server

    // Lets add 3 servers -> nodes in our case
    ring.add_node("NodeA");
    ring.add_node("NodeB");
    ring.add_node("NodeC");

    // Verify the nodes
    cout << "Nodes in the ring:" << endl; 
    for(const string& node: ring.list_nodes()){
        cout << node << "\n";
    }

    // Generate users
    const int NUM_USERS = 10;
    vector<string> users;
    users.reserve(NUM_USERS);
    for(int i = 1; i <= NUM_USERS; ++i){
        users.push_back("User" + to_string(i));
    }

    unordered_map<string, string> before;
    before.reserve(NUM_USERS);
    for(auto& user: users){
        before[user] = ring.get_node(user);
    }

    // Add a new Node
    cout << endl;
    cout << "Adding a new node: NodeD" << endl;
    ring.add_node("NodeD");

    // Compute the total movements
    int movements = 0;
    for(auto& user: users){
        string after = ring.get_node(user);
        if(after != before[user]){
            ++movements;
        }
    }

    cout << "Total virtual nodes in the ring: " << ring.virtual_node_count() << endl;
    cout << "Total movements after adding a new node: " << movements << " / " << NUM_USERS
            << " (" << (movements * 100.0 / NUM_USERS) << "%)" << endl;
    
    // sample lookup
    cout << "Sample mapping:" << endl;
    for(int i = 0; i < NUM_USERS; ++i){
        cout << users[i] << " -> " << ring.get_node(users[i]) << endl;
    }
    return 0;
}