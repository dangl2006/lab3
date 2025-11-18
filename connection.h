#pragma once
#include <iostream>
using namespace std;

struct Connection {
    int pipeId;
    int startPepeId;  
    int endPepeId;    

    void display() {
        cout << "Connection: Pipe " << pipeId << " from Pepe " << startPepeId << " to Pepe " << endPepeId << endl;
    }
};