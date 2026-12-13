#pragma once

#include <algorithm>
#include <functional>
#include <limits>
#include <list>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

template <typename T>
class LinkedList {
    std::list<T> items;

public:
    void push_back(const T& value) {
        items.push_back(value);
    }

    bool remove(const T& value) {
        auto it = std::find(items.begin(), items.end(), value);

        if (it == items.end()) {
            return false;
        }

        items.erase(it);
        return true;
    }

    bool empty() const {
        return items.empty();
    }

    std::vector<T> values() const {
        return std::vector<T>(items.begin(), items.end());
    }
};

template <typename T>
class Stack {
    std::vector<T> items;

public:
    void push(const T& value) {
        items.push_back(value);
    }

    bool empty() const {
        return items.empty();
    }

    T pop() {
        T value = items.back();
        items.pop_back();
        return value;
    }
};

template <typename T>
class Queue {
    std::queue<T> items;

public:
    void enqueue(const T& value) {
        items.push(value);
    }

    bool empty() const {
        return items.empty();
    }

    T dequeue() {
        T value = items.front();
        items.pop();
        return value;
    }
};

class ResourceTable {
    static constexpr std::size_t BUCKETS = 17;

    std::vector<std::list<std::pair<std::string, std::string>>> buckets{
        BUCKETS
    };

    std::size_t index(const std::string& key) const {
        std::size_t hash = 0;

        for (char character : key) {
            hash = (hash * 31 +
                    static_cast<unsigned char>(character)) % BUCKETS;
        }

        return hash;
    }

public:
    void put(const std::string& key, const std::string& value);

    bool get(const std::string& key, std::string& value) const;
};

struct Task {
    std::string title;
    int week;
    std::string priority;

    bool operator==(const Task& other) const {
        return title == other.title && week == other.week;
    }
};

class TaskTree {
    struct Node {
        int key;
        Task value;
        Node* left = nullptr;
        Node* right = nullptr;

        Node(int keyValue, Task taskValue)
            : key(keyValue), value(std::move(taskValue)) {}
    };

    Node* root = nullptr;

    static void insert(Node*& node, int key, const Task& value);

    static void inorder(Node* node, std::vector<Task>& result);

    static void destroy(Node* node);

public:
    ~TaskTree() {
        destroy(root);
    }

    void insert(int week, const Task& task) {
        insert(root, week, task);
    }

    std::vector<Task> sortedTasks() const {
        std::vector<Task> result;
        inorder(root, result);
        return result;
    }

    void clear() {
        destroy(root);
        root = nullptr;
    }
};

class CampusGraph {
    std::unordered_map<
        std::string,
        std::vector<std::pair<std::string, int>>
    > edges;

public:
    void addEdge(
        const std::string& from,
        const std::string& to,
        int minutes
    );

    std::pair<std::vector<std::string>, int> shortestPath(
        const std::string& start,
        const std::string& goal
    ) const;
};
