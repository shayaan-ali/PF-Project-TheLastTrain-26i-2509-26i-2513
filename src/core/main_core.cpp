#include "simulator.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include <iostream>

using namespace std;

int main()
{
    int playerFloor;
    int playerRoom;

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

    if (!loadBuildingMap(mapFile,
                         horizontalConn,
                         roomEntities,
                         entityCounts))
    {
        cout << "Error: Could not load building map." << endl;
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

    cout << "========================================" << endl;
    cout << "             THE LAST TRAIN             " << endl;
    cout << "========================================" << endl;

    cout << "Choose your starting floor (1-5): ";
    cin >> playerFloor;

    cout << "Choose your starting room (1-4): ";
    cin >> playerRoom;

    if (playerFloor < 1 || playerFloor > NUM_FLOORS ||
        playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR)
    {
        cout << "Invalid starting position!" << endl;
        return 1;
    }

    cout << endl;
    cout << "Building map loaded successfully." << endl;
    cout << "Game initialized successfully!" << endl;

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

