#pragma once
#ifndef JOBLINKEDLIST_HPP
#define JOBLINKEDLIST_HPP

#include <string>
#include "JobArray.hpp" // to reuse Job struct
using namespace std;

struct Node {
	Job data;
	Node* next;

	Node(const Job& j) : data(j), next(nullptr) {}
};

class JobLinkedList {
private:
	Node* head;

	int count;

	Node* mergeLists(Node* left, Node* right);

public:
	JobLinkedList();
	~JobLinkedList();

	void addJob(const Job& job);
	int getCount() const;
	Node* getHead() const;

	void sortJobs();

	void loadFromCSV(const string& filename);

	void mergeSortMatches(JobMatch results[], int low, int high);
	void insertionSortMatches(JobMatch results[], int n);
};
#endif //JOBLINKEDLIST_HPP
