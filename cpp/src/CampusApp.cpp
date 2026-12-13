#include "CampusApp.hpp"

#include <algorithm>
#include <functional>
#include <sstream>

void ResourceTable::put(
    const std::string& key,
    const std::string& value
) {
    auto& bucket = buckets[index(key)];

    for (auto& entry : bucket) {
        if (entry.first == key) {
            entry.second = value;
            return;
        }
    }

    bucket.emplace_back(key, value);
}

bool ResourceTable::get(
    const std::string& key,
    std::string& value
) const {
    for (const auto& entry : buckets[index(key)]) {
        if (entry.first == key) {
            value = entry.second;
            return true;
        }
    }

    return false;
}

void TaskTree::insert(
    Node*& node,
    int key,
    const Task& value
) {
    if (!node) {
        node = new Node(key, value);
        return;
    }

    if (key < node->key) {
        insert(node->left, key, value);
    } else {
        insert(node->right, key, value);
    }
}

void TaskTree::inorder(
    Node* node,
    std::vector<Task>& result
) {
    if (!node) {
        return;
    }

    inorder(node->left, result);
    result.push_back(node->value);
    inorder(node->right, result);
}

void TaskTree::destroy(Node* node) {
    if (!node) {
        return;
    }

    destroy(node->left);
    destroy(node->right);

    delete node;
}

void CampusGraph::addEdge(
    const std::string& from,
    const std::string& to,
    int minutes
) {
    edges[from].push_back({to, minutes});
    edges[to].push_back({from, minutes});
}

std::pair<std::vector<std::string>, int>
CampusGraph::shortestPath(
    const std::string& start,
    const std::string& goal
) const {
    using State = std::pair<int, std::string>;

    const int INF = std::numeric_limits<int>::max();

    std::unordered_map<std::string, int> distance;

    std::unordered_map<std::string, std::string> previous;

    for (const auto& [name, connections] : edges) {
        distance[name] = INF;
    }

    if (!distance.count(start) || !distance.count(goal)) {
        return {{}, 0};
    }

    std::priority_queue<
        State,
        std::vector<State>,
        std::greater<State>
    > pending;

    distance[start] = 0;
    pending.push({0, start});

    while (!pending.empty()) {
        auto [currentDistance, current] = pending.top();
        pending.pop();

        if (currentDistance != distance[current]) {
            continue;
        }

        for (const auto& [neighbor, weight] : edges.at(current)) {
            int candidate = currentDistance + weight;

            if (candidate < distance[neighbor]) {
                distance[neighbor] = candidate;
                previous[neighbor] = current;
                pending.push({candidate, neighbor});
            }
        }
    }

    if (distance[goal] == INF) {
        return {{}, 0};
    }

    std::vector<std::string> path;

    for (std::string current = goal;
         current != start;
         current = previous[current]) {
        path.push_back(current);
    }

    path.push_back(start);

    std::reverse(path.begin(), path.end());

    return {path, distance[goal]};
}

CampusApp::CampusApp() {
    resources.put(
        "Library",
        "Building, open 8:00-22:00"
    );

    resources.put(
        "Student Center",
        "Building, open 8:00-20:00"
    );

    resources.put(
        "Math Tutoring",
        "Service, open 10:00-18:00"
    );

    resources.put(
        "Health Center",
        "Service, open 9:00-17:00"
    );

    campusMap.addEdge(
        "Student Center",
        "Engineering Building",
        4
    );

    campusMap.addEdge(
        "Engineering Building",
        "Library",
        3
    );

    campusMap.addEdge(
        "Student Center",
        "Health Center",
        2
    );

    campusMap.addEdge(
        "Health Center",
        "Library",
        8
    );
}

std::string CampusApp::searchResource(
    const std::string& name
) {
    std::string result;

    if (!resources.get(name, result)) {
        return "No campus resource found with that name.";
    }

    visitedLocations.push_back(name);

    return name + ": " + result;
}

std::string CampusApp::findRoute(
    const std::string& start,
    const std::string& goal
) const {
    auto [path, minutes] =
        campusMap.shortestPath(start, goal);

    if (path.empty()) {
        return "No route found.";
    }

    std::ostringstream output;

    output << "Shortest route ("
           << minutes
           << " minutes): ";

    for (std::size_t i = 0; i < path.size(); ++i) {
        if (i) {
            output << " -> ";
        }

        output << path[i];
    }

    return output.str();
}

std::string CampusApp::addTask(
    const Task& task
) {
    taskList.push_back(task);

    taskTree.insert(task.week, task);

    undoHistory.push([this, task]() {
        taskList.remove(task);

        taskTree.clear();

        for (const auto& remaining : taskList.values()) {
            taskTree.insert(
                remaining.week,
                remaining
            );
        }
    });

    return "Task added: " + task.title;
}

std::string CampusApp::processRequest(
    const std::string& request
) {
    serviceRequests.enqueue(request);

    return "Processed request: "
           + serviceRequests.dequeue();
}

std::string CampusApp::undo() {
    if (undoHistory.empty()) {
        return "Nothing to undo.";
    }

    undoHistory.pop()();

    return "Last task action undone.";
}
