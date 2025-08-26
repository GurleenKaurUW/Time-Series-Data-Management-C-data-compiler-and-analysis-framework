all: timeseries.cpp main.cpp country.cpp
	g++ -std=c++17 timeseries.cpp main.cpp country.cpp dataorganizer.cpp timeseriestree.cpp hashing.cpp graph.cpp 
