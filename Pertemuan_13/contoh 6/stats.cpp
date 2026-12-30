#include "stats.h"

double rataRata(const int* data, int n) {
	if (n <= 0) return 0.0;
	
	int total =  0;
	
	for (int i = 0; i < n; ++i) {
	 total += data[i];
    }
    
	return static_cast<double>(total) / n;
}

int maksimum(const int* data, int n) {
	int maks = data[0];
	
	for (int i = 1; i < n; ++i) {
		if (data[i] > maks) {
		    maks = data[i];
		}
	}
	return maks;
}

int minimum(const int* data, int n) {
	int min = data[0];
	
	for (int i = 1; i < n; ++i) {
		if (data[i] < min) {
		    min = data[i];
    	}
	}
	return min;
}