#ifndef GRAPHEDGE_H
#define GRAPHEDGE_H

#include <string>
#include <set>

// Relationship struct represents a relationship tuple: (Series_Code, Threshold, Relation)
// Reference ChatGPT for coming up with the struct logic
struct Relationship {
    std::string seriesCode;  // Time series code (e.g., "AG.LND.AGRI.ZS")
    double threshold;        // A numerical threshold
    std::string relation;    // One of "greater", "less", or "equal"
    
    // Overload the less-than operator to allow use in a set.
    // This ensures unique ordering and that duplicate tuples (with all three components equal) are not stored.
    bool operator<(const Relationship& other) const {
        if (seriesCode != other.seriesCode)
            return seriesCode < other.seriesCode;
        if (threshold != other.threshold)
            return threshold < other.threshold;
        return relation < other.relation;
    }
};

// GraphEdge class represents an edge between two countries in the graph.
// It stores the two country codes and a set of unique Relationship objects.
class GraphEdge {
public:
    std::string countryCode1;                // One end of the edge.
    std::string countryCode2;                // The other end of the edge.
    std::set<Relationship> relationships;    // Unique set of relationship tuples.

    // Constructor: Initializes the edge with the given country codes.
    GraphEdge(const std::string& c1, const std::string& c2)
        : countryCode1(c1), countryCode2(c2) {}

    // Adds a new relationship to the edge if it is not already present.
    void addRelationship(const Relationship& r) {
        relationships.insert(r);
    }
};

#endif
