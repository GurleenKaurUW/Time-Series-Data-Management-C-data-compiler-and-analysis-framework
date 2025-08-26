#include "timeseries.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>


// Reference : used chatgpt to figure out how to implement the array resizing specifically for having the conditions for new capacity inside the load function and how to implement halving in the remove function 

// Default Constructor for our TimeSeries Class
TimeSeries::TimeSeries() :  SeriesName(""), SeriesCode(""), YearsList(nullptr), Data(nullptr), ElementsNo(0), Capacity(2) {
	YearsList = new int[Capacity]; // Allocate memory for year arrays
	Data = new double[Capacity]; // Allocate memory for data arrays
}
// Reference : used chatgpt to figure out the initializations, also understood that The SeriesName and SeriesCode are metadata that only become meaningful when the load function is called to load data into the time series object


// constructor that initializes name and code 
TimeSeries::TimeSeries(const std::string& name, const std::string& code)
    : SeriesName(name), SeriesCode(code), ElementsNo(0), Capacity(2) {
    YearsList = new int[Capacity];
    Data = new double[Capacity];
}

// Destructor for cleaning up dynamically allocated memory
TimeSeries::~TimeSeries() {
	delete[] YearsList;
	YearsList = nullptr;
	
	delete[] Data;
	Data = nullptr;
}

// Helper fucntion to resize the array capacity depending on the number of elements
void TimeSeries::ResizeArray(int NewCapacity){
	// ensure minimum capacity is 2
	if (NewCapacity < 2){
		NewCapacity = 2;
	}
	
	// creating new arrays with the new capacity for resizing
	int * NewYearsList = new int[NewCapacity];
	double *NewData = new double[NewCapacity];
	
	// Copy existing data to new arrays
	for (int i = 0; i< ElementsNo; i++){
		NewYearsList[i]=YearsList[i];
		NewData[i]=Data[i];
	}
	
	// delete the old array and storing the new array in the class
	delete[] YearsList;
	YearsList=NewYearsList;
	delete[] Data;
	Data=NewData;
	
	// update capacity
	Capacity=NewCapacity;
}

// load data into the timeseries object from a file


// Reference : used chatgpt to debug load function "how to parse through and discard the unnecessary info like series code name and metadata"
void TimeSeries::load(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        //std::cout << "failure" << std::endl;
        return;
    }

    // Clear existing data
    delete[] YearsList;
    delete[] Data;
    YearsList = new int[Capacity];
    Data = new double[Capacity];
    ElementsNo = 0;

    // Read the first line of the file
    std::string line;
    if (std::getline(file, line)) {
        std::istringstream iss(line);

        // Parse metadata (SeriesName and SeriesCode)
        std::getline(iss, SeriesName, ',');
        std::getline(iss, SeriesCode, ',');
        std::string temp;
        std::getline(iss, temp, ','); // Discard description
        std::getline(iss, temp, ','); // Discard additional metadata

        // Parse data values (1960–2023)
        int year = 1960;
        while (std::getline(iss, temp, ',')) {
            double value = std::stod(temp);

            if (value != -1) { // Ignore missing data
                if (ElementsNo == Capacity) {
                    ResizeArray(Capacity * 2);
                }
                YearsList[ElementsNo] = year;
                Data[ElementsNo] = value;
                ElementsNo++;
            }
            year++;
        }
    }

    file.close();

    // Final check for loaded data
    /* if (ElementsNo == 0) {
        std::cout << "failure" << std::endl;
        return;/
    } */

    std::cout << "success" << std::endl;
}



// lets try inserting in the correct order according to year
bool TimeSeries::add(int year, double value){
	// return if the pair already exists
	if ( value < 0) { // to avoid invalid data entries
		//std::cout << "failure" << std::endl;
		return false;
	}
		
	for (int i = 0; i <ElementsNo; i++){
		if (YearsList[i] == year){
			//std::cout << "failure" << std::endl;
			return false;
		}
	}
	
	if (ElementsNo == Capacity) ResizeArray(Capacity*2);
	
	// finding the correct position to insert
	int InsertPosition = 0;
	while (InsertPosition < ElementsNo && YearsList[InsertPosition] < year){
		InsertPosition++;
    }

	// shift elements to the right to make space for new entry
	for (int i = ElementsNo ; i > InsertPosition; i--){
		YearsList[i] = YearsList[i-1];
		Data[i] = Data[i-1];
	}
	
	// insert new value
	Data[InsertPosition]=value;
	YearsList[InsertPosition] = year;
	ElementsNo++;
	//std::cout << "success" << std::endl;
	return true;
}

// update the value for an existing year
bool TimeSeries::update(int year, double value){
	if ( value < 0) { // to avoid invalid data entries
		//std::cout << "failure" << std::endl;
		return false;
	}
	for (int i=0; i<ElementsNo; i++){
		if (YearsList[i] == year){ // to make sure we only update if it already exists
			Data[i]=value;
			//std::cout << "success" << std::endl;
			return true;
		}
	}
	//std::cout << "failure" << std::endl;
	return false;
}

// computing mean of all valid data points
double TimeSeries::mean() const{
	if (ElementsNo == 0 ){
		//std::cout << "failure" << std::endl;
		return 0.0;
	}
	
	double sum = 0.0;
	for (int i = 0; i< ElementsNo; i++){
		sum += Data[i];
	}
    double mean{sum/ElementsNo};
	//std::cout << "mean is " << mean << std::endl;
	return mean;
}

// check if the time series is monotonic
bool TimeSeries::is_monotonic() const {
	if (ElementsNo == 0){
		std::cout << "failure" << std::endl;
		return false;
	}
	
	bool ascending=true;
	bool descending=true;
	
	for (int i = 1; i<ElementsNo ; i++){
		if (Data[i] < Data[i-1]){
			ascending=false;
		}
		if (Data[i] > Data[i-1]){
			descending=false;
		}
	}
	if (ascending || descending){
		std::cout << "series is monotonic" << std::endl;
		return true;
	} else {
		std::cout << "series is not monotonic" << std::endl;
		return false;
	}
}

// compute the line of best fit (slope and intercept)
void TimeSeries::best_fit() const {
	// if timeseries has no valid data
	if (ElementsNo == 0){
		std::cout << "failure" << std::endl;
		return;
	}
	
	// variables for summations being used in the formula
	double sumXY{0};
	double sumX{0};
	double sumY{0};
	double sumX2{0};
	
	for ( int i = 0; i<ElementsNo; i++){
		sumXY += YearsList[i] * Data[i];
		sumX += YearsList[i];
		sumY += Data[i];
		sumX2 += YearsList[i]*YearsList[i];
	}
	
	double m = (ElementsNo*sumXY - sumX*sumY)/(ElementsNo*sumX2 - sumX*sumX);
	double b = (sumY - m*sumX)/ElementsNo;
	
	std::cout << "slope is " << m << " intercept is " << b << std::endl;
}

// print time series in (year, value) format
void TimeSeries::print() const {
	// if time series contain no valid data
	if (ElementsNo == 0){
		std::cout << "failure" << std::endl;
		return;
	}
	
	for ( int i = 0; i<ElementsNo ; i++){
		std::cout << "(" << YearsList[i] << "," << Data[i] << ")";
		if ( i != ElementsNo-1){
			std::cout << " ";
		}
	}
	std::cout << std::endl;
}

// return the element number
int TimeSeries::GetElementsNo() const{
	return ElementsNo;
}

// Returns the number of data elements (years) stored.
int TimeSeries::getSize() const {
    return ElementsNo;
}

// Returns the data value corresponding to the given year.
// If the year is not found in the YearsList, returns -1.
double TimeSeries::getValue(int year) const {
    for (int i = 0; i < ElementsNo; i++) {
        if (YearsList[i] == year) {
            return Data[i];
        }
    }
    return -1;
}
