#include "CampusApp.hpp"

#include <iostream>

int main() {
    CampusApp app;

    std::cout << "Campus Resource and Route Manager\n";

    std::cout << app.searchResource("Library")
              << "\n";

    std::cout << app.findRoute(
        "Student Center",
        "Library"
    ) << "\n";

    std::cout << app.addTask({
        "Complete CS210 project",
        15,
        "High"
    }) << "\n";

    std::cout << app.processRequest(
        "Tutoring request"
    ) << "\n";

    std::cout << app.undo()
              << "\n";

    return 0;
}
