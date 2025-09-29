#pragma once
#ifndef JOBMATCHER_HPP
#define JOBMATCHER_HPP

#include "ResumeArray.hpp"
#include "JobArray.hpp"
#include "JobLinkedList.hpp"
#include <string>
using namespace std;

class JobMatcher {
public:
    static int calculateMatchScore(const string& resume, const string& job);
    
    static void searchByKeyword(JobArray& jobs, const string& keyword);
    static void searchByKeyword(JobLinkedList& jobs, const string& keyword);
    
    static void searchResumeByID(ResumeArray& resumes, int id);
    static void searchJobByID(JobArray& jobs, int id);

};

#endif
