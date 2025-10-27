all: clean compile link

link:
	@echo "\nLinking object files..\n"
	g++ -o bin/main bin/main.o bin/SelectionPolicy.o bin/Facility.o bin/Settlement.o bin/Auxiliary.o bin/Plan.o bin/Simulation.o bin/Action.o
	@echo "\nLink successful!\n"
	
	@echo "\nRun successfully created!"

compile:
	@echo "\nCompiling files...\n"
	g++ -g -Wall -Weffc++ -c -std=c++11 -Iinclude -o bin/main.o src/main.cpp
	g++ -g -Wall -Weffc++ -c -std=c++11 -Iinclude -o bin/Settlement.o src/Settlement.cpp
	g++ -g -Wall -Weffc++ -c -std=c++11 -Iinclude -o bin/SelectionPolicy.o src/SelectionPolicy.cpp
	g++ -g -Wall -Weffc++ -c -std=c++11 -Iinclude -o bin/Plan.o src/Plan.cpp
	g++ -g -Wall -Weffc++ -c -std=c++11 -Iinclude -o bin/Auxiliary.o src/Auxiliary.cpp
	g++ -g -Wall -Weffc++ -c -std=c++11 -Iinclude -o bin/Facility.o src/Facility.cpp
	g++ -g -Wall -Weffc++ -c -std=c++11 -Iinclude -o bin/Simulation.o src/Simulation.cpp
	g++ -g -Wall -Weffc++ -c -std=c++11 -Iinclude -o bin/Action.o src/Action.cpp
	@echo "\nAll files have been compiled!\n"
	
clean:
	@echo "\nCleaning files...\n"
	rm -rf bin/*
	@echo "\nAll files have been deleted!\n"









