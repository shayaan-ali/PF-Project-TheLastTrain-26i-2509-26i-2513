
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include "simulator.h"


#include <iostream>

using namespace std;

int main()
{
    int playerFloor = 1;
    int playerRoom = 1;

    int energy = INITIAL_ENERGY;
    int time = INITIAL_TIME;
    int score = INITIAL_SCORE;

    char inventory[MAX_INVENTORY_CAPACITY];

    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
    {
        inventory[i] = ENT_NONE;
    }

    int inventoryCount = 0;
    int emergencyTripsLeft = 0;

    bool objectives[NUM_OBJECTIVES] = { false };

    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];

    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];

    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = { 0 };

    const char* mapFile = "data/building.txt";
    const char* initStateFile = "data/initial-state.txt";
    const char* saveFile = "out/savegame.txt";

    if (!loadBuildingMap(mapFile,
                         horizontalConn,
                         roomEntities,
                         entityCounts))
    {
        cout << "Error: Could not load building map." << endl;
        return 1;
    }

    cout << "========================================" << endl;
    cout << "             THE LAST TRAIN             " << endl;
    cout << "========================================" << endl;

    cout << endl;
    cout << "1. New Game" << endl;
    cout << "2. Load Saved Game" << endl;
    cout << "3. Exit" << endl;
    cout << endl;
    cout << "Enter your choice: ";

    int choice;

    if (!(cin >> choice))
    {
        cout << "Invalid input." << endl;
        return 1;
    }

    if (choice == 1)
    {
        if (!loadBuildingMap(mapFile,
                             horizontalConn,
                             roomEntities,
                             entityCounts))
        {
            cout << "Error: Could not reset building map." << endl;
            return 1;
        }

        if (!loadInitialState(initStateFile,
                              playerFloor,
                              playerRoom,
                              energy,
                              time,
                              score,
                              inventory,
                              inventoryCount,
                              objectives,
                              emergencyTripsLeft))
        {
            cout << "Error: Could not load initial game state." << endl;
            return 1;
        }

        cout << endl;
        cout << "Choose your starting floor (1-5): ";

        if (!(cin >> playerFloor))
        {
            cout << "Invalid floor input." << endl;
            return 1;
        }

        cout << "Choose your starting room (1-4): ";

        if (!(cin >> playerRoom))
        {
            cout << "Invalid room input." << endl;
            return 1;
        }

        if (playerFloor < 1 || playerFloor > NUM_FLOORS ||
            playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR)
        {
            cout << "Invalid starting position!" << endl;
            return 1;
        }

        cout << endl;
        cout << "Starting a new game!" << endl;
    }
    else if (choice == 2)
    {
        if (!loadGameStateFromFile(saveFile,
                                   playerFloor,
                                   playerRoom,
                                   energy,
                                   time,
                                   score,
                                   inventory,
                                   inventoryCount,
                                   objectives,
                                   emergencyTripsLeft,
                                   roomEntities,
                                   entityCounts))
        {
            cout << "No valid saved game found!" << endl;
            return 1;
        }

        cout << endl;
        cout << "Saved game loaded successfully!" << endl;
    }
    else if (choice == 3)
    {
        cout << "Goodbye!" << endl;
        return 0;
    }
    else
    {
        cout << "Invalid choice!" << endl;
        return 1;
    }

    cout << endl;
    cout << "Building map loaded successfully." << endl;
    cout << "Starting position: Floor "
         << playerFloor << ", Room " << playerRoom << endl;

    runSimulation(playerFloor,
                  playerRoom,
                  energy,
                  time,
                  score,
                  inventory,
                  inventoryCount,
                  objectives,
                  emergencyTripsLeft,
                  horizontalConn,
                  roomEntities,
                  entityCounts);

    return 0;
}