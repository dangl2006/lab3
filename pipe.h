#pragma once
#include <iostream>
#include <string>
using namespace std;

class Pipe {
public:
    int id = 0;
    string name = "";
    float length = 0.0f;
    int diameter = 0;
    bool repair = false;
    bool connected = false;

    void input();
    void display();
};