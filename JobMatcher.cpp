#include "JobMatcher.hpp"
#include <sstream>
#include <iostream>
#include <fstream>
using namespace std;

int JobMatcher::calculateMatchScore(const string& resume, const string& job) {
    int score = 0;
    string word;
    stringstream ss(resume);

    while (ss >> word) {
        if (job.find(word) != string::npos) {
            score++;
        }
    }
    return score;
}

// Show matches for Array
void JobMatcher::searchByKeyword(JobArray& jobs, const string& keyword) {
    int shown = 0;
    for (int i = 0; i < jobs.getCount(); i++) {
        auto job = jobs.getJob(i); // Job struct
        if (job.desc.find(keyword) != string::npos) {
            cout << ++shown << ". [" << job.id << "] "
                << job.company << " - " << job.desc << endl;
        }
    }
    if (shown == 0) cout << "No job found with keyword: " << keyword << endl;
}

// Show matches for LinkedList
void JobMatcher::searchByKeyword(JobLinkedList& jobs, const string& keyword) {
    int shown = 0;
    Node* temp = jobs.getHead();
    while (temp != nullptr) {
        if (temp->data.desc.find(keyword) != string::npos) {
            cout << ++shown << ". [" << temp->data.id << "] "
                << temp->data.company << " - " << temp->data.desc << endl;
        }
        temp = temp->next;
    }
    if (shown == 0) cout << "No job found with keyword: " << keyword << endl;
}

void JobMatcher::searchResumeByID(ResumeArray& resumes, int id) {
    Resume* r = resumes.findByID(id);
    if (r) {
        cout << "Resume Found: [" << r->id << "] "
            << r->name << " - " << r->text << endl;
    }
    else {
        cout << "No resume found with ID " << id << endl;
    }
}

void JobMatcher::searchJobByID(JobArray& jobs, int id) {
    for (int i = 0; i < jobs.getCount(); i++) {
        auto job = jobs.getJob(i);
        if (job.id == id) {
            cout << "Job Found: [" << job.id << "] "
                << job.company << " - " << job.desc << endl;
            return;
        }
    }
    cout << "No job found with ID " << id << endl;
}