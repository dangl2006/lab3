#include "Menu.h"
#include <fstream>
#include <string>

using namespace std;
Menu::Menu() : networkManager(pipes, pepes, connections, logger) {}

void Menu::showMainMenu() {
    cout << "\nMain Menu" << endl;
    cout << "1. Add Pipe" << endl;
    cout << "2. Add Pepe" << endl;
    cout << "3. Display All" << endl;
    cout << "4. Edit Pipe" << endl;
    cout << "5. Edit Pepe" << endl;
    cout << "6. Delete Pipe" << endl;
    cout << "7. Delete Pepe" << endl;
    cout << "8. Search & Edit Pipes" << endl;
    cout << "9. Search & Edit Pepes" << endl;
    cout << "10. Save" << endl;
    cout << "11. Load" << endl;
    cout << "12. Connect Pipe to Pepes" << endl;
    cout << "13. Disconnect Pipe" << endl;
    cout << "14. Show Connections" << endl;
    cout << "15. Show Processing Order" << endl;
    cout << "0. Exit" << endl;
}

void Menu::addPipe() {
    Pipe pipe;
    pipe.id = nextPipeId++;
    pipe.input();
    pipes[pipe.id] = pipe;
    cout << "Pipe added with ID: " << pipe.id << endl;
    logger.log("Added pipe ID: " + to_string(pipe.id) + " Name: " + pipe.name);
}

void Menu::addPepe() {
    Pepe pepe;
    pepe.id = nextPepeId++;
    pepe.input();
    pepes[pepe.id] = pepe;
    cout << "Pepe added with ID: " << pepe.id << endl;
    logger.log("Added pepe ID: " + to_string(pepe.id) + " Name: " + pepe.name);
}

void Menu::displayAll() {
    cout << "Pipes:" << endl;
    if (pipes.empty()) {
        cout << "No pipes" << endl;
    }
    else {
        for (auto& pipe : pipes) {  //для каждого элемента pipe
            pipe.second.display();
        }
    }

    cout << "Pepes:" << endl;
    if (pepes.empty()) {
        cout << "No pepes" << endl;
    }
    else {
        for (auto& pepe : pepes) {
            pepe.second.display();
        }
    }
}

void Menu::editPipe() {
    if (pipes.empty()) {
        cout << "No pipes to edit!" << endl;
        return;
    }

    cout << "Enter Pipe ID to edit: ";
    int id;
    cin >> id;
    cin.ignore();

    if (pipes.find(id) != pipes.end()) { //end указывает на элемент после послднего
        pipes[id].input();
        cout << "Pipe updated!" << endl;
        logger.log("Edited pipe ID: " + to_string(id));
    }
    else {
        cout << "Pipe with ID " << id << " not found!" << endl;
        logger.log("Failed to edit pipe ID: " + to_string(id) + " (not found)");
    }
}

void Menu::editPepe() {
    if (pepes.empty()) {
        cout << "No pepes to edit!" << endl;
        return;
    }

    cout << "Enter Pepe ID to edit: ";
    int id;
    cin >> id;
    cin.ignore();

    if (pepes.find(id) != pepes.end()) {
        pepes[id].input();
        cout << "Pepe updated!" << endl;
        logger.log("Edited pepe ID: " + to_string(id));
    }
    else {
        cout << "Pepe with ID " << id << " not found!" << endl;
        logger.log("Failed to edit pepe ID: " + to_string(id) + " (not found)");
    }
}

void Menu::deletePipe() {
    if (pipes.empty()) {
        cout << "No pipes to delete!" << endl;
        return;
    }

    cout << "Enter Pipe ID to delete: ";
    int id;
    cin >> id;
    cin.ignore();

    if (pipes.find(id) != pipes.end()) {
        if (connections.find(id) != connections.end()) {
            connections.erase(id);
        }
        pipes.erase(id);
        cout << "Pipe deleted!" << endl;
        logger.log("Deleted pipe ID: " + to_string(id));
    }
    else {
        cout << "Pipe with ID " << id << " not found!" << endl;
        logger.log("Failed to delete pipe ID: " + to_string(id) + " (not found)");
    }
}

void Menu::deletePepe() {
    if (pepes.empty()) {
        cout << "No pepes to delete!" << endl;
        return;
    }

    cout << "Enter Pepe ID to delete: ";
    int id;
    cin >> id;
    cin.ignore();

    if (pepes.find(id) != pepes.end()) {
        for (auto it = connections.begin(); it != connections.end();) {   //цикл который пройдет по всем соединениям
            if (it->second.startPepeId == id || it->second.endPepeId == id) {  //it указатель на текущ соединени 
                pipes[it->second.pipeId].connected = false;  
                it = connections.erase(it);  //удаляем трубу из соединения
            }
            else {
                ++it;
            }
        }
        pepes.erase(id); //удаляем станцию
        cout << "Pepe deleted!" << endl;
        logger.log("Deleted pepe ID: " + to_string(id));
    }
    else {
        cout << "Pepe with ID " << id << " not found!" << endl;
        logger.log("Failed to delete pepe ID: " + to_string(id) + " (not found)");
    }
}

void Menu::saveToFile() {
    ofstream file("data.txt");
    if (file.is_open()) {
        for (auto& pipe : pipes) {
            file << "Pipe " << pipe.second.id << " " << pipe.second.name << " "
                << pipe.second.length << " " << pipe.second.diameter << " "
                << pipe.second.repair << " " << pipe.second.connected << endl;
        }
        for (auto& pepe : pepes) {
            file << "Pepe " << pepe.second.id << " " << pepe.second.name << " "
                << pepe.second.ceh << " " << pepe.second.rabceh << " "
                << pepe.second.clstan << " " << pepe.second.connected << endl;
        }
        for (auto& conn : connections) {
            file << "Connection " << conn.second.pipeId << " " << conn.second.startPepeId
                << " " << conn.second.endPepeId << endl;
        }
        file.close();
        cout << "Data saved!" << endl;
        logger.log("Saved data to file");
    }
    else {
        cout << "Error saving file!" << endl;
        logger.log("Failed to save data to file");
    }
}

void Menu::loadFromFile() {
    ifstream file("data.txt");
    if (file.is_open()) {
        pipes.clear();
        pepes.clear();
        connections.clear();
        nextPipeId = 1;
        nextPepeId = 1;

        string type;
        while (file >> type) {
            if (type == "Pipe") {
                Pipe pipe;
                file >> pipe.id >> pipe.name >> pipe.length >> pipe.diameter >> pipe.repair >> pipe.connected;
                pipes[pipe.id] = pipe;
                if (pipe.id >= nextPipeId) {
                    nextPipeId = pipe.id + 1;
                }
            }
            else if (type == "Pepe") {
                Pepe pepe;
                file >> pepe.id >> pepe.name >> pepe.ceh >> pepe.rabceh >> pepe.clstan >> pepe.connected;
                pepes[pepe.id] = pepe;
                if (pepe.id >= nextPepeId) {
                    nextPepeId = pepe.id + 1;
                }
            }
            else if (type == "Connection") {
                Connection conn;
                file >> conn.pipeId >> conn.startPepeId >> conn.endPepeId;
                connections[conn.pipeId] = conn;
            }
        }
        file.close();
        cout << "Data loaded!" << endl;
        logger.log("Loaded data from file");
    }
    else {
        cout << "Error loading file!" << endl;
        logger.log("Failed to load data from file");
    }
}

void Menu::searchAndEditPipes() {
    if (pipes.empty()) {
        cout << "No pipes to search!" << endl;
        return;
    }

    set<int> foundPipes;

    cout << "\nSearch Pipes" << endl;
    cout << "1. By name" << endl;
    cout << "2. By repair status" << endl;

    int choice;
    while (true) {
        cout << "Enter choice (1-2): ";
        cin >> choice;
        if (cin.fail() || choice < 1 || choice > 2) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error! Enter 1 or 2" << endl;
        }
        else {
            cin.ignore(1000, '\n');
            break;
        }
    }

    bool found = false;
    //поиск по имени трубы
    if (choice == 1) {
        string searchName;
        cout << "Enter pipe name to search: ";
        getline(cin, searchName);

        for (auto& pipe : pipes) {
            if (pipe.second.name.find(searchName) != string::npos) {
                pipe.second.display();
                foundPipes.insert(pipe.first);
                found = true;
            }
        }
    }
    //поиск по статусу ремонта
    else if (choice == 2) {
        int repairStatus;
        while (true) {
            cout << "Enter repair status (0-not in repair, 1-in repair): ";
            cin >> repairStatus;
            if (repairStatus == 0 || repairStatus == 1) {
                break;
            }
            cout << "Error! Enter 0 or 1" << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore();

        for (auto& pipe : pipes) {
            if (pipe.second.repair == repairStatus) {
                pipe.second.display();
                foundPipes.insert(pipe.first);
                found = true;
            }
        }
    }

    if (!found) {
        cout << "No pipes found!" << endl;
        return;
    }

    cout << "\nFound " << foundPipes.size() << " pipes." << endl;
    cout << "Choose action:" << endl;
    cout << "1. Edit pipes" << endl;
    cout << "2. Delete pipes" << endl;
    cout << "0. Cancel" << endl;

    int actionChoice;
    while (true) {
        cout << "Enter choice (0-2): ";
        cin >> actionChoice;
        if (cin.fail() || actionChoice < 0 || actionChoice > 2) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error! Enter 0, 1 or 2" << endl;
        }
        else {
            cin.ignore(1000, '\n');
            break;
        }
    }

    if (actionChoice == 0) {
        return;
    }

    cout << "\nSelect pipes:" << endl;
    cout << "1. All found pipes" << endl;
    cout << "2. Select specific pipes" << endl;

    int selectMethod;
    while (true) {
        cout << "Enter choice (1-2): ";
        cin >> selectMethod;
        if (cin.fail() || selectMethod < 1 || selectMethod > 2) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error! Enter 1 or 2" << endl;
        }
        else {
            cin.ignore(1000, '\n');
            break;
        }
    }

    set<int> pipesToProcess;

    if (selectMethod == 2) {
        cout << "\nEnter pipe IDs to process (one per line, 0 to finish):" << endl;
        int pipeId;
        while (true) {
            cout << "Pipe ID: ";
            cin >> pipeId;
            if (pipeId == 0) break;

            if (foundPipes.find(pipeId) != foundPipes.end()) { //была ли эта труба в результатах поиска
                pipesToProcess.insert(pipeId);
                cout << "Added pipe ID: " << pipeId << endl;
            }
            else {
                cout << "Pipe ID " << pipeId << " not found in search results!" << endl;
            }
        }
    }
    else {
        pipesToProcess = foundPipes;
    }

    if (pipesToProcess.empty()) {
        cout << "No pipes selected!" << endl;
        return;
    }
    //массовое редактирование труб
    if (actionChoice == 1) {
        cout << "\nEdit action:" << endl;
        cout << "1. Toggle repair status" << endl;
        cout << "2. Set all to 'in repair'" << endl;
        cout << "3. Set all to 'not in repair'" << endl;

        int editAction;
        while (true) {
            cout << "Enter action (1-3): ";
            cin >> editAction;
            if (cin.fail() || editAction < 1 || editAction > 3) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Error! Enter 1, 2 or 3" << endl;
            }
            else {
                cin.ignore(1000, '\n');
                break;
            }
        }

        int count = 0;
        for (int pipeId : pipesToProcess) {
            if (pipes.find(pipeId) != pipes.end()) {
                Pipe& pipe = pipes[pipeId];
                switch (editAction) {
                case 1: pipe.repair = !pipe.repair; break;
                case 2: pipe.repair = true; break;
                case 3: pipe.repair = false; break;
                }
                count++;
            }
        }
        cout << "Successfully edited " << count << " pipes!" << endl;
        logger.log("Batch edited " + to_string(count) + " pipes");
    }
    //массовое удаление труб
    else if (actionChoice == 2) {
        cout << "\nAre you sure you want to delete " << pipesToProcess.size() << " pipes? (1-Yes, 0-No): ";
        int confirm;
        cin >> confirm;
        cin.ignore();

        if (confirm == 1) {
            int count = 0;
            for (int pipeId : pipesToProcess) {
                if (pipes.find(pipeId) != pipes.end()) {
                    if (connections.find(pipeId) != connections.end()) {
                        connections.erase(pipeId);
                    }
                    pipes.erase(pipeId);
                    count++;
                }
            }
            cout << "Successfully deleted " << count << " pipes!" << endl;
            logger.log("Batch deleted " + to_string(count) + " pipes");
        }
        else {
            cout << "Deletion cancelled." << endl;
        }
    }
}

void Menu::searchAndEditPepes() {
    if (pepes.empty()) {
        cout << "No pepes to search!" << endl;
        return;
    }

    set<int> foundPepes;

    cout << "\nSearch Pepes" << endl;
    cout << "1. By name" << endl;
    cout << "2. By percentage of unused ceh" << endl;

    int choice;
    while (true) {
        cout << "Enter choice (1-2): ";
        cin >> choice;
        if (cin.fail() || choice < 1 || choice > 2) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error! Enter 1 or 2" << endl;
        }
        else {
            cin.ignore(1000, '\n');
            break;
        }
    }

    bool found = false;
    //поиск по имени кс
    if (choice == 1) {
        string searchName;
        cout << "Enter pepe name to search: ";
        getline(cin, searchName);

        for (auto& pepe : pepes) {
            if (pepe.second.name.find(searchName) != string::npos) {
                pepe.second.display();
                foundPepes.insert(pepe.first);
                found = true;
            }
        }
    }
    //поиск по проценту неиспользованных цехов
    else if (choice == 2) {
        float minPercentage, maxPercentage;
        cout << "Enter minimum percentage of unused ceh (0-100): ";
        cin >> minPercentage;
        cout << "Enter maximum percentage of unused ceh (0-100): ";
        cin >> maxPercentage;
        cin.ignore();

        for (auto& pepe : pepes) {
            if (pepe.second.ceh > 0) {
                float unusedPercentage = ((pepe.second.ceh - pepe.second.rabceh) * 100.0f) / pepe.second.ceh;
                if (unusedPercentage >= minPercentage && unusedPercentage <= maxPercentage) {
                    cout << "Pepe ID: " << pepe.first << endl;
                    cout << "Name: " << pepe.second.name << endl;
                    cout << "Ceh: " << pepe.second.ceh << endl;
                    cout << "Working: " << pepe.second.rabceh << endl;
                    cout << "Unused: " << (pepe.second.ceh - pepe.second.rabceh) << " (" << unusedPercentage << "%)" << endl;
                    cout << "Class: " << pepe.second.clstan << endl;
                    cout << endl;
                    foundPepes.insert(pepe.first);
                    found = true;
                }
            }
        }
    }

    if (!found) {
        cout << "No pepes found!" << endl;
        return;
    }

    cout << "\nFound " << foundPepes.size() << " pepes." << endl;
    cout << "Choose action:" << endl;
    cout << "1. Edit pepes" << endl;
    cout << "2. Delete pepes" << endl;
    cout << "0. Cancel" << endl;

    int actionChoice;
    while (true) {
        cout << "Enter choice (0-2): ";
        cin >> actionChoice;
        if (cin.fail() || actionChoice < 0 || actionChoice > 2) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error! Enter 0, 1 or 2" << endl;
        }
        else {
            cin.ignore(1000, '\n');
            break;
        }
    }

    if (actionChoice == 0) {
        return;
    }

    cout << "\nSelect pepes:" << endl;
    cout << "1. All found pepes" << endl;
    cout << "2. Select specific pepes" << endl;

    int selectMethod;
    while (true) {
        cout << "Enter choice (1-2): ";
        cin >> selectMethod;
        if (cin.fail() || selectMethod < 1 || selectMethod > 2) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error! Enter 1 or 2" << endl;
        }
        else {
            cin.ignore(1000, '\n');
            break;
        }
    }

    set<int> pepesToProcess;

    if (selectMethod == 2) {
        cout << "\nEnter pepe IDs to process (one per line, 0 to finish):" << endl;
        int pepeId;
        while (true) {
            cout << "Pepe ID: ";
            cin >> pepeId;
            if (pepeId == 0) break;

            if (foundPepes.find(pepeId) != foundPepes.end()) {
                pepesToProcess.insert(pepeId);
                cout << "Added pepe ID: " << pepeId << endl;
            }
            else {
                cout << "Pepe ID " << pepeId << " not found in search results!" << endl;
            }
        }
    }
    else {
        pepesToProcess = foundPepes;
    }

    if (pepesToProcess.empty()) {
        cout << "No pepes selected!" << endl;
        return;
    }
    // Массовое редактирование КС (только рабочих цехов)
    if (actionChoice == 1) {
        cout << "\nEdit working quantity for selected pepes:" << endl;
        int count = 0;
        for (int pepeId : pepesToProcess) {
            if (pepes.find(pepeId) != pepes.end()) {
                Pepe& pepe = pepes[pepeId];
                cout << "\nEditing pepe ID " << pepeId << " - " << pepe.name << endl;
                cout << "Current working: " << pepe.rabceh << "/" << pepe.ceh << endl;

                int newWorking;
                while (true) {
                    cout << "Enter new working quantity (0-" << pepe.ceh << "): ";
                    cin >> newWorking;
                    if (newWorking >= 0 && newWorking <= pepe.ceh) {
                        pepe.rabceh = newWorking;
                        count++;
                        break;
                    }
                    cout << "Error! Enter value between 0 and " << pepe.ceh << endl;
                }
            }
        }
        cin.ignore();
        cout << "Successfully updated " << count << " pepes!" << endl;
        logger.log("Batch edited " + to_string(count) + " pepes");
    }
    // Массовое удаление КС
    else if (actionChoice == 2) {
        cout << "\nAre you sure you want to delete " << pepesToProcess.size() << " pepes? (1-Yes, 0-No): ";
        int confirm;
        cin >> confirm;
        cin.ignore();

        if (confirm == 1) {
            int count = 0;
            for (int pepeId : pepesToProcess) {
                if (pepes.find(pepeId) != pepes.end()) {
                    for (auto it = connections.begin(); it != connections.end();) {
                        if (it->second.startPepeId == pepeId || it->second.endPepeId == pepeId) {//проверка, что соединение связано с удаляемой КС (либо как начало, либо как конец)
                            pipes[it->second.pipeId].connected = false; // Освобождение трубы
                            it = connections.erase(it); // Удаление соединения
                        }
                        else {
                            ++it;
                        }
                    }
                    pepes.erase(pepeId); // Удаление самой КС
                    count++;
                }
            }
            cout << "Successfully deleted " << count << " pepes!" << endl;
            logger.log("Batch deleted " + to_string(count) + " pepes");
        }
        else {
            cout << "Deletion cancelled." << endl;
        }
    }
}


void Menu::run() {
    while (true) {
        showMainMenu();
        int choice;

        while (true) {
            cout << "Enter choice (0-15): ";
            cin >> choice;
            if (cin.fail() || choice < 0 || choice > 15) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Error! Enter number from 0 to 15" << endl;
            }
            else {
                cin.ignore(1000, '\n');
                break;
            }
        }

        switch (choice) {
        case 1: addPipe(); break;
        case 2: addPepe(); break;
        case 3: displayAll(); break;
        case 4: editPipe(); break;
        case 5: editPepe(); break;
        case 6: deletePipe(); break;
        case 7: deletePepe(); break;
        case 8: searchAndEditPipes(); break;
        case 9: searchAndEditPepes(); break;
        case 10: saveToFile(); break;
        case 11: loadFromFile(); break;
        case 12: networkManager.connectPipeToPepes(); break;  
        case 13: networkManager.disconnectPipe(); break;      
        case 14: networkManager.showConnections(); break;     
        case 15: networkManager.topologicalSort(); break;     
        case 0: return;
        }
    }
}