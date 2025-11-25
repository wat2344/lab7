#include <vector>
#include "functions.h"
#include <iostream>
using namespace std;
int main() {
    vector<Book> library = {
        {"Lev Tolstoy", "War and peace", 128376827},
        {"Fedot Dostoevsky", "wiseugvi", 2893576},
        {"Anton Chehov", "Stories", 2837568}
    };
    saveToFileB("library.txt", library);
    vector<Book> loadedLibrary;
    loadFromFileB("library.txt",loadedLibrary);
    for (const auto& book : loadedLibrary) {
        cout << "Author: " << book.Author << endl;
        cout << "Name: " << book.Title << endl;
        cout << "Year: " << book.Year << endl;
    }
}
