#include "functions.h"
#include <iostream>

int main() {
    setlocale(LC_ALL, "Russian");
    Groups groups;
    Student s1;
    s1.Name = "Иванов";
    s1.Year = 2;
    s1.RecordBook = {{"Математика", Excellent}, {"Физика", Good}};
    groups["A1"] = {s1};
    Student s2;
    s2.Name = "Петров";
    s2.Year = 1;
    s2.RecordBook = {{"Математика", Satisfactorily}, {"Физика", Unsatisfactorily}};
    groups["A2"] = {s2};
    Student s3;
    s3.Name = "Сидоров";
    s3.Year = 3;
    s3.RecordBook = {{"Математика", Unsatisfactorily}, {"Физика", Excellent}};
    groups["A3"] = {s3};
    saveToFileS("test.txt", groups);
    Groups loaded;
    loadFromFileS("test.txt", loaded);
    for (const auto& group : loaded) {
        cout << "Группа: " << group.first << "\n";
        for (const auto& student : group.second) {
            cout << "  " << student.Name << " (" << student.Year << " курс): ";
            for (const auto& subject : student.RecordBook) {
                cout << subject.first << "=" << (int)subject.second << " ";
            }
            cout << "\n";
        }
    }

    return 0;
}