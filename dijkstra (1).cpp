#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <limits>
#include <queue>
#include <cmath>

using namespace std;

typedef pair<string, double> label;
unordered_map<long long, unordered_map<long long, label>> graph;

struct Edge
{
    long long node1, node2;
    std::string name;
    double distance;
    bool is_bridge = false;
    bool is_tunnel = false;
    bool is_highway = false;
    std::string type_of_highway;
};

 // Heap node
struct HeapNode 
{
    long long id;
    double dist;
    long long prevNode;

    bool operator<(const HeapNode& other)const
    {
        return dist > other.dist;
    }
};

double calc_angle(long long node1, long long node2, long long node3, const unordered_map<long long, pair<double, double>>& coord)
{
    double lat1, lon1, lat2, lon2, lat3, lon3;

    if (coord.count(node1) && coord.count(node2) && coord.count(node3))
    {
        lat1 = coord[node1].first;
        lon1 = coord[node1].second;
        lat2 = coord[node2].first;
        lon2 = coord[node2].second;
        lat3 = coord[node3].first;
        lon3 = coord[node3].second;
    }

    else
    {
        return 0.0;
    }

    double dx1 = lon2 - lon1;
    double dy1 = lat2 - lat1;
    double dx2 = lon3 - lon2;
    double dy2 = lat3 - lat2;

    double ang1 = atan2(dy1, dx1);
    double ang2 = atan2(dy2, dx2);

    double diff_angle = ang2 - ang1;

    while (diff_angle < 0)
    {
        diff_angle += 2 * M_PI;
    }

    while (diff_angle >= 2 * M_PI)
    {
        diff_angle -= 2 * M_PI;
    }

    return diff_angle;
}

/*
vector<HeapNode> heap;
unordered_map<long long, int> heapIndex;

int parent(int i) { return (i - 1) / 2; }
int left(int i) { return 2 * i + 1; }
int right(int i) { return 2 * i + 2; }

void swapNodes(int i, int j) {
    swap(heap[i], heap[j]);
    heapIndex[heap[i].id] = i;
    heapIndex[heap[j].id] = j;
}

void heapifyUp(int i) {
    while (i > 0 && heap[parent(i)].dist > heap[i].dist) {
        swapNodes(i, parent(i));
        i = parent(i);
    }
}

void heapifyDown(int i) {
    int smallest = i;
    int l = left(i);
    int r = right(i);

    if (l < heap.size() && heap[l].dist < heap[smallest].dist)
        smallest = l;
    if (r < heap.size() && heap[r].dist < heap[smallest].dist)
        smallest = r;

    if (smallest != i) {
        swapNodes(i, smallest);
        heapifyDown(smallest);
    }
}

void pushHeap(HeapNode n) {
    heap.push_back(n);
    heapIndex[n.id] = heap.size() - 1;
    heapifyUp(heap.size() - 1);
}

HeapNode popHeap() {
    HeapNode top = heap[0];
    heapIndex.erase(top.id);

    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty()) {
        heapIndex[heap[0].id] = 0;
        heapifyDown(0);
    }

    return top;
}

void decreaseKey(long long id, double newDist) {
    int i = heapIndex[id];
    if (heap[i].dist > newDist) {
        heap[i].dist = newDist;
        heapifyUp(i);
    }
}

bool inHeap(long long id) {
    return heapIndex.find(id) != heapIndex.end();
}
*/

void printDistances(const unordered_map<long long, double>& distance) 
{
    cout << "Current distances:\n";
    for (const auto& [node, dist] : distance) 
    {
        cout << "  HeapNode " << node << ": ";
        if (dist == numeric_limits<double>::infinity())
            cout << "INF";
        else
            cout << dist;
        cout << endl;
    }
    cout << "----------------------------\n";
}


void dijkstra(long long start, long long ending, unordered_map<long long, unordered_map<long long, Edge>>& graph, bool avoid_left, bool choose_highways, unordered_map<long long, pair<double, double>>& coord) 
{
    priority_queue<HeapNode> priorque;
    unordered_map<long long, double> distance;
    unordered_map<long long, long long> previous;
    bool reached_dest = false;

    for (auto& node : graph)
    {
        distance[node.first] = numeric_limits<double>::infinity();
        for (auto n:node.second)
            distance[n.first]= numeric_limits<double>::infinity();
        
    }

    distance[start]=0;

    priorque.push({start, 0, -1});

    const double tunnel_bridge_penalty = 3.0;
    const double preferring_highways = 0.6;
    const double left_penalty = 5.0;

    while (!priorque.empty() && !reached_dest) 
    {
        HeapNode current = priorque.top();
        priorque.pop();
        long long u = current.id;
        double ds = current.dist;

        if (!(ds > distance[u]))
        {
            if (u == ending && !reached_dest)
            {
                reached_dest = true;
                cout << "The total distance is: " << ds << " meters\n";
                cout << "Path: ";
                vector<long long> path;
                long long curr = u;
                while (curr != -1)
                {
                    path.push_back(curr);
                    if (previous.find(curr) != previous.end())
                    {
                        curr = previous[curr];
                    }

                    else
                    {
                        curr = -1;
                    }
                }

                for (int i = path.size() - 1; i >= 0; i--)
                {
                    cout << path[i];
                    if (i != 0) cout << " -> ";
                }
                cout << endl;
                break;
            }
        }

        /*
        cout << "Visiting node " << u << " (distance = " << current.dist << ")\n";
        printDistances(distance);
        */

        if(graph.count(u))
        {
            for (auto& neighbor : graph[u]) 
            {
                long long v = neighbor.first;
                Edge edge = neighbor.second;
                double weight = edge.distance;

                if (edge.is_bridge || edge.is_tunnel)
                {
                    weight *= tunnel_bridge_penalty;
                }

                if (choose_highways && edge.is_highway)
                {
                    if (edge.highway_type == "trunk" || edge.highway_type == "primary")
                    {
                        weight *= 0.8;
                    }

                    else if (edge.highway_type == "motorway")
                    {
                        weight *= 0.7;
                    }

                    else if (edge.highway_type == "secondary" || edge.highway_type == "tertiary")
                    {
                        weight *= 0.9;
                    }

                    else
                    {
                        weight *= 0.5;
                    }
                }
                if (avoid_left && current.prevNode != -1)
                {
                    double angle = calc_angle(current.prevNode, u, v, coord);
                    {
                        if(angle > M_PI / 4.0 && angle < 3 * M_PI / 4.0)
                        {
                            weight += left_penalty;
                        }
                    }
                }

                double new_ds = ds + weight;
                if (new_ds < distance[v]) 
                {
                    distance[v] = new_ds;
                    previous[v] = u;
                    priorque.push({v, new_ds, u});
                }
            }
        }
    }

    
    if (!reached_dest)
    {
        cout << "\nEnding node " << ending << " is not obtainable from node " << start << ".\n";
    }

    /*
    cout << "\nFinal shortest distances from node " << start << ":\n";
    for (const auto& [node, dist] : distance) 
    {
        cout << "HeapNode " << node << ": ";
        if (dist == numeric_limits<double>::infinity()) cout << "unreachable";
        else cout << dist;
        cout << endl;
    }
    */
}


int main() 
{
    unordered_map<long long, unordered_map<long long, Edge>> road_net;
    unordered_map<long long, pair<double, double>> coord;

    road_net[1][2] = {1, 2, "road", 4.5, false, false, false, ""};
    road_net[1][3] = {1, 3, "bridge", 2.0, true, false, false, "main"};
    road_net[2][3] = {2, 3, "tunnel", 1.0, false, true, false, "main"};
    road_net[2][4] = {2, 4, "highway", 5.0, false, false, true, "main"};
    road_net[3][4] = {3, 4, "street", 8.0, false, false, false, ""};
    road_net[3][5] = {3, 5, "alley", 10.0, false, false, false, ""};
    road_net[4][5] = {4, 5, "path", 2.0, false, false, false, ""};

    coord[1] = {0.0, 0.0};
    coord[2] = {1.0, 0.0};
    coord[3] = {0.0, 1.0};
    coord[4] = {1.0, 1.0};
    coord[5] = {2.0, 2.0};


    dijkstra(1, 5, road_net, true, true, coord);

    return 0;
}