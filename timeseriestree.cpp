#include "timeseriestree.h"
#include "country.h"
#include "timeseries.h"
#include "dataorganizer.h"  // For DataOrganizer::FindCountryByName
#include <iostream>
#include <cmath>

//  we initialize the overall range based on the first country's data.

extern DataOrganizer organizer; // Global DataOrganizer instance


// TreeNode Implementation

TreeNode::TreeNode(double min, double max, int capacity)
    : count(0), capacity(capacity), minMean(min), maxMean(max), left(nullptr), right(nullptr)
{
    for (int i = 0; i < 512 ; i++){
    names[i] = "";
    }
}

TreeNode::~TreeNode() {
        
}

// TimeSeriesTree Implementation

TimeSeriesTree::TimeSeriesTree()
    : root(nullptr), tolerance(1e-3)
{
}

TimeSeriesTree::~TimeSeriesTree() {
    DeleteTree(root);
}

void TimeSeriesTree::DeleteTree(TreeNode* node) {
    if (node == nullptr) return;
    DeleteTree(node->left);
    DeleteTree(node->right);
    delete node;  // This calls TreeNode's destructor
    node = nullptr;
}
// buildTree:
// Computes the overall valid range for the given series (using 0 for missing/invalid data)
// and then builds the tree recursively from the provided array of Country pointers.
void TimeSeriesTree::buildTree(const std::string& seriesCodeParam, Country* countryList[], int countryCount) {
    // Build a contiguous list of valid countries from the 512-slot array.
    Country* validCountries[512];
    int validCount = 0;
    for (int i = 0; i < 512 && validCount < 512; i++) {
        if (countryList[i] != nullptr) {
            validCountries[validCount++] = countryList[i];
        }
    }
    
    // If no valid countries, set root to nullptr and return.
    if (validCount == 0) {
        root = nullptr;
        return;
    }

    seriesCode = seriesCodeParam;
    
    // Compute overall range using the first valid time series value.
    double firstMean = -1.0;
    int idx = 0;
    while (idx < validCount && firstMean < 0) {
        if (validCountries[idx]->GetTimeSeries(seriesCode) != nullptr) {
            firstMean = validCountries[idx]->GetTimeSeries(seriesCode)->mean();
            if (firstMean < 0)
                firstMean = 0;
        }
        idx++;
    }

    if (firstMean < 0) { // no valid time series data found
        root = nullptr;
        return;
    }
    double minVal = firstMean;
    double maxVal = firstMean;
    
    // Compute the range over all countries.
    for (int i = 0; i < validCount; i++) {
        double mean = 0.0;
        if (validCountries[i]->GetTimeSeries(seriesCode) != nullptr)
            mean = validCountries[i]->GetTimeSeries(seriesCode)->mean();
        if (mean < 0)
            mean = 0;
        if (mean < minVal)
            minVal = mean;
        if (mean > maxVal)
            maxVal = mean;
    }

    // Delete the existing tree before building a new one.
    DeleteTree(root);

    root = buildTreeRecursive(seriesCode, minVal, maxVal, validCountries, validCount);
}

// buildTreeRecursive:
// Creates a new TreeNode for the range [min, max] and stores (only) the names of the countries
// (obtained via GetCountryName()) whose mean falls within that range.
// Then partitions the Country pointers into two groups using mid = (min+max)/2 and recurses.
// Reference : used chatgpt to reduce the runtime of my recursive calls for building the tree
TreeNode* TimeSeriesTree::buildTreeRecursive(const std::string& seriesCode, double min, double max, Country* countryList[], int totalCount) {
    // If there are no countries, return nullptr.
    if (totalCount <= 0) {
        return nullptr;
    }

    // Create a new node with the given range.
    TreeNode* node = new TreeNode(min, max, totalCount);
    //int index = 0;
    
    // For each country in the entire list, if its mean (using 0 for invalid) lies within [min, max], include it.
    for (int i = 0; i < totalCount; i++) {
        double mean = 0.0;
        if (countryList[i]->GetTimeSeries(seriesCode) != nullptr){
            mean = countryList[i]->GetTimeSeries(seriesCode)->mean();
        if (mean < 0)
            mean = 0;
        if (mean >= min && mean <= max) {
            if (node->count < 512) { // prevent overflow
            node->names[node->count++] = countryList[i]->GetCountryName();
            }
        }
        }
    }
    //node->count = index;
    
    // **Changed Base-Case Condition:**
    // If there's only one country in this subset, or if the range is too narrow,
    // return this node. (This fixes the single-country issue.)
    if (totalCount == 1 || node->count <= 1 || (max - min) < tolerance) {
        return node;
    }
    
    // Compute the midpoint and recursively build the left and right children.
    double mid = (min + max) / 2.0;
    //node->left = buildTreeRecursive(seriesCode, min, mid, countryList, totalCount);
    //node->right = buildTreeRecursive(seriesCode, mid, max, countryList, totalCount);
    
    // Partition the current array into left and right subsets.
    Country** leftList = new Country*[totalCount];
    Country** rightList = new Country*[totalCount];
    int leftCount = 0;
    int rightCount = 0;
    for (int i = 0; i < totalCount; i++) {
        double mean = 0.0;
        if (countryList[i]->GetTimeSeries(seriesCode) != nullptr) {
            mean = countryList[i]->GetTimeSeries(seriesCode)->mean();
        if (mean < 0)
            mean = 0;
            if (mean < mid) {
                if (leftCount < totalCount) {
                    leftList[leftCount++] = countryList[i];
                }
            } else {
                if (rightCount < totalCount) {
                    rightList[rightCount++] = countryList[i];
                }
            }
        }
    }
    
    node->left = (leftCount > 0) ? buildTreeRecursive(seriesCode, min, mid, leftList, leftCount) : nullptr;
    node->right = (rightCount > 0) ? buildTreeRecursive(seriesCode, mid, max, rightList, rightCount) : nullptr;
    
    delete[] leftList;
    delete[] rightList;

    return node;
}


// find:
// Traverses the tree and prints (space‐separated) the names of all countries (from the tree)
// whose time series mean satisfies the given condition ("less", "equal", or "greater")
// relative to targetMean.
void TimeSeriesTree::find(double targetMean, const std::string& operation) const {
    if (root == nullptr) {
        std::cout << "failure";
        return;
    }
    bool found = false;
    findHelper(seriesCode, root, targetMean, operation, found);
    std::cout << std::endl;
}

void TimeSeriesTree::findHelper(const std::string& seriesCode, TreeNode* node, double targetMean, const std::string& operation, bool &found) const {
    if (node == nullptr)
        return;
    for (int i = 0; i < node->count; i++) {
        // Look up the Country object from DataOrganizer using the stored name.
        Country* c = organizer.FindCountryByName(node->names[i]);
        double mean = 0.0;
        if (c != nullptr && c->GetTimeSeries(seriesCode) != nullptr)
            mean = c->GetTimeSeries(seriesCode)->mean();
        if (mean < 0)
            mean = 0;
        bool satisfies = false;
        if (operation == "less" && mean < targetMean)
            satisfies = true;
        else if (operation == "equal" && std::fabs(mean - targetMean) <= tolerance)
            satisfies = true;
        else if (operation == "greater" && mean > targetMean)
            satisfies = true;
        if (satisfies) {
            if (found)
                std::cout << " ";
            std::cout << node->names[i];
            found = true;
        }
    }
    //findHelper(seriesCode, node->left, targetMean, operation, found);
    //findHelper(seriesCode, node->right, targetMean, operation, found);
}



// deleteCountry:
// Removes the given country name from every node in the tree.
// If a leaf node becomes empty (no names remain), it is deleted.
void TimeSeriesTree::deleteCountry(const std::string& countryName) {
    if (root == nullptr) {
        std::cout << "failure" << std::endl;
        return;
    }
    bool result = deleteHelper(root, countryName);
    if (result)
        std::cout << "success" << std::endl;
    else
        std::cout << "failure" << std::endl;
}

// Reference : used chatgpt to fix memory issues in delete function
bool TimeSeriesTree::deleteHelper(TreeNode*& node, const std::string& countryName) {
    if (node == nullptr)
        return false;
    bool found = false;
    // Remove all occurrences of countryName from node->names by shifting elements left.
    for (int i = 0; i < node->count; i++) {
        if (node->names[i] == countryName) {
            for (int j = i; j < node->count - 1; j++) {
                node->names[j] = node->names[j + 1];
            }
            node->count--;
            i--; // re-check new element at this position.
            found = true;
        }
    }
    bool leftFound = deleteHelper(node->left, countryName);
    bool rightFound = deleteHelper(node->right, countryName);
    found = found || leftFound || rightFound;
    // If this is a leaf and its names array is empty, delete the node.
    if (node->left == nullptr && node->right == nullptr && node->count == 0) {
        delete node;
        node = nullptr;
    }
    return found;
}

// limits:
// For "lowest", traverse to the leftmost leaf; for "highest", traverse to the rightmost leaf.
// Then print (space‐separated) the names stored in that leaf.
void TimeSeriesTree::limits(const std::string& condition) const {
    if (root == nullptr) {
        std::cout << "failure" << std::endl;
        return;
    }
    TreeNode* current = root;
    if (condition == "lowest") {
        while (current->left != nullptr)
            current = current->left;
    } else if (condition == "highest") {
        while (current->right != nullptr)
            current = current->right;
    } else {
        std::cout << "failure" << std::endl;
        return;
    }
    for (int i = 0; i < current->count; i++) {
        std::cout << current->names[i];
        if (i < current->count - 1)
            std::cout << " ";
    }
    std::cout << std::endl;
}
