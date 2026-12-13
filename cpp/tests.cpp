#include "CampusApp.hpp"

#include <cassert>
#include <iostream>

int main() {
    CampusApp app;

    assert(app.searchResource("Library") ==
           "Library: Building, open 8:00-22:00");

    assert(app.searchResource("Unknown") ==
           "No campus resource found with that name.");

    assert(app.findRoute("Student Center", "Library") ==
           "Shortest route (7 minutes): Student Center -> Engineering Building -> Library");

    assert(app.addTask({"Review graphs", 16, "Medium"}) ==
           "Task added: Review graphs");

    assert(app.tasksReport().find("Review graphs") != std::string::npos);

    assert(app.processRequest("Tutoring request") ==
           "Processed request: Tutoring request");

    assert(app.undo() == "Last task action undone.");
    assert(app.tasksReport() == "No study tasks.");

    std::cout << "All CS210 end-to-end tests passed.\n";
    return 0;
}
