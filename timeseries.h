#ifndef TIMESERIES_H
#define TIMESERIES_H

#include <string>

class TimeSeries {
private:
	std::string SeriesName; // Name of the series
	std::string SeriesCode; // Code of the series
	int* YearsList;         // Dynamic array for list of years
	double* Data;           // Dynamic array for data
	int ElementsNo;         // Current number of elements of array
	int Capacity;           // Current capacity of the arrays
	
	// Note we created 2 new private variables in the class to keep a track of the actual number of elements in the array and array capacity so that we can manipulate the capacity accordingly later
	
	void ResizeArray(int NewCapacity); // Helper function to resize arrays
	
public:
	TimeSeries();           // Constructor
	~TimeSeries();          // Destructor
	
	// New constructor that initializes name and code
    TimeSeries(const std::string& name, const std::string& code);
	
	// Getters for SeriesName and SeriesCode
    std::string GetSeriesName() const { return SeriesName; }
    std::string GetSeriesCode() const { return SeriesCode; }
	
	// functions from project1
	void load(const std::string& filename);
	
	// we updated add and update function to return bool value so that we can use them in our new functions
	bool add(int year, double value);
	bool update(int year, double value);
	
	double mean() const;
	bool is_monotonic()const;
	void best_fit() const;
	
	void print() const;
	
	// we needed the elemnt number for a function in project2 since it is private we need a function to access it
	int GetElementsNo() const;

	int getSize() const;
    double getValue(int year) const;


};



#endif
