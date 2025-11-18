#include "Pepe.h"
#include "Utils.h"

void Pepe::input() {
    cout << "Enter Pepe name: ";
    getline(cin, name);

    ceh = getInput<int>("Enter ceh quantity: ");

    while (true) {
        cout << "Enter working quantity: ";
        cin >> rabceh;
        if (rabceh >= 0 && rabceh <= ceh) {
            break;
        }
        cout << "Error! Working quantity cannot be greater than total ceh (" << ceh << ")" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore();

    cout << "Enter classification: ";
    getline(cin, clstan);
}

void Pepe::display() {
    cout << "Pepe ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Ceh: " << ceh << endl;
    cout << "Working: " << rabceh << endl;
    cout << "Class: " << clstan << endl;
    cout << endl;
}