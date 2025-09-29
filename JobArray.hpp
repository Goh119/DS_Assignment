//#pragma once
#ifndef JOBARRAY_HPP
#define JOBARRAY_HPP

#include <string>
using namespace std;

//Job record - id, company name, job description
struct Job {
	int id;
	string company;
	string desc;
};
struct JobMatch {
	Job job;
	int score;
};

class JobArray {
private:
	Job* jobs;
	int capacity;
	int count;

	//Quick Sort
	int partition(int low, int high);
	void quickSort(int low, int high);

public:
	JobArray(int cap = 1000);
	~JobArray();

	//add / access
	void addJob(const Job& job);
	Job getJob(int index) const;
	int getCount() const;

	//load CSV
	void loadFromCSV(const string& filename);

	//Sorting algorithms
	void sortJobs(); //Bubble sort
	void quickSortJobs(); //Quick sort

	// Sorting for search results (by score)
	void quickSortMatches(JobMatch results[], int low, int high);
	void bubbleSortMatches(JobMatch results[], int n);
};

#endif // JOBARRAY_HPP