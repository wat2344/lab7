#include <fstream>
#include <iostream>>
#include <vector>
#include <string>
#pragma once
#include <string>
#include <map>
#include <stdexcept>
#include <sstream>
using namespace std;
void saveToFile(const string& filename, const vector<string>& data) {
    ofstream file(filename);
    for (const auto& word : data) {
        file << word << '\n';
    }
}
void loadFromFile(const string& filename, vector<string>& outData) {
    ifstream file(filename);
    outData.clear();
    string line;
    while (getline(file, line)) {
        outData.push_back(line);
    }
}
struct Book
{
    string Author;
    string Title;
    int Year;
};
void saveToFileB(const string& filename, const vector<Book>& data) {
    ofstream file(filename);
    for (const auto& word : data) {
        file << word.Author << '\n';
        file << word.Title << '\n';
        file << word.Year << '\n';
    }
}
void loadFromFileB(const string& filename, vector<Book>& outData) {
    ifstream file(filename);
    outData.clear();
    string author,title,yearstr;
    while (getline(file, author) and getline(file, title) and getline(file, yearstr)){
        int year = stoi(yearstr);
        outData.push_back(Book{author,title,year});
    }
}
enum Score {
    Unsatisfactorily = 2,
    Satisfactorily = 3,
    Good = 4,
    Excellent = 5
};

struct Student {
    string Name;
    int Year;
    map<string, Score> RecordBook;
};
using Groups = map<string, vector<Student>>;
void saveToFileS(const string& filename, const Groups& groups) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << " for writing." << endl;
        return;
    }
    for (const auto& group : groups) {
        file << group.first << "\n";
        for (const auto& student : group.second) {
            file << student.Name << " " << student.Year;
            for (const auto& record : student.RecordBook) {
                file << " " << record.first << " " << static_cast<int>(record.second);
            }
            file << "\n";
        }
        file << "---\n";
    }
    file.close();
}
void loadFromFileS(const string& filename, Groups& outGroups) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << " for reading." << endl;
        return;
    }
    string line;
    string current_group;
    outGroups.clear();
    while (getline(file, line)) {
        if (line == "---") {
            current_group.clear();
            continue;
        }
        if (current_group.empty()) {
            current_group = line;
        } else {
            stringstream ss(line);
            Student s;
            if (!(ss >> s.Name >> s.Year)) {
                continue;
            }
            string subject;
            int score;
            while (ss >> subject && ss >> score) {
                if (score >= 2 && score <= 5) {
                    s.RecordBook[subject] = static_cast<Score>(score);
                }
            }
            outGroups[current_group].push_back(s);
        }
    }
    file.close();
}

