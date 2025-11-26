#include "NetworkManager.h"
#include <iostream>

using namespace std;

NetworkManager::NetworkManager(unordered_map<int, Pipe>& pipesRef,
    unordered_map<int, Pepe>& pepesRef,
    unordered_map<int, Connection>& connectionsRef,
    Logger& loggerRef)
    : pipes(pipesRef), pepes(pepesRef), connections(connectionsRef), logger(loggerRef) {
}

void NetworkManager::connectPipeToPepes() {
    if (pepes.size() < 2) {
        cout << "Need at least 2 Pepes to create connection!" << endl;
        return;
    }

    cout << "Available Pepes for input:" << endl;
    for (auto& pepe : pepes) {
        cout << "ID: " << pepe.first << " - " << pepe.second.name << endl;
    }

    int startPepeId;
    cout << "Enter input Pepe ID: ";
    cin >> startPepeId;

    if (pepes.find(startPepeId) == pepes.end()) {
        cout << "Input Pepe not found!" << endl;
        return;
    }

    cout << "Available Pepes for output:" << endl;
    for (auto& pepe : pepes) {
        if (pepe.first != startPepeId) {
            cout << "ID: " << pepe.first << " - " << pepe.second.name << endl;
        }
    }

    int endPepeId;
    cout << "Enter output Pepe ID: ";
    cin >> endPepeId;

    if (pepes.find(endPepeId) == pepes.end()) {
        cout << "Output Pepe not found!" << endl;
        return;
    }

    if (startPepeId == endPepeId) {
        cout << "Error: Input and output cannot be the same Pepe!" << endl;
        return;
    }

    for (auto& conn : connections) {
        if (conn.second.startPepeId == startPepeId && conn.second.endPepeId == endPepeId) {
            cout << "Connection between these Pepes already exists!" << endl;
            return;
        }
    }

    int diameter;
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

    int foundPipeId = -1;
    for (auto& pipe : pipes) {
        if (!pipe.second.connected && pipe.second.diameter == diameter) {
            foundPipeId = pipe.first;
            break;
        }
    }

    if (foundPipeId == -1) {
        cout << "No free pipe with diameter " << diameter << " mm found. Creating new pipe..." << endl;

        Pipe newPipe;
        newPipe.id = pipes.size() + 1; // Simple ID generation

        cout << "Enter pipe name: ";
        cin.ignore();
        getline(cin, newPipe.name);

        while (true) {
            cout << "Enter pipe length (km): ";
            cin >> newPipe.length;
            if (newPipe.length > 0) {
                break;
            }
            cout << "Error! Length must be positive" << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }

        newPipe.diameter = diameter;
        newPipe.repair = false;
        newPipe.connected = false;

        pipes[newPipe.id] = newPipe;
        foundPipeId = newPipe.id;

        cout << "New pipe created with ID: " << newPipe.id << endl;
        logger.log("Created new pipe ID: " + to_string(newPipe.id) + " for connection");
    }

    Connection conn;
    conn.pipeId = foundPipeId;
    conn.startPepeId = startPepeId;
    conn.endPepeId = endPepeId;

    connections[foundPipeId] = conn;
    pipes[foundPipeId].connected = true;

    cout << "Connection created successfully!" << endl;
    cout << "Pipe " << foundPipeId << " (diameter: " << diameter << " mm) connects Pepe "
        << startPepeId << " to Pepe " << endPepeId << endl;

    logger.log("Connected pipe " + to_string(foundPipeId) + " from pepe " +
        to_string(startPepeId) + " to pepe " + to_string(endPepeId));
}

void NetworkManager::disconnectPipe() {
    if (connections.empty()) {
        cout << "No connections available!" << endl;
        return;
    }

    showConnections();

    int pipeId;
    cout << "Enter pipe ID to disconnect: ";
    cin >> pipeId;

    if (connections.find(pipeId) != connections.end()) {
        pipes[pipeId].connected = false;
        connections.erase(pipeId);
        cout << "Pipe disconnected successfully!" << endl;
        logger.log("Disconnected pipe " + to_string(pipeId));
    }
    else {
        cout << "Pipe not found in connections!" << endl;
    }
}

void NetworkManager::showConnections() {
    if (connections.empty()) {
        cout << "No connections!" << endl;
        return;
    }

    cout << "Gas Transport Network Connections:" << endl;
    for (auto& conn : connections) {
        cout << "Pipe " << conn.second.pipeId << " (" << pipes[conn.second.pipeId].name
            << ") connects Pepe " << conn.second.startPepeId << " to Pepe " << conn.second.endPepeId << endl;
    }
}

bool NetworkManager::isConnectionExists(int pipeId, int startPepeId, int endPepeId) {
    if (connections.find(pipeId) != connections.end()) {
        return true;
    }

    for (auto& conn : connections) {
        if (conn.second.startPepeId == startPepeId && conn.second.endPepeId == endPepeId) {
            return true;
        }
    }

    return false;
}

void NetworkManager::topologicalSort() {
    if (connections.empty()) {
        cout << "No connections in the network!" << endl;
        return;
    }

    // ШАГ 1: Считаем сколько труб входит в каждую КС
    unordered_map<int, int> incomingCount;

    // Для всех КС ставим счетчик 0
    for (auto& pepe : pepes) {
        incomingCount[pepe.first] = 0;
    }

    // Увеличиваем счетчик для КС, в которые входят трубы
    for (auto& conn : connections) {
        incomingCount[conn.second.endPepeId]++;
    }

    // ШАГ 2: Находим КС без входящих труб
    set<int> readyToProcess;
    for (auto& count : incomingCount) {
        if (count.second == 0) {
            readyToProcess.insert(count.first);
        }
    }

    // ШАГ 3: Сортируем
    set<int> result;

    while (!readyToProcess.empty()) {
        int current = *readyToProcess.begin();// Берем первую готовую КС
        readyToProcess.erase(readyToProcess.begin());//и удаляем из множества

        result.insert(current);

        // Ищем все трубы, которые выходят из этой КС
        for (auto& conn : connections) {
            if (conn.second.startPepeId == current) {
                int nextPepe = conn.second.endPepeId;
                incomingCount[nextPepe]--;

                // Если у следующей КС не осталось входящих труб - она готова
                if (incomingCount[nextPepe] == 0) {
                    readyToProcess.insert(nextPepe);
                }
            }
        }
    }

    // Проверяем на циклы
    if (result.size() != pepes.size()) {
        cout << "Error: Network has cycles! Cannot determine order." << endl;
        return;
    }

    cout << "Processing order:" << endl;
    int number = 1;
    for (int pepeId : result) {
        cout << number << ". Pepe " << pepeId << " - " << pepes[pepeId].name << endl;
        number++;
    }
}