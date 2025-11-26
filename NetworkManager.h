#pragma once
#include "Pipe.h"
#include "Pepe.h"
#include "Connection.h"
#include "Logger.h"
#include <unordered_map>
#include <set>
#include <unordered_set>

class NetworkManager {
private:
    std::unordered_map<int, Pipe>& pipes;
    std::unordered_map<int, Pepe>& pepes;
    std::unordered_map<int, Connection>& connections;
    Logger& logger;

public:
    NetworkManager(std::unordered_map<int, Pipe>& pipesRef,
        std::unordered_map<int, Pepe>& pepesRef,
        std::unordered_map<int, Connection>& connectionsRef,
        Logger& loggerRef);

    void connectPipeToPepes();
    void disconnectPipe();
    void showConnections();
    bool isConnectionExists(int pipeId, int startPepeId, int endPepeId);
    void topologicalSort();
};