#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <unordered_map>
#include <vector>
#include <set>
#include "graphnode.h"
#include "graphedge.h"
#include "dataorganizer.h"

// The Graph class represents the relational graph for Project 5.
// It stores nodes representing countries and edges representing relationships between them.
class Graph {
public:
    // Map from country code to GraphNode.
    std::unordered_map<std::string, GraphNode> nodes;

    // Default constructor.
    Graph() {}

    // INITIALIZE command: Build the graph nodes from the DataOrganizer's countries.
    void initialize(const DataOrganizer& organizer);

    // UPDATE_EDGES command:
    // For a given series code, threshold, and relation, update edges between countries
    // that share this relationship. Returns true if at least one new relationship is added.
    bool updateEdges(const std::string& seriesCode, double threshold, const std::string& relation, const DataOrganizer& organizer);

    // ADJACENT command: Return the list of adjacent country names for a given country code.
    std::vector<std::string> adjacent(const std::string& countryCode) const;

    // PATH command: Check if there is a path between two countries.
    bool path(const std::string& code1, const std::string& code2) const;

    // RELATIONSHIPS command: If an edge exists between two countries, return all relationship tuples.
    // If no edge exists, return an empty set.
    std::set<Relationship> relationships(const std::string& code1, const std::string& code2) const;
};

#endif
