#include "dataorganizer.h"
#include "hashing.h"         // For computeW, H1, and H2.
#include <iostream>
#include <fstream>
#include <sstream>

// Constructor: Initialize with no countries.
DataOrganizer::DataOrganizer() : countryCount(0) {
    for (int i = 0; i < 512; ++i) {
        countries[i] = nullptr; // Set each pointer to nullptr.
        slotDeleted[i] = false;
    }
}

// Destructor: Free all allocated Country objects.
DataOrganizer::~DataOrganizer() {
    for (int i = 0; i < 512; ++i) {
        delete countries[i];  // Delete each country.
        countries[i] = nullptr;
        slotDeleted[i] = false;
    }
}

// LoadData: Read and load country and time series data from a file.
void DataOrganizer::LoadData(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error opening file." << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string countryName, countryCode, seriesName, seriesCode;

        // Parse details from the line.
        if (!std::getline(ss, countryName, ',')) continue;
        if (!std::getline(ss, countryCode, ',')) continue;
        if (!std::getline(ss, seriesName, ',')) continue;
        if (!std::getline(ss, seriesCode, ',')) continue;

        // Use countryCode as the key.
        Country* country = FindCountry(countryCode);
        if (!country) {
            country = new Country(countryName, countryCode);
            if (!HashInsert(country)) {
                delete country; // Avoid memory leak.
                continue;
            }
        }
         // Look for an existing time series for this series code.
         TimeSeries* existingTS = country->FindTimeSeries(seriesCode);
        
         // Build a new TimeSeries from this line.
         // (This temporary object is only used to get new data.)
         TimeSeries* newTS = new TimeSeries(seriesName, seriesCode);
         int year = 1960;
         std::string token;
         while (std::getline(ss, token, ',')) {
             try {
                 double value = std::stod(token);
                 if (value != -1) {  // Valid data.
                     newTS->add(year, value);
                 }
             } catch (...) {
                 // Ignore conversion errors.
             }
             ++year;
         }
         
         if (existingTS) {
             // Instead of ignoring, update the existing time series.
             // For each year, if newTS has a valid value, update existingTS.
             // (Assumes you add an update method to TimeSeries.)
             for (int yr = 1960; yr < 1960 + newTS->getSize(); yr++) {
                 double newValue = newTS->getValue(yr); // getValue returns -1 if missing.
                 if (newValue != -1) {
                     existingTS->update(yr, newValue);
                 }
             }
             delete newTS;
         } else {
             // If not already present, insert the new time series.
             country->InsertTimeSeries(newTS);
         }
     }
     file.close();
 }
 
// FindCountry: Return the pointer to the country with the specified name.
Country* DataOrganizer::FindCountry(const std::string& countryCode) const {
    int dummySteps = 0;
    int index = HashLookup(countryCode, dummySteps);
    if (index != -1) {
        return countries[index];
    }
    return nullptr;
}

Country* DataOrganizer::FindCountryByName(const std::string& countryName) const {
    for (int i = 0; i < 512; i++) {
        // Only consider slots that are occupied and not marked as deleted.
        if (countries[i] != nullptr && slotDeleted[i] == false) {
            if (countries[i]->GetCountryName() == countryName) {
                return countries[i];
            }
        }
    }
    return nullptr;
}

// Range: Print the minimum and maximum mean values for a given series.
void DataOrganizer::Range(const std::string& seriesCode) {
    bool foundValidData = false;
    double minMean = 1e9; // High initial value.
    double maxMean = -1e9; // Low initial value.

    for (int i = 0; i < 512; i++) {
        // Only consider slots that are currently occupied (and not marked as deleted)
        if (countries[i] != nullptr && slotDeleted[i] == false) {
            // Look for the time series with the specified code.
            TimeSeries* ts = countries[i]->FindTimeSeries(seriesCode);
            if (ts != nullptr) {
                double mean = ts->mean();
                // Assuming that a valid mean is greater than 0.
                if (mean > 0) {
                    foundValidData = true;
                    if (mean < minMean) {
                        minMean = mean;
                    }
                    if (mean > maxMean) {
                        maxMean = mean;
                    }
                }
            }
        }
    }

    if (foundValidData) {
        std::cout << minMean << " " << maxMean << std::endl;
    } else {
        std::cout << "failure" << std::endl;
    }
}

// HashLookup: returns the index if found, -1 if not found, sets 'steps' to number of probes.
int DataOrganizer::HashLookup(const std::string& countryCode, int &steps) const {
    unsigned int W = computeW(countryCode);
    int h1 = H1(W);
    int h2 = H2(W);

    steps = 0;
    for (int i = 0; i < 512; i++) {
        int index = (h1 + i * h2) % 512;
        steps++;
        // If we encounter a slot that is truly empty and never used, stop (not found).
        if (countries[index] == nullptr && slotDeleted[index] == false)
            return -1;

        // If the slot is occupied (not deleted), check if it matches.
        if (countries[index] != nullptr && slotDeleted[index] == false) {
            if (countries[index]->GetCountryCode() == countryCode)
                return index;
        }
        // If the slot is empty but marked deleted, keep probing.
    }
    return -1;
}

// HashInsert: inserts a new Country pointer if not present.
// Returns false if the country is already in the table or table is full.
bool DataOrganizer::HashInsert(Country* country) {
    if (countryCount >= 512) return false; // Table is full

    std::string code = country->GetCountryCode();
    unsigned int W = computeW(code);
    int h1 = H1(W);
    int h2 = H2(W);

    int firstDeleted = -1; // track first deleted slot

    for (int i = 0; i < 512; i++) {
        int index = (h1 + i * h2) % 512;

        // If slot is empty
        if (countries[index] == nullptr) {
            // If slot was never used, this is a stopping point
            if (!slotDeleted[index]) {
                if (firstDeleted != -1) {
                    index = firstDeleted;
                }
                countries[index] = country;
                slotDeleted[index] = false;
                countryCount++;
                return true;
            } else {
                // It's empty but was deleted; record it if we haven't yet
                if (firstDeleted == -1) {
                    firstDeleted = index;
                }
            }
        } else {
            // If slot is occupied and not deleted, check for duplicate
            if (!slotDeleted[index] && countries[index]->GetCountryCode() == code) {
                delete country;
                return false; // Already in table
            }
        }
    }
    // If we found a deleted slot, use it
    if (firstDeleted != -1) {
        countries[firstDeleted] = country;
        slotDeleted[firstDeleted] = false;
        countryCount++;
        return true;
    }
    return false;
}

// HashRemove: Marks the slot of the given country code as deleted.
// Returns true if removal was successful, false otherwise.
bool DataOrganizer::HashRemove(const std::string& countryCode) {
    int steps;
    int index = HashLookup(countryCode, steps);
    if (index == -1)
        return false;
    // Remove the country by setting the pointer to nullptr and marking the slot as deleted.
    delete countries[index];
    countries[index] = nullptr;
    slotDeleted[index] = true;
    countryCount--;

    return true;
}

bool DataOrganizer::InsertSingleCountry(const std::string& countryCode, const std::string& filename) {
    // First check if it already exists.
    int steps = 0;
    int index = HashLookup(countryCode, steps);
    if (index != -1) {
        // Already in table.
        return false;
    }
 
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
 
    bool inserted = false;
    std::string line;
    Country* newCountry = nullptr; // Will store the single country with all its time series.
 
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string cName, cCode, seriesName, seriesCode;
 
        // Parse the first four comma-separated fields.
        if (!std::getline(ss, cName, ',')) continue;
        if (!std::getline(ss, cCode, ',')) continue;
        if (!std::getline(ss, seriesName, ',')) continue;
        if (!std::getline(ss, seriesCode, ',')) continue;
 
        // Process only lines that match the desired country code.
        if (cCode != countryCode)
            continue;
 
        // On the first matching line, create a new Country object.
        if (newCountry == nullptr) {
            newCountry = new Country(cName, cCode);
        }
       
        // Build a TimeSeries from this line.
        TimeSeries* ts = new TimeSeries(seriesName, seriesCode);
        int year = 1960;
        std::string token;
        while (std::getline(ss, token, ',')) {
            try {
                double value = std::stod(token);
                if (value != -1) {
                    ts->add(year, value);
                }
            } catch (...) {
                // Ignore conversion errors.
            }
            ++year;
        }
        // Append the TimeSeries to the Country.
        newCountry->InsertTimeSeries(ts);
    }
    file.close();
 
    // If we found at least one matching line, newCountry will not be null.
    if (newCountry != nullptr) {
        if (!HashInsert(newCountry)) {
            delete newCountry;  // Avoid leak if insertion fails.
        } else {
            inserted = true;
        }
    }
   
    return inserted;
}