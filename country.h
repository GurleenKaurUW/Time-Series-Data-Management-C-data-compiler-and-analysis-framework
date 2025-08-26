#ifndef COUNTRY_H
#define COUNTRY_H

#include <iostream>
#include <string>
#include "timeseries.h" //  include TimeSeries from project 1

// Node class: a single node stores a single time series for the country in linked list
class TimeSeriesNode {
public:
	TimeSeries* series;      // pointer to a timeseries
	TimeSeriesNode* next;   // pointer to the next node that is next time series
	
	// Old constructor 
    //TimeSeriesNode(const std::string& name, const std::string& code);

    // New constructor to accept a TimeSeries*  
    TimeSeriesNode(TimeSeries* ts);
	~TimeSeriesNode();
};

// country class to store multiple time series in a linked list
class Country {
	public:
	std::string CountryName; // name of the country
	std::string CountryCode; // string to store the country code
	TimeSeriesNode* head;    // pointer to the first time series node in the linked list
	

	//constructor initializes the country with its name and code
	Country(const std::string& name, const std::string& code);

	Country(const std::string& name);
	
	// destructor cleans up memory by deleting all the time series nodes
	~Country();
	
	// inserts a new time series into the linked list
	void InsertTimeSeries(TimeSeries* ts);
	
	// finds a time series by its series code and return pointer to it
	TimeSeries* FindTimeSeries(const std::string& code) const;
	
	// deletes a time series by its series code and returns success status
	bool DeleteTimeSeries(const std::string& code);
	
	// lists all time series names and their codes for the country
	void ListSeries() const;
	
	// to load data from a file
	void LoadCountry(const std::string& countryName, const std::string& filename);
	
	// adds data to an existing time series
	bool AddData(const std::string& seriesCode, int year, double data);
	
	// function to update data in a timeseries if it exists
	bool UpdateData(const std::string& seriesCode, int year, double data);
	
	// prints time series for given series code
	void PrintSeries(const std::string& seriesCode) const;
	
	// finds the biggest time series
	std::string FindBiggestMeanSeries() const;

	std::string GetCountryName();
	std::string GetCountryCode();

	TimeSeries* GetTimeSeries(const std::string& seriesCode);

	//double GetMean();
	TimeSeries* getTimeSeriesAtIndex(int index);
};

#endif
// test
