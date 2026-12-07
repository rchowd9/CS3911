#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <unordered_map>
#include "bmp.hpp"
#include "tinyxml2.h"
#include <cmath>
#include <queue>

using namespace tinyxml2;
using namespace std;

struct Edge
{
    long long node1, node2;
    std::string name;
    double distance;
    bool is_bridge = false;
    bool is_tunnel = false;
    bool is_highway = false;
    std::string highway_type;


};


bool avoid_left = false;
bool choose_highways = true;


struct Node
{
    double lat, lon;
};


struct Way
{
    std::vector<long long> node_refs;
    bool is_highway = false;
    bool is_tunnel = false;
    bool is_bridge = false;
    std::string name; // To store the road name if available
};

std::map<long long, Node> nodes;
std::vector<Way> ways;
std::unordered_map<long long, std::unordered_map<long long, Edge>> graph;  // Adjacency list

double min_lat = 1e9, max_lat = -1e9;
double min_lon = 1e9, max_lon = -1e9;


double haversine(double lat1, double lon1, double lat2, double lon2)
{
    const double radius = 6371e3;
    const double pi = 3.14159;


    double lat1_radian = lat1 * pi / 180.0;
    double lon1_radian = lon1 * pi / 180.0;
    double lat2_radian = lat2 * pi / 180.0;
    double lon2_radian = lon2 * pi / 180.0;


    double diffLat = lat2_radian - lat1_radian;
    double diffLon = lon2_radian - lon1_radian;


    double a = sin(diffLat / 2) * sin(diffLat / 2) + cos(lat1_radian) * cos(lat2_radian) * sin(diffLon / 2) * sin(diffLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));


    double dist = radius * c;
    return dist;


}

bool is_left_turn(double angle)
{
    return angle > M_PI / 4.0 && angle < 3 * M_PI / 4.0;
}


double calc_angle(double lat1, double lon1, double lat2, double lon2, double lat3, double lon3)
{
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


void parse_osm(const char* filename)
{
    XMLDocument doc;
    if (doc.LoadFile(filename) != XML_SUCCESS)
        throw std::runtime_error("Failed to read OSM file");


    XMLElement* root = doc.RootElement();
    for (XMLElement* elem = root->FirstChildElement(); elem; elem = elem->NextSiblingElement())
    {
        std::string tagName = elem->Name();
        if (tagName == "node")
        {
            long long id = std::stoll(elem->Attribute("id"));
            double lat = std::stod(elem->Attribute("lat"));
            double lon = std::stod(elem->Attribute("lon"));
            nodes[id] = {lat, lon};
            min_lat = std::min(min_lat, lat);
            max_lat = std::max(max_lat, lat);
            min_lon = std::min(min_lon, lon);
            max_lon = std::max(max_lon, lon);
        }


        else if (tagName == "way")
        {
            Way way;
            std::string way_name;
            bool is_hw = false;
            for (XMLElement* child = elem->FirstChildElement(); child; child = child->NextSiblingElement())
            {
                std::string childName = child->Name();
                if (childName == "nd")
                {
                    long long ref = std::stoll(child->Attribute("ref"));
                    way.node_refs.push_back(ref);
                }


                else if (childName == "tag")
                {
                    const char* k = child->Attribute("k");
                    const char* v = child->Attribute("v");
                    if (k && std::string(k) == "highway")
                    {
                        way.is_highway = true;
                        is_hw = true;
                    }

                    else if (k && std::string(k) == "bridge" && v && std::string(v) == "yes")
                    {
                        way.is_bridge = true;
                    }

                    else if (k && std::string(k) == "tunnel" && v && std::string(v) == "yes")
                    {
                        way.is_tunnel = true;
                        std:: cout << "A tunnel path has been found!" << std::endl;
                    }

                    else if (k && std::string(k) == "name" && v)
                    {
                        way_name = std::string(v);
                        way.name = way_name;
                    }
                }
            }
            way.is_highway = is_hw;
            ways.push_back(way);


            // Add edges to the graph (undirected)
            for (size_t i = 1; i < way.node_refs.size(); ++i)
            {
                long long node1 = way.node_refs[i - 1];
                long long node2 = way.node_refs[i];
                if (nodes.count(node1) && nodes.count(node2))
                {
                    double dis = haversine(nodes[node1].lat, nodes[node1].lon, nodes[node2].lat, nodes[node2].lon);


                    if (way.is_bridge || way.is_tunnel)
                    {
                        dis *= 3.0;
                    }


                    Edge edge;
                    edge.node1 = node1;
                    edge.node2 = node2;
                    edge.name = way.name;
                    edge.distance = dis;
                    edge.is_bridge = way.is_bridge;
                    edge.is_tunnel = way.is_tunnel;
                    edge.is_highway = way.is_highway;




                    graph[node1][node2] = edge;
                    graph[node2][node1] = edge;  // Since roads are usually bidirectional
                }
            }
        }
    }
}


int scale(double value, double minv, double maxv, int size)
{
    return static_cast<int>((value - minv) / (maxv - minv) * (size - 1));
}


void print_graph()
{
    for (const auto& node_pairs : graph)
    {
        long long id_of_node = node_pairs.first;
        if (nodes.count(id_of_node))
        {
            std::cout << "Node " << id_of_node << " (" << nodes[id_of_node].lat << ", " << nodes[id_of_node].lon << ")\n";
            for (const auto& edge_pairs : node_pairs.second)
            {
                long long id_of_neighbor = edge_pairs.first;
                const Edge& edge_id = edge_pairs.second;


                std::string name_of_road;


                if (edge_id.name.empty())
                {
                    name_of_road = "(road has no name)";
                }


                else
                {
                    name_of_road = edge_id.name;
                }


                std::string aspects;


                if (edge_id.is_bridge)
                {
                    aspects += " [Bridge]";
                }


                if (edge_id.is_tunnel)
                {
                    aspects += " [Tunnel]";
                    std::cout << "This is a tunnel path!" << std::endl;
                }


                if (edge_id.is_highway)
                {
                    aspects += " [Highway]";
                }


                std::cout << " -> " << id_of_neighbor
                          << " (Road: " << name_of_road
                          << ", Distance: " << edge_id.distance << " meters"
                          << aspects << ")\n";
            }
        }
    }
}


struct HeapNode
{
    long long id;
    double dist;
    long long prevNode;


    bool operator>(const HeapNode& other)const
    {
        return dist > other.dist;
    }
};




void dijkstra(long long start, long long ending, unordered_map<long long, unordered_map<long long, Edge>>& graph, bool avoid_left, bool choose_highways, unordered_map<long long, pair<double, double>>& coord)
{


}


int main(int argc, char* argv[])
{
    if (argc < 5)
    {
        std::cerr << "Usage: " << argv[0] << " <input.osm> <starting_node> <ending_node> [--discourage-left]\n";
        return 1;
    }


    const char* input_file = argv[1];
    long long starting_node = std::stoll(argv[2]);
    long long ending_node = std::stoll(argv[3]);
    bool avoid_left = false;
    bool choose_highways = true;


    for (int i = 4; i < argc; ++i)
    {
        if (std::string(argv[i]) == "--discourage-left")
        {
            avoid_left = true;
        }
    }

    unordered_map<long long, pair<double, double>> coord;


    coord[1] = {34.0522, -118.2437};
    coord[2] = {42.3314, 83.04575};


    parse_osm(input_file);
    dijkstra(starting_node, ending_node, graph, avoid_left, choose_highways, coord);


    // Print the graph with edge labels
    print_graph();


    return 0;
}


