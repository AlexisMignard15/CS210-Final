#pragma once

#include "DataStructures.hpp"

class CampusApp {
    ResourceTable resources;

    LinkedList<Task> taskList;

    TaskTree taskTree;

    Stack<std::function<void()>> undoHistory;

    Queue<std::string> serviceRequests;

    LinkedList<std::string> visitedLocations;

    CampusGraph campusMap;

public:
    CampusApp();

    std::string searchResource(const std::string& name);

    std::string findRoute(
        const std::string& start,
        const std::string& goal
    ) const;

    std::string addTask(const Task& task);

    std::vector<Task> tasksByDeadline() const {
        return taskTree.sortedTasks();
    }

    std::string processRequest(const std::string& request);

    std::string undo();
};
