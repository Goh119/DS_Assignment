#include "JobArray.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace std;

//trim helper to also removes surrounding quotes
static string trimAndUnquote(const string& s) {
	size_t a = s.find_first_not_of(" \t\r\n\"");
	if (a == string::npos) return "";
	size_t b = s.find_last_not_of(" \t\r\n\"");
	return s.substr(a, b - a + 1);
}

JobArray::JobArray(int cap) {
	capacity = cap;
	count = 0;
	jobs = new Job[capacity];
}

JobArray::~JobArray() {
	delete[] jobs;
}

void JobArray::addJob(const Job& job) {
	if (count < capacity) {
		jobs[count++] = job;
	}
	else {
		cout << "Array is full, cannot add more jobs!" << endl;
	}
}

Job JobArray::getJob(int index) const {
	if (index >= 0 && index < count) {
		return jobs[index];
	}
	return Job{ -1, "", "Invalid index" };
}

int JobArray::getCount() const {
	return count;
}
/*Bubble sort*/
void JobArray::sortJobs() {
	for (int i = 0; i < count - 1; i++) {
		for (int j = 0; j < count - i - 1; j++) {
			if (jobs[j].desc > jobs[j + 1].desc) {
				Job tmp = jobs[j];
				jobs[j] = jobs[j + 1];
				jobs[j + 1] = tmp;
			}
		}
	}
}

/*Quick sort*/
int JobArray::partition(int low, int high) {
	string pivot = jobs[high].desc;
	int i = low - 1;

	for (int j = low; j < high; ++j) {
		if (jobs[j].desc < pivot) {
			++i;
			Job tmp = jobs[i];
			jobs[i] = jobs[j];
			jobs[j] = tmp;
		}
	}
	Job tmp = jobs[i + 1];
	jobs[i + 1] = jobs[high];
	jobs[high] = tmp;
	return i + 1;
}

void JobArray::quickSort(int low, int high) {
	if (low < high) {
		int pi = partition(low, high);
		quickSort(low, pi - 1);
		quickSort(pi + 1, high);
	}
}

void JobArray::quickSortJobs() {
	if (count > 0) 
		quickSort(0, count - 1);
}

/*Load CSV data into array*/
void JobArray::loadFromCSV(const string& filename) {
	ifstream file(filename);
	if (!file.is_open()) {
		cerr << "Error opening file: " << filename << endl;
		return;
	}

	string line;
	while (getline(file, line)) {
		if (line.empty()) continue;
		// find first comma and second comma; rest is description
		size_t p1 = line.find(',');
		if (p1 == string::npos) continue;
		size_t p2 = line.find(',', p1 + 1);
		if (p2 == string::npos) continue;

		string idStr = trimAndUnquote(line.substr(0, p1));
		string company = trimAndUnquote(line.substr(p1 + 1, p2 - p1 - 1));
		string desc = trimAndUnquote(line.substr(p2 + 1));

		try {
			int id = stoi(idStr);
			Job j{ id, company, desc };
			addJob(j);
		}
		catch (...) {
			// skip malformed
			continue;
		}
	}
	file.close();
}

void JobArray::bubbleSortMatches(JobMatch results[], int n) {
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			if (results[j].score < results[j + 1].score) { // descending
				JobMatch tmp = results[j];
				results[j] = results[j + 1];
				results[j + 1] = tmp;
			}
		}
	}
}

int partitionMatches(JobMatch results[], int low, int high) {
	int pivot = results[high].score;
	int i = low - 1;
	for (int j = low; j < high; j++) {
		if (results[j].score >= pivot) { // descending
			i++;
			swap(results[i], results[j]);
		}
	}
	swap(results[i + 1], results[high]);
	return i + 1;
}

void JobArray::quickSortMatches(JobMatch results[], int low, int high) {
	if (low < high) {
		int pi = partitionMatches(results, low, high);
		quickSortMatches(results, low, pi - 1);
		quickSortMatches(results, pi + 1, high);
	}
}