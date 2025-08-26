#ifndef GRAPHNODE_H
#define GRAPHNODE_H

#include <string>
#include <vector>
#include "graphedge.h"

// GraphNode represents a node in the graph corresponding to a country.
// It stores the country’s code and name, along with a list of edges (connections) to other countries.
class GraphNode {
public:
    std::string countryCode;         // Country code (e.g., "CAN")
    std::string countryName;         // Country name (e.g., "Canada")
    std::vector<GraphEdge> edges;    // List of edges from this node

    // Default constructor: required for unordered_map to default-construct GraphNode objects.
    GraphNode() : countryCode(""), countryName(""), edges() { }

    // Constructor initializes the country data.
    GraphNode(const std::string& code, const std::string& name)
        : countryCode(code), countryName(name) {}

    // Adds an edge to this node if not already present.
    void addEdge(const GraphEdge& edge) {
        // Iterate by non-const reference so that we can modify the existing edge.
        for (auto &e : edges) {
            if ((e.countryCode1 == edge.countryCode1 && e.countryCode2 == edge.countryCode2) ||
                (e.countryCode1 == edge.countryCode2 && e.countryCode2 == edge.countryCode1)) {
                // Edge exists; add the new relationship if unique.
                e.addRelationship(*edge.relationships.begin());
                return;
            }
        }
        // If no edge exists, add the new edge.
        edges.push_back(edge);
    }
    
};

#endif
