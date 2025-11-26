#pragma once
#include "Pipe.h"
#include "Pepe.h"
#include "Logger.h"
#include "Connection.h"
#include <unordered_map>
#include "NetworkManager.h"
#include <set>

class Menu {
private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, Pepe> pepes;
    std::unordered_map<int, Connection> connections; 
    int nextPipeId = 1;
    int nextPepeId = 1;
    Logger logger;
    NetworkManager networkManager;

public:
    Menu();
    void run();
    void showMainMenu();
    void addPipe();
    void addPepe();
    void displayAll();
    void editPipe();
    void editPepe();
    void deletePipe();
    void deletePepe();
    void saveToFile();
    void loadFromFile();
    void searchAndEditPipes();
    void searchAndEditPepes();
};