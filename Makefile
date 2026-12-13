CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
APP_SOURCES = cpp/main.cpp cpp/src/CampusApp.cpp
INCLUDES = -Icpp/include

all: campus_manager

campus_manager: $(APP_SOURCES)
	$(CXX) $(CXXFLAGS) $(APP_SOURCES) $(INCLUDES) -o campus_manager

tests: cpp/tests.cpp cpp/src/CampusApp.cpp
	$(CXX) $(CXXFLAGS) cpp/tests.cpp cpp/src/CampusApp.cpp $(INCLUDES) -o campus_tests
	./campus_tests

run: campus_manager
	./campus_manager

clean:
	rm -f campus_manager campus_tests
