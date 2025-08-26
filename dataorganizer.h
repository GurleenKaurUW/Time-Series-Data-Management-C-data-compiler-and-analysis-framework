#ifndef DATAORGANIZER_H
#define DATAORGANIZER_H

#include "country.h"   // Include the definition of Country so we can manage country objects.
#include <string>      // Include string support for handling filenames and country names.

// The DataOrganizer class is responsible for managing a collection of Country objects.
// It supports operations like loading data from a file, listing all countries,
// finding a country by name, and performing operations based on a series code.
class DataOrganizer {
public:
    Country* countries[512];  // Fixed-size array to store pointers to Country objects.
    int countryCount;         // Keeps track of the current number of countries loaded.
    bool slotDeleted[512];    // Parallel array: true if the slot was occupied but then deleted.

    DataOrganizer();          // Constructor: Initializes the DataOrganizer.
    ~DataOrganizer();         // Destructor: Cleans up any dynamically allocated Country objects.

    // Loads country data from the specified file.
    void LoadData(const std::string& filename);
    
    // Prints a list of all loaded countries.
    //void ListAll() const;
    
    // Finds and returns a pointer to the Country with the given name.
    Country* FindCountry(const std::string& countryCode) const;

    // Returns a pointer to the Country with the specified country name,
    // searching the entire 512-slot array.
    Country* FindCountryByName(const std::string& countryName) const;
    
    // Processes a range query based on the provided series code.
    void Range(const std::string& seriesCode);
    
    // Project 4 method: Insert a single country from a file if not in the table.
    bool InsertSingleCountry(const std::string& countryCode, const std::string& filename);

    // Hash-based lookups for direct calls from main.
    // 1. HashLookup: returns index if found, -1 otherwise, sets steps to # of probes.
    int HashLookup(const std::string& countryCode, int &steps) const;

    // 2. HashInsert: inserts a Country pointer. Returns false if already in table or full.
    bool HashInsert(Country* country);

    // 3. HashRemove: marks a country’s slot as deleted, returns true if found, false otherwise.
    bool HashRemove(const std::string& countryCode);
};


#endif
