#pragma once
#include <iostream>
#include <string>
using namespace std;

class Pepe {
public:
    int id = 0;
    string name = "";
    int ceh = 0;
    int rabceh = 0;
    string clstan = "";
    bool connected = false;

    void input();
    void display();
};