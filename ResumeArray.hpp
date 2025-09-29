#pragma once
#ifndef RESUMEARRAY_HPP
#define RESUMEARRAY_HPP

#include <string>
using namespace std;

struct Resume {
    int id;
    string name;
    string text;
};

class ResumeArray {
private:
    Resume* resumes;
    int capacity;
    int count;
public:
    ResumeArray(int cap = 1000);
    ~ResumeArray();

    void addResume(const Resume& r);
    Resume* findByID(int id); // returns pointer or nullptr
    int getCount() const;

    void loadFromCSV(const string& filename); // expects id,name,text (text may include commas)
};
#endif // RESUMEARRAY_HPP