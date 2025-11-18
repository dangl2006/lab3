#include "Pipe.h"
#include "Utils.h"

void Pipe::input() {
    cout << "Enter Pipe name: ";
    getline(cin, name);

    length = getInput<float>("Enter pipe length (km): ");

    while (true) {
        cout << "Enter pipe diameter (500, 700, 1000 or 1400 mm): ";
        cin >> diameter;
        if (diameter == 500 || diameter == 700 || diameter == 1000 || diameter == 1400) {
            break;
        }
        cout << "Error! Diameter must be 500, 700, 1000 or 1400 mm" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore();

    while (true) {
        cout << "Is pipe on repair (0-no, 1-yes)? ";
        int temp;
        cin >> temp;
        if (temp == 0 || temp == 1) {
            repair = temp;
            break;
        }
        cout << "Error! Enter only 0 or 1" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore();
}

void Pipe::display() {
    cout << "Pipe ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Length: " << length << " km" << endl;
    cout << "Diameter: " << diameter << " mm" << endl;
    cout << "Repair: " << (repair ? "Yes" : "No") << endl;
    cout << endl;
}