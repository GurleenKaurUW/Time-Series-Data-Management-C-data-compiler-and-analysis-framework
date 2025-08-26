#include <iostream>
#include <sstream>
#include <string>
#include "dataorganizer.h"    // includes hashing methods
#include "timeseriestree.h"
#include "graph.h"          // Contains Graph, GraphNode, GraphEdge, and related functions


using namespace std;

// Define the global DataOrganizer instance here.
DataOrganizer organizer;
TimeSeriesTree tree;
Graph graph;             // Graph object for relational graph (initialized via INITIALIZE)
    

int main() {
    //DataOrganizer organizer; // Create the DataOrganizer object
    string command;          // To store the command
    //TimeSeriesTree* tree = nullptr; // Pointer to the current tree
    TimeSeriesTree Tree;
     


    while (cin >> command) { // Continuously read commands
        if (command == "LOAD") {
            string filename;
            cin >> filename; // Read the filename

            organizer.LoadData(filename); // Load data from the file
            
            cout << "success" << endl;

        } else if (command == "LIST") {
            string countryName;
            cin >> countryName;
            
            Country* country = organizer.FindCountryByName(countryName);
            if (country) {
                //cout << countryName << " " << country->GetCountryCode() << " ";
                country->ListSeries(); // List all time series for the country
            } else {
                cout << "Country not found." << endl;
            }

        } else if (command == "RANGE"){
            std::string seriesCode;
            cin >> seriesCode;
            organizer.Range(seriesCode);
        } else if (command == "BUILD") {
            std::string seriesCode;
            cin >> seriesCode;
        
            // Delete the old tree if it exists
            
            
        
            // Build a new tree
            tree.buildTree(seriesCode, organizer.countries, organizer.countryCount);
            cout << "success" << endl;
        
        } else if(command == "FIND"){
            double targetMean;
            std::string operation;
            cin >> targetMean >> operation;

            if(tree.root == nullptr){
                std::cout << "failure" << std::endl;
            } else {
                tree.find(targetMean, operation);  // Call the Find function
            }
                      

        } else if (command == "DELETE"){
            std::string countryName;
            std::cin.ignore();
            std::getline(std::cin, countryName);
            if (tree.root != nullptr){
            tree.deleteCountry(countryName);
            } else {
                cout << "failure" << endl;
            }
        } else if (command == "LIMITS"){
            std::string condition;
            cin >> condition;
            if (tree.root != nullptr) {
                tree.limits(condition);
            } else {
                cout << "failure" << endl;
            }
        } else if (command == "LOOKUP") {
            std::string code;
            cin >> code;

            int steps = 0;
            int index = organizer.HashLookup(code, steps);
            if (index != -1) {
                std::cout << "index " << index << " searches " << steps << std::endl;
            } else {
                std::cout << "failure" << std::endl;
            }
        } else if (command == "REMOVE") {
            std::string code;
            cin >> code;
            
            std::string result;  // Will hold the final result message.
    
            // Look up the country by its code before removal.
            Country* c = organizer.FindCountry(code);
            if (c == nullptr) {
                result = "failure";
            } else {
                std::string countryName = c->GetCountryName();
    
                // Remove from hash table.
                bool removed = organizer.HashRemove(code);
    
                // Remove from the tree using the country name.
                if (removed && tree.root != nullptr) {
                    tree.deleteHelper(tree.root, countryName);
                }
    
                result = (removed ? "success" : "failure");
            }
    
            std::cout << result << std::endl;
        } else if (command == "INSERT") {
            std::string code, filename;
            cin >> code >> filename;
            // Insert a single country from file
            
            bool success = organizer.InsertSingleCountry(code, filename);
            
            if (success)
                std::cout << "success" << std::endl;
            else
                std::cout << "failure" << std::endl;
        } else if (command == "INITIALIZE") {
            // Build graph nodes from the DataOrganizer's hash table.
            graph.initialize(organizer);
            // The initialize() function prints "success".
        } else if (command == "UPDATE_EDGES") {
            
            string seriesCode, relation;
            double threshold;
            cin >> seriesCode >> threshold >> relation;
            // Update edges in the graph.
            graph.updateEdges(seriesCode, threshold, relation, organizer);
            // updateEdges() prints "success" or "failure".
        } else if (command == "ADJACENT") {
            // Next line has the Country_Code.
            string countryCode;
            cin >> countryCode;
            vector<string> adj = graph.adjacent(countryCode);
            // The adjacent() function prints "failure" or "none" if appropriate.
            // If there is a non-empty list, print them space-separated.
            if (!adj.empty()) {
                for (size_t i = 0; i < adj.size(); i++) {
                    cout << adj[i];
                    if (i < adj.size() - 1)
                        cout << " ";
                }
                cout << endl;
            }
        } else if (command == "PATH") {
            
            string code1, code2;
            cin >> code1 >> code2;
            bool connected = graph.path(code1, code2);
            cout << (connected ? "true" : "false") << endl;
        } else if (command == "RELATIONSHIPS") {
            
            string code1, code2;
            cin >> code1 >> code2;
            set<Relationship> rels = graph.relationships(code1, code2);
            if (rels.empty()) {
                //cout << "none" << endl;
                break;
            } else {
                // Print each relationship tuple (order does not matter)
                for (const auto& r : rels) {
                    cout << "(" << r.seriesCode << " " << r.threshold << " " << r.relation << ") ";
                }
                cout << endl;
            }
        } else if (command == "EXIT") {
            break; // Exit the loop and program
        } else {
            cout << "Invalid command." << endl;
        }
    }

    

    return 0;
}
