#include "CampusApp.hpp"

#include <iostream>
#include <limits>
#include <string>

void showMenu() {
    std::cout << "\nCampus Resource and Route Manager\n"
              << "1. Search campus resource\n"
              << "2. Find shortest route\n"
              << "3. Add study task\n"
              << "4. List tasks by deadline\n"
              << "5. Process service request\n"
              << "6. Undo last task action\n"
              << "0. Exit\n"
              << "Choice: ";
}

int main() {
    CampusApp app;
    int choice = -1;

    while (choice != 0) {
        showMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a number.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            std::string name;
            std::cout << "Resource name: ";
            std::getline(std::cin, name);
            std::cout << app.searchResource(name) << "\n";
        } else if (choice == 2) {
            std::string start, goal;
            std::cout << "Starting location: ";
            std::getline(std::cin, start);
            std::cout << "Destination: ";
            std::getline(std::cin, goal);
            std::cout << app.findRoute(start, goal) << "\n";
        } else if (choice == 3) {
            Task task;
            std::cout << "Task title: ";
            std::getline(std::cin, task.title);
            std::cout << "Deadline week: ";
            std::cin >> task.week;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Priority: ";
            std::getline(std::cin, task.priority);
            std::cout << app.addTask(task) << "\n";
        } else if (choice == 4) {
            std::cout << app.tasksReport();
        } else if (choice == 5) {
            std::string request;
            std::cout << "Request: ";
            std::getline(std::cin, request);
            std::cout << app.processRequest(request) << "\n";
        } else if (choice == 6) {
            std::cout << app.undo() << "\n";
        } else if (choice != 0) {
            std::cout << "Unknown choice.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
