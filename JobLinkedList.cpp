#include "JobLinkedList.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;

static string trimAndUnquote_local(const string& s) {
	size_t a = s.find_first_not_of(" \t\r\n\"");
	if (a == string::npos) return "";
	size_t b = s.find_last_not_of(" \t\r\n\"");
	return s.substr(a, b - a + 1);
}

JobLinkedList::JobLinkedList() : head(nullptr), count(0) {}

JobLinkedList::~JobLinkedList() {
	Node* temp = head;
	while (temp) {
		Node* next = temp->next;
		delete temp;
		temp = next;
	}
}

void JobLinkedList::addJob(const Job& job) {
	Node* newNode = new Node(job);
	if (!head) {
		head = newNode;
	}
	else {
		Node* temp = head;
		while (temp->next) temp = temp->next;
		temp->next = newNode;
	}
	++count;
}

int JobLinkedList::getCount() const {
	return count;
}

Node* JobLinkedList::getHead() const {
	return head;
}

void JobLinkedList::loadFromCSV(const string& filename) {
	ifstream file(filename);
	if (!file.is_open()) {
		cerr << "Error opening file: " << filename << endl;
		return;
	}

	string line;
	while (getline(file, line)) {
		if (line.empty()) continue;
		size_t p1 = line.find(',');
		if (p1 == string::npos) continue;
		size_t p2 = line.find(',', p1 + 1);
		if (p2 == string::npos) continue;
		string idStr = trimAndUnquote_local(line.substr(0, p1));
		string company = trimAndUnquote_local(line.substr(p1 + 1, p2 - p1 - 1));
		string desc = trimAndUnquote_local(line.substr(p2 + 1));
		try {
			int id = stoi(idStr);
			Job j{ id, company, desc };
			addJob(j);
		}
		catch (...) {
			continue;
		}
	}
	file.close();
}

Node* JobLinkedList::mergeLists(Node* left, Node* right) {
	Node dummy(Job{ -1, "", "" });
	Node* tail = &dummy;
	while (left && right) {
		if (left->data.desc <= right->data.desc) {
			tail->next = left;
			left = left->next;
		}
		else {
			tail->next = right;
			right = right->next;
		}
		tail = tail->next;
	}
	tail->next = (left ? left : right);
	return dummy.next;
}

void JobLinkedList::sortJobs() {
	if (!head || !head->next) return;

	int n = count;
    Node dummy(Job{ -1,"","" });
    dummy.next = head;

    for (int step = 1; step < n; step <<= 1) {
        Node* prev = &dummy;
        Node* cur = dummy.next;
        while (cur) {
            // left part
            Node* left = cur;
            Node* ltail = left;
            int lsize = 1;
            for (int i = 1; i < step && ltail->next; ++i) {
                ltail = ltail->next;
                ++lsize;
            }

            // right part
            Node* right = ltail->next;
            if (!right) {
                prev->next = left;
                break;
            }
            ltail->next = nullptr;

            Node* rtail = right;
            int rsize = 1;
            for (int i = 1; i < step && rtail->next; ++i) {
                rtail = rtail->next;
                ++rsize;
            }

            Node* next = rtail->next;
            rtail->next = nullptr;

            // merge left and right
            prev->next = mergeLists(left, right);
            while (prev->next) prev = prev->next;

            // continue
            cur = next;
        }
        dummy.next = dummy.next;
    }
    head = dummy.next;
}

void merge(JobMatch results[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    JobMatch* L = new JobMatch[n1];
    JobMatch* R = new JobMatch[n2];
    for (int i = 0; i < n1; i++) L[i] = results[l + i];
    for (int j = 0; j < n2; j++) R[j] = results[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].score >= R[j].score) results[k++] = L[i++];
        else results[k++] = R[j++];
    }
    while (i < n1) results[k++] = L[i++];
    while (j < n2) results[k++] = R[j++];
    delete[] L;
    delete[] R;
}

void JobLinkedList::mergeSortMatches(JobMatch results[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        mergeSortMatches(results, low, mid);
        mergeSortMatches(results, mid + 1, high);
        merge(results, low, mid, high);
    }
}

void JobLinkedList::insertionSortMatches(JobMatch results[], int n) {
    for (int i = 1; i < n; i++) {
        JobMatch key = results[i];
        int j = i - 1;
        while (j >= 0 && results[j].score < key.score) {
            results[j + 1] = results[j];
            j--;
        }
        results[j + 1] = key;
    }
}
