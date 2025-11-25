#include <iostream>
#include <vector>
#include "functions.h"
#include "functions.h"
using namespace std;
int main() {
    vector<string> dt = {"This"," text"," is"," very"," cool"};
    string Name = "text.txt";
    saveToFile(Name,dt);
    loadFromFile(Name,dt);
    for (string c : dt) {
        cout << c;
    }
}
