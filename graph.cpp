#include "graph.h"
#include <queue>
#include <iostream>
#include <cmath>

// INITIALIZE: Create graph nodes for every country in the DataOrganizer.
// This command builds a totally disconnected graph of nodes (countries) with no edges.
void Graph::initialize(const DataOrganizer& organizer) {
    // Clear existing nodes.
    nodes.clear();

    // Iterate through the entire hash table in DataOrganizer.
    for (int i = 0; i < 512; i++) {
        if (organizer.countries[i] != nullptr && !organizer.slotDeleted[i]) {
            // Insert the node into the graph, using the country code as key.
            std::string code = organizer.countries[i]->GetCountryCode();
            std::string name = organizer.countries[i]->GetCountryName();
            nodes[code] = GraphNode(code, name);
        }
    }
    std::cout << "success" << std::endl;
}

// UPDATE_EDGES: For the given series code, threshold, and relation, update edges between
// all pairs of countries that satisfy the relationship condition on their time series mean.
// Returns true if at least one new relationship is added.
// Reference used ChatGPT to fix errors in the updating logic
bool Graph::updateEdges(const std::string& seriesCode, double threshold, const std::string& relation, const DataOrganizer& organizer) {
    bool added = false;
    // Create a relationship tuple.
    Relationship rel = { seriesCode, threshold, relation };

    // Iterate over all pairs of nodes.
    for (auto it1 = nodes.begin(); it1 != nodes.end(); ++it1) {
        for (auto it2 = std::next(it1); it2 != nodes.end(); ++it2) {
            // Get countries.
            Country* c1 = organizer.FindCountryByName(it1->second.countryName);
            Country* c2 = organizer.FindCountryByName(it2->second.countryName);
            if (c1 && c2 && c1->GetTimeSeries(seriesCode) && c2->GetTimeSeries(seriesCode)) {
                double mean1 = c1->GetTimeSeries(seriesCode)->mean();
                double mean2 = c2->GetTimeSeries(seriesCode)->mean();
                if (mean1 < 0) mean1 = 0;
                if (mean2 < 0) mean2 = 0;

                bool conditionHolds = false;
                if (relation == "greater" && mean1 > threshold && mean2 > threshold)
                    conditionHolds = true;
                else if (relation == "less" && mean1 < threshold && mean2 < threshold)
                    conditionHolds = true;
                else if (relation == "equal" && std::fabs(mean1 - threshold) <= 1e-3 && std::fabs(mean2 - threshold) <= 1e-3)
                    conditionHolds = true;

                if (conditionHolds) {
                    // Check if an edge already exists between these two nodes.
                    bool edgeExists = false;
                    // For simplicity, we check both nodes' edge lists.
                    for (auto &edge : it1->second.edges) {
                        if ((edge.countryCode1 == it1->second.countryCode && edge.countryCode2 == it2->second.countryCode) ||
                            (edge.countryCode1 == it2->second.countryCode && edge.countryCode2 == it1->second.countryCode)) {
                            // Add the relationship if not already present.
                            size_t oldSize = edge.relationships.size();
                            edge.addRelationship(rel);
                            if (edge.relationships.size() > oldSize)
                                added = true;
                            edgeExists = true;
                            break;
                        }
                    }
                    // If no edge exists, create a new edge.
                    if (!edgeExists) {
                        GraphEdge newEdge(it1->second.countryCode, it2->second.countryCode);
                        newEdge.addRelationship(rel);
                        // Add edge to both nodes' edge lists.
                        it1->second.edges.push_back(newEdge);
                        it2->second.edges.push_back(newEdge);
                        added = true;
                    }
                }
            }
        }
    }
    std::cout << (added ? "success" : "failure") << std::endl;
    return added;
}

// ADJACENT: Returns a list of adjacent country names for a given country code.
std::vector<std::string> Graph::adjacent(const std::string& countryCode) const {
    std::vector<std::string> result;
    auto it = nodes.find(countryCode);
    if (it == nodes.end()) {
        std::cout << "failure" << std::endl;
        return result;
    }
    // Iterate over the edges of the node.
    for (const auto &edge : it->second.edges) {
        if (edge.countryCode1 == countryCode && edge.countryCode2 != countryCode)
            result.push_back(nodes.at(edge.countryCode2).countryName);
        else if (edge.countryCode2 == countryCode && edge.countryCode1 != countryCode)
            result.push_back(nodes.at(edge.countryCode1).countryName);
    }
    if (result.empty()) {
        std::cout << "none" << std::endl;
    }
    return result;
}

// PATH: Determines if there is a path between two countries using BFS.
bool Graph::path(const std::string& code1, const std::string& code2) const {
    if (nodes.find(code1) == nodes.end() || nodes.find(code2) == nodes.end()) {
        return false;
    }
    std::unordered_map<std::string, bool> visited;
    std::queue<std::string> q;
    q.push(code1);
    visited[code1] = true;
    
    while (!q.empty()) {
        std::string curr = q.front();
        q.pop();
        if (curr == code2) return true;
        // For each adjacent country.
        auto it = nodes.find(curr);
        if (it != nodes.end()) {
            for (const auto &edge : it->second.edges) {
                std::string neighbor = (edge.countryCode1 == curr) ? edge.countryCode2 : edge.countryCode1;
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
    }
    return false;
}

// RELATIONSHIPS: If an edge exists between two countries, return all relationship tuples.
std::set<Relationship> Graph::relationships(const std::string& code1, const std::string& code2) const {
    std::set<Relationship> result;
    auto it1 = nodes.find(code1);
    if (it1 == nodes.end()) {
        std::cout << "failure" << std::endl;
        return result;
    }
    // Check the edges in node1 for an edge connecting to code2.
    for (const auto &edge : it1->second.edges) {
        if ((edge.countryCode1 == code1 && edge.countryCode2 == code2) ||
            (edge.countryCode1 == code2 && edge.countryCode2 == code1)) {
            result = edge.relationships;
            break;
        }
    }
    if (result.empty()) std::cout << "none" << std::endl;
    return result;
}
