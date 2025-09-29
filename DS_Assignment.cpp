#include <iostream>
#include <sstream>
#include <string>
#include <chrono>
#include "JobArray.hpp"
#include "JobLinkedList.hpp"
#include "ResumeArray.hpp"
using namespace std;
using namespace std::chrono;


/*spliting words with using commas(,) */
int splitKeywords(const string& input, string keywords[], int maxKeywords) {
    stringstream ss(input);
    string token;
    int count = 0;
    while (getline(ss, token, ',') && count < maxKeywords) {
        size_t start = token.find_first_not_of(" \t\r\n\"");
        size_t end = token.find_last_not_of(" \t\r\n\"");
        if (start != string::npos && end != string::npos) {
            keywords[count++] = token.substr(start, end - start + 1);
        }
        else if (start != string::npos) {
            keywords[count++] = token.substr(start);
        }
    }
    return count;
}

// convert string to lowercase
string toLowerStr(const string& s) {
    string out;
    out.reserve(s.size());
    for (char c : s) out.push_back(static_cast<char>(tolower((unsigned char)c)));
    return out;
}

// tokenize free-form resume text into keywords (split on non-alnum, filter short tokens)
// returns number of tokens filled into keywords array
/*
Each time a job posting matches one keyword, its score goes up by 1.
So if a job matches all 3 keywords, its score will be 3.
*/
int tokenizeToKeywords(const string& text, string keywords[], int maxKeywords) {
    string lower = toLowerStr(text);
    string token;
    int count = 0;
    for (size_t i = 0; i <= lower.size(); ++i) {
        char c = (i < lower.size() ? lower[i] : ' ');
        if (isalnum((unsigned char)c)) token.push_back(c);
        else {
            if (token.size() >= 3 && count < maxKeywords) {
                keywords[count++] = token;
            }
            token.clear();
        }
    }
    return count;
}

/*check if the text contains any of the keywords*/
bool containsAnyKeyword(const string& text, string keywords[], int keywordCount) {
    string lowerText = toLowerStr(text);
    for (int i = 0; i < keywordCount; ++i) {
        if (keywords[i].empty()) continue;
        if (lowerText.find(toLowerStr(keywords[i])) != string::npos) return true;
    }
    return false;
}

/*generic result printing*/
void printResults(JobMatch results[], int found) {
    cout << "\n=== Search Results (Total Matches: " << found << ") ===\n";
    if (found == 0) {
        cout << "No matches found.\n";
        return;
    }

    for (int i = 0; i < found; i++) {
        cout << (i + 1) << ". JobID: " << results[i].job.id
            << "\nCompany: " << results[i].job.company
            << "\nScore: " << results[i].score
            << "\nJob: " << results[i].job.desc << "\n\n";

        if ((i + 1) % 10 == 0 && (i + 1) < found) {
            cout << "\nPress ENTER to continue, or 'q' to quit: ";
            string input;
            getline(cin, input);
            if (input == "q" || input == "Q") break;
        }
    }
}

/*Linear Search for array*/
int searchArray(JobArray& jobArray, string keywords[], int keywordCount, JobMatch results[]) {
    int found = 0;

    for (int i = 0; i < jobArray.getCount(); i++) {
        Job j = jobArray.getJob(i);
        int score = 0;
        for (int k = 0; k < keywordCount; k++) {
            if (!keywords[k].empty() && j.desc.find(keywords[k]) != string::npos) score++;
        }
        if (score > 0) {
            results[found].job = j;
            results[found].score = score;
            found++;
        }
    }
    return found;
}

/*Linear search in Linked List*/
int searchLinkedList(JobLinkedList& jobList, string keywords[], int keywordCount, JobMatch results[]) {
    int found = 0;

    Node* temp = jobList.getHead();
    while (temp) {
        int score = 0;
        for (int k = 0; k < keywordCount; k++) {
            if (!keywords[k].empty() && temp->data.desc.find(keywords[k]) != string::npos) score++;
        }
        if (score > 0) {
            results[found].job = temp->data;
            results[found].score = score;
            found++;
        }
        temp = temp->next;
    }
    return found;
}

/*To let user enter the menu input with only numbers*/
int getMenuChoice() {
    int choice;
    while (true) {
        cout << "Enter choice: ";
        if (cin >> choice) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); //clear the input
            if (choice >= 0 && choice <= 5) {
                return choice;
            }
            else {
                cout << "Error: Invalid choice. Please enter a number between 0 - 5.\n";
            }
        }
        else {
            cout << "Error: Invalid choice. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); //discard invalid input
        }
    }
}

bool isAllDigits(const string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit((unsigned char)c)) return false;
    return true;
}


int main()
{
    const int JOB_CAP = 30000;     // enough for your 10k but adjustable
    const int RESUME_CAP = 20000;  // enough for your resumes

    JobArray jobArray(JOB_CAP);
    JobLinkedList jobList;
    ResumeArray resumes(RESUME_CAP);

    // Load CSV files (expected in same folder as exe)
    jobArray.loadFromCSV("job_description.csv");
    jobList.loadFromCSV("job_description.csv");
    resumes.loadFromCSV("resume.csv");

    cout << "Loaded " << jobArray.getCount() << " job descriptions into Array." << endl;
    cout << "Loaded " << jobList.getCount() << " job descriptions into LinkedList." << endl;
    cout << "Loaded " << resumes.getCount() << " resumes into ResumeArray." << endl;

    while (true) {
        cout << "\n===== MENU =====\n";
        cout << "1. Array (Linear Search + QuickSort)\n";
        cout << "2. Array (Linear Search + BubbleSort)\n";
        cout << "3. LinkedList (Linear Search + MergeSort)\n";
        cout << "4. LinkedList (Linear Search + InsertionSort)\n";
        cout << "5. Performance Comparison (All)\n";
        cout << "0. Exit\n";

        int choice = getMenuChoice();
        if (choice == 0) break;

        cout << "Enter keywords (comma separated) OR resume ID: ";
        string input;
        getline(cin, input);

        string keywords[100];
        int keywordCount = 0;
        if (isAllDigits(input)) {
            int rid = stoi(input);
            Resume* r = resumes.findByID(rid);
            if (!r) { cout << "Resume not found.\n"; continue; }
            keywordCount = tokenizeToKeywords(r->text, keywords, 100);
            cout << "Using resume ID " << rid << " (" << r->name << ") with " << keywordCount << " tokens.\n";
        }
        else {
            keywordCount = splitKeywords(input, keywords, 100);
        }
        if (keywordCount == 0) { 
            cout << "No keywords.\n"; 
            continue; 
        }

        // Create results array with proper size
        int maxResults = (choice == 1 || choice == 2) ? jobArray.getCount() : jobList.getCount();
        JobMatch* results = new JobMatch[maxResults];

        //JobMatch* results = new JobMatch[jobArray.getCount()];

        if (choice == 1) {
            int found = searchArray(jobArray, keywords, keywordCount, results);
            jobArray.quickSortMatches(results, 0, found - 1); 
            printResults(results, found);
        }
        else if (choice == 2) {
            int found = searchArray(jobArray, keywords, keywordCount, results);
            jobArray.bubbleSortMatches(results, found); 
            printResults(results, found);
        }
        else if (choice == 3) {
            int found = searchLinkedList(jobList, keywords, keywordCount, results);
            jobList.mergeSortMatches(results, 0, found - 1); 
            printResults(results, found);
        }
        else if (choice == 4) {
            int found = searchLinkedList(jobList, keywords, keywordCount, results);
            jobList.insertionSortMatches(results, found); 
            printResults(results, found);
        }
        else if (choice == 5) {

            //Measure array search (linear search + quick sort)
            cout << "\n=====Using Linear search + Quick Sort=====" << endl;
            JobMatch* res1 = new JobMatch[jobArray.getCount()];
            auto start1 = high_resolution_clock::now();
            int f1 = searchArray(jobArray, keywords, keywordCount, res1);
            jobArray.quickSortMatches(res1, 0, f1 - 1);
            auto end1 = high_resolution_clock::now();
            printResults(res1, f1);

            //Array (linear search + bubble sort)
            cout << "\n=====Using Linear search + Bubble Sort=====" << endl;
            JobMatch* res2 = new JobMatch[jobArray.getCount()];
            auto start2 = high_resolution_clock::now();
            int f2 = searchArray(jobArray, keywords, keywordCount, res2);
            jobArray.bubbleSortMatches(res2, f2);
            auto end2 = high_resolution_clock::now();
            printResults(res2, f2);

            //Measure linked list search (linear search + merge sort)
            cout << "\n=====Using Linear Search + MergeSort=====" << endl;
            JobMatch* res3 = new JobMatch[jobList.getCount()];
            auto start3 = high_resolution_clock::now();
            int f3 = searchLinkedList(jobList, keywords, keywordCount, res3);
            jobList.mergeSortMatches(res3, 0, f3 - 1);
            auto end3 = high_resolution_clock::now();
            printResults(res3, f3);

            //Linked list (linear search + insertion sort)
            cout << "\n=====Using Linear Search + insertion sort=====" << endl;
            JobMatch* res4 = new JobMatch[jobList.getCount()];
            auto start4 = high_resolution_clock::now();
            int f4 = searchLinkedList(jobList, keywords, keywordCount, res4);
            jobList.insertionSortMatches(res4, f4);
            auto end4 = high_resolution_clock::now();
            printResults(res4, f4);


            cout << "\n=== Performance Comparison ===\n";
            cout << "Array (QuickSort + Linear Search) - Time: "
                << duration_cast<milliseconds>(end1 - start1).count()
                << " ms | Memory: " << jobArray.getCount() * sizeof(JobMatch) << " bytes\n\n";

            cout << "Array (BubbleSort + Linear Search) - Time: "
                << duration_cast<milliseconds>(end2 - start2).count()
                << " ms | Memory: " << jobArray.getCount() * sizeof(JobMatch) << " bytes\n\n";

            cout << "LinkedList (Linear Search + MergeSort) - Time: "
                << duration_cast<milliseconds>(end3 - start3).count()
                << " ms | Memory: " << jobList.getCount() * sizeof(JobMatch) << " bytes\n\n";

            cout << "LinkedList (Linear Search + insertion sort) - Time: "
                << duration_cast<milliseconds>(end4 - start4).count()
                << " ms | Memory: " << jobList.getCount() * sizeof(JobMatch) << " bytes\n\n";

            delete[] res1;
            delete[] res2;
            delete[] res3;
            delete[] res4;
        }
        delete[] results;
    }

    return 0;
}