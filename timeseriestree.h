#ifndef TIMESERIESTREE_H
#define TIMESERIESTREE_H
#include "country.h"
#include <string>



// TreeNode represents a node in the binary search tree.
// Each node holds an array of country names along with the range of mean values
// (minMean to maxMean) that the node covers. It also has pointers to its left and right children.
class TreeNode {
public:
    std::string names[512];   // Array to store country names
    int count;                // Current number of names stored in this node
    int capacity;             // Capacity of the names array
    double minMean;           // Lower bound of this node’s range
    double maxMean;           // Upper bound of this node’s range
    TreeNode* left;           // Pointer to the left child node
    TreeNode* right;          // Pointer to the right child node

    // Constructor: Initializes a TreeNode with a given range and capacity.
    TreeNode(double min, double max, int capacity);
    // Destructor: Cleans up the node.
    ~TreeNode();
};

// TimeSeriesTree implements a binary search tree for organizing countries
// based on the mean values of a specific time series.
class TimeSeriesTree {
//private:
public:
    TreeNode* root;            // Root of the tree
    std::string seriesCode;    // The series code for which this tree is built
    const double tolerance;    // Tolerance for comparing means (1E-3)

    // Recursive helper: Builds a TreeNode for the range [min, max] using an array of Country pointers.
    // The node stores only the names of the countries within the range.
    TreeNode* buildTreeRecursive(const std::string& seriesCode, double min, double max, Country* countryList[], int totalCount);

    // Recursive helper for FIND: Traverses the tree and prints names of countries whose time series mean 
    // satisfies the given condition ("less", "equal", or "greater") relative to targetMean.
    void findHelper(const std::string& seriesCode, TreeNode* node, double targetMean, const std::string& operation, bool &found) const;

    // Recursive helper for DELETE: Removes the specified country name from nodes and deletes an empty leaf node.
    bool deleteHelper(TreeNode*& node, const std::string& countryName);

    // Helper function to delete the entire tree.
    void DeleteTree(TreeNode* node);

//public:
    TimeSeriesTree();   // Constructor
    ~TimeSeriesTree();  // Destructor

    // Builds the tree for the given series code using an array of Country pointers.
    void buildTree(const std::string& seriesCode, class Country* countryList[], int countryCount);

    // FIND command: Prints the names of all countries (from the tree) whose time series mean satisfies 
    // the given condition relative to the targetMean.
    void find(double targetMean, const std::string& operation) const;

    // DELETE command: Removes the given country from the tree.
    void deleteCountry(const std::string& countryName);

    // LIMITS command: Prints the names stored in the leftmost leaf (if "lowest") or rightmost leaf (if "highest").
    void limits(const std::string& condition) const;

    
};

#endif
