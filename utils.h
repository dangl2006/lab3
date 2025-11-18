#pragma once
#include <iostream>
#include <string>
#include <limits>
using namespace std;

template<typename T>
T getInput(const string& message) {
    T value;
    while (true) {
        cout << message;
        if (!(cin >> value)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error! Enter correct number" << endl;
        }
        else if (value <= 0) {
            cout << "Error! Enter positive number" << endl;
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}   