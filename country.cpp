#include "country.h"
#include "timeseries.h"
#include <fstream>
#include <sstream>

// constructor for TimeSeriesNode initializes a node with a new timeseries and sets next to nullptr
//TimeSeriesNode::TimeSeriesNode(const std::string& name, const std::string& code) : series(name, code), next(nullptr) {}

// new constructor to accept timeseries
TimeSeriesNode::TimeSeriesNode(TimeSeries* ts) : series(ts), next(nullptr) {}

// Destructor ensures that TimeSeries is deleted properly
TimeSeriesNode::~TimeSeriesNode() {
    delete series;
    series = nullptr;  // Prevent dangling pointer
    next = nullptr;    // Ensure next is also null
}

// constructor intializes country name and code. sets head to nullptr
Country::Country(const std::string& name, const std::string& code) : CountryName(name), CountryCode(code), head(nullptr) {}

Country::Country(const std::string& name) : CountryName(name) { }


// destructor deletes all time series nodes to free memory
Country::~Country() {
	TimeSeriesNode* current = head;
	// loop runs until current is not nullptr
	while (current) {
		TimeSeriesNode* temp = current;
		current = current->next;
		delete temp;
	}
	head = nullptr; // ensure head is also set to nullptr after deletion
}

// inserts a new time series into the linked list
void Country::InsertTimeSeries(TimeSeries* ts) {
    TimeSeriesNode* NewNode = new TimeSeriesNode(ts);  // Pass TimeSeries* to node

    if (head == nullptr) {
        head = NewNode;  // If list is empty, new node becomes head
    } else {
        TimeSeriesNode* temp = head;
        while (temp->next) {
            temp = temp->next;  // Traverse to the last node
        }
        temp->next = NewNode;
    }
	
}


// deleting a time series based on its series code
bool Country::DeleteTimeSeries(const std::string& code) {
	// if the list is empty that is nothing to delete
	if ( head == nullptr) {
		return false;
	} 
	 // if the first node is the only one to delete
	 if (head->series->GetSeriesCode() == code) {
		 TimeSeriesNode* temp = head;
		 head = head->next; // move head to the next node
		 delete temp; // free memory
		 temp = nullptr; // prevent dangling pointer
		 return true;
	 }
	 
	 // searching for node in the list 
	 TimeSeriesNode* current = head;
	 TimeSeriesNode* previous = nullptr;
	 while (current && current->series->GetSeriesCode() != code) {
		 previous = current; // store previous node
		 current = current->next; // move forward
	 }
	 
	 // if we reach the end and node wasnt found 
	 if (current == nullptr) {
		 return false;
	 }
	 
	 // remove the node by linking previous to next
	 previous->next = current->next;
	 delete current; // free memory
	 current = nullptr; // prevent dangling
	 return true; // successfully deleted
}
		
// finding a time series based on its series code
TimeSeries* Country::FindTimeSeries(const std::string& code) const {
	TimeSeriesNode* current = head; // start from the first node
	// traverse the linked list
	while (current) {
		// debug
		//std::cout << "Checking series: " << current->series.GetSeriesCode() << std::endl;
		if (current->series->GetSeriesCode() == code) {
			return current->series; // return the address of the found timeseries object
		}
		current=current->next; // move to the next node
	}
	// debug
	//std::cout << "Series not found: " << code << std::endl;
	return nullptr; // if not found
}
	
// prints all the timeseries stored for a country
void Country::ListSeries() const {
    //if (!head) {  // If there are no time series, just print the country details
        //std::cout << "Country found, but no time series!" << std::endl;
		//std::cout << CountryName << " " << CountryCode << std::endl;
        //return;
    //}
    // debug
    //std::cout << "Listing series for " << CountryName << " (" << CountryCode << ")" << std::endl;
	
	// Print country name and code first
    std::cout << CountryName << " " << CountryCode;

    // Traverse linked list to print series names
    TimeSeriesNode* current = head;
    while (current) {
        std::cout << " " << current->series->GetSeriesName(); // Ensure space before each name
        current = current->next;
    }

    std::cout << std::endl; // Move to next line after printing all series names
}
	
//chatgpt for fixing parsing logic : my load is reading values as series code , fix parsing of series name and series code
// Function to load country data from dataset

void Country::LoadCountry(const std::string& countryName, const std::string& filename) {
    std::ifstream file(filename); // Open dataset
    if (!file) {
        //std::cout << "failure" << std::endl;
        return;
    }

    std::string line;
    bool found = false;  // Track if the country was found

    // Clear any previous data in the linked list before loading new data
    while (head) {
        TimeSeriesNode* temp = head;
        head = head->next;
        delete temp;
    }
    head = nullptr;

    // Reset country details
    CountryName = "";
    CountryCode = "";

    //std::cout << "Loading country: " << countryName << std::endl; // Debug Print

    // Read through the file line by line
    while (std::getline(file, line)) {
        std::istringstream ss(line); // Fixed typo (was isstringstream)

        std::string name, code, seriesName, seriesCode;
        std::string temp;

        // Read the country name and code
        std::getline(ss, name, ',');
        std::getline(ss, code, ',');

        // Check if this is the country we're looking for
        if (name == countryName) {
            //std::cout << "Match found in file: " << name << ", " << code << std::endl; // Debug Print
            
            // If first time, update country details
            if (!found) {
                CountryName = name;
                CountryCode = code;
                found = true;
            }

            // Read series name and code
            std::getline(ss, seriesName, ',');
            std::getline(ss, seriesCode, ',');

            //std::cout << "Adding TimeSeries: " << seriesName << " (" << seriesCode << ")" << std::endl; // Debug Print

            // Create a new TimeSeries object and add data
            TimeSeries* ts = new TimeSeries(seriesName, seriesCode);
            int year = 1960;

            // Add the values for each year
            while (std::getline(ss, temp, ',')) {
                double value = std::stod(temp);
                if (value != -1) {  // Ignore missing data
                    ts->add(year, value);
                }
                year++;
            }

            // Insert the TimeSeries object into the linked list
            InsertTimeSeries(ts);
        }
    }

    file.close();  // Close the file

    // Print "success" only **once** after finishing
    // if (found) {
    //     std::cout << "success" << std::endl;
    // } else {
    //     std::cout << "failure couldnt load " << std::endl;
    // }
}



// adds data to an existing time series if it exists
bool Country::AddData(const std::string& seriesCode, int year, double data){
	TimeSeries* series = FindTimeSeries(seriesCode); //find the series by code
	if (series == nullptr){
		std::cout << "failure" << std::endl; // series for that code does not exist
		return false;
	}
	if (series->add(year, data)) { // using add function from project1
		std::cout << "success" << std::endl;
		return true;
	} else {
		std::cout << "failure" << std::endl;
		return false;
	}
}

bool Country::UpdateData(const std::string& seriesCode, int year, double data){
	TimeSeries* series = FindTimeSeries(seriesCode); //find the series by code
	if (series == nullptr){
		std::cout << "failure" << std::endl; // series for that code does not exist
		return false;
	}
	if (series->update(year, data)) { // using add function from project1
		std::cout << "success" << std::endl;
		return true;
	} else {
		std::cout << "failure" << std::endl;
		return false;
	}
}

// updates the data in a time series if data exists for that year
/* bool Country::UpdateData(const std::string& seriesCode, int year, double newValue){
	TimeSeries* series = FindTimeSeries(seriesCode); // find the series for given series code
	if ((series!=nullptr) && series->update(year, newValue)) { // if found and updation was successful using our update function from project1
		std::cout << "success" << std::endl;
		return true;
	} 
	std::cout << "failure" << std::endl;
	return false;
} */

// prints time series for a given series code 
void Country::PrintSeries(const std::string& seriesCode) const{
	TimeSeries* series = FindTimeSeries(seriesCode); // find the series by code 
	if (series != nullptr) {
		series->print(); // print the series using print function from project1
	} else {
		std::cout << "failure" << std::endl; // series not found
	}
}

// finds the time series with the biggest mean 
std::string Country::FindBiggestMeanSeries() const {
	if ( head == nullptr) {
		// debug
		//std::cout << "No time series available!" << std::endl;
		return "failure"; // no series available
	}
	TimeSeriesNode* current = head;
	TimeSeriesNode* biggestSeries = nullptr;
	// to ensure that a valid mean which is greater than or equal to 0 replaces this
	double maxMean = -1.0;
	
	while (current) {
		double currentMean = current->series->mean();
		// debug
		//std::cout << "Checking series " << current->series.GetSeriesCode() << " with mean: " << currentMean << std::endl;
		if (current->series->GetElementsNo() > 0 && currentMean > maxMean) {
			maxMean = currentMean;
			biggestSeries = current;
		}
		current = current->next;
	}
	
	if (biggestSeries) {
		// debug
		//std::cout << "Biggest mean series: " << biggestSeries->series.GetSeriesCode() << " with mean " << maxMean << std::endl;
		return biggestSeries->series->GetSeriesCode();
	} else {
		// debug
		//std::cout << "No valid data found!" << std::endl;
		return "failure"; // no series found
	}
}

std::string Country::GetCountryName(){
	return CountryName;
}

std::string Country::GetCountryCode(){
	return CountryCode;
}

TimeSeries* Country::GetTimeSeries(const std::string& seriesCode) {
    TimeSeriesNode* current = head;

    // Traverse the linked list
    while (current != nullptr) {
        if (current->series->GetSeriesCode() == seriesCode) {
            return current->series;  // Found the matching time series
        }
        current = current->next;  // Move to next node
    }

    return nullptr;  // Not found
}

TimeSeries* Country::getTimeSeriesAtIndex(int index) {
    TimeSeriesNode* current = head;
    int count = 0;
    while (current != nullptr && count < index) {
        current = current->next;
        count++;
    }
    // If current is nullptr, the index was out of range.
    return (current != nullptr) ? current->series : nullptr;
}