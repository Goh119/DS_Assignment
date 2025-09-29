// ResumeArray.cpp
#include "ResumeArray.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

static string trimAndUnquote_resume(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n\"");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n\"");
    return s.substr(a, b - a + 1);
}

ResumeArray::ResumeArray(int cap) {
    capacity = cap;
    count = 0;
    resumes = new Resume[capacity];
}
ResumeArray::~ResumeArray() {
    delete[] resumes;
}
void ResumeArray::addResume(const Resume& r) {
    if (count < capacity) resumes[count++] = r;
    else cerr << "ResumeArray full\n";
}
Resume* ResumeArray::findByID(int id) {
    for (int i = 0; i < count; ++i) if (resumes[i].id == id) return &resumes[i];
    return nullptr;
}
int ResumeArray::getCount() const { return count; }

void ResumeArray::loadFromCSV(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << "\n";
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find(',');
        if (p1 == string::npos) continue;
        size_t p2 = line.find(',', p1 + 1);
        if (p2 == string::npos) continue;
        string idStr = trimAndUnquote_resume(line.substr(0, p1));
        string name = trimAndUnquote_resume(line.substr(p1 + 1, p2 - p1 - 1));
        string text = trimAndUnquote_resume(line.substr(p2 + 1));
        try {
            int id = stoi(idStr);
            Resume r{ id, name, text };
            addResume(r);
        }
        catch (...) {
            continue;
        }
    }
    file.close();
}
