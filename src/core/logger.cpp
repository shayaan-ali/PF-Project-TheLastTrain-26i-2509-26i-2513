#include "logger.h"
#include <iostream>
#include <fstream>

using namespace std;


bool saveGameStateToFile(
    const char* filename,
    int playerFloor, int playerRoom,
    int energy, int time, int score,
    const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
    const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
    const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ofstream file(filename);

    if (!file)
    {
        return false;
    }

    file << playerFloor << endl;
    file << playerRoom << endl;
    file << energy << endl;
    file << time << endl;
    file << score << endl;
    file << inventoryCount << endl;
    file << emergencyTripsLeft << endl;

    for (int i = 0; i < inventoryCount; i++)
    {
        file << static_cast<int>(inventory[i]) << endl;
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        file << objectives[i] << endl;
    }

    for (int floor = 0; floor < NUM_FLOORS; floor++)
    {
        for (int room = 0; room < ROOMS_PER_FLOOR; room++)
        {
            file << entityCounts[floor][room] << endl;

            for (int i = 0; i < entityCounts[floor][room]; i++)
            {
                file << static_cast<int>(roomEntities[floor][room][i]) << endl;
            }
        }
    }

    file.close();

    return true;
}


bool loadGameStateFromFile(
    const char* filename,
    int& playerFloor, int& playerRoom,
    int& energy, int& time, int& score,
    char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
    bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ifstream file(filename);

    if (!file)
    {
        return false;
    }

    file >> playerFloor;
    file >> playerRoom;
    file >> energy;
    file >> time;
    file >> score;
    file >> inventoryCount;
    file >> emergencyTripsLeft;

    if (!file)
    {
        return false;
    }

    if (playerFloor < 1 || playerFloor > NUM_FLOORS ||
        playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR ||
        inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY ||
        emergencyTripsLeft < 0)
    {
        return false;
    }

    for (int i = 0; i < inventoryCount; i++)
    {
        int symbol;

        file >> symbol;

        if (!file || symbol < 0 || symbol > 127)
        {
            return false;
        }

        inventory[i] = static_cast<char>(symbol);
    }

    for (int i = inventoryCount; i < MAX_INVENTORY_CAPACITY; i++)
    {
        inventory[i] = ENT_NONE;
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        int value;

        file >> value;

        if (!file || (value != 0 && value != 1))
        {
            return false;
        }

        objectives[i] = (value == 1);
    }

    for (int floor = 0; floor < NUM_FLOORS; floor++)
    {
        for (int room = 0; room < ROOMS_PER_FLOOR; room++)
        {
            file >> entityCounts[floor][room];

            if (!file || entityCounts[floor][room] < 0 ||
                entityCounts[floor][room] > MAX_ENTITIES_PER_ROOM)
            {
                return false;
            }

            for (int i = 0; i < MAX_ENTITIES_PER_ROOM; i++)
            {
                roomEntities[floor][room][i] = ENT_NONE;
            }

            for (int i = 0; i < entityCounts[floor][room]; i++)
            {
                int symbol;

                file >> symbol;

                if (!file || symbol < 0 || symbol > 127)
                {
                    return false;
                }

                roomEntities[floor][room][i] = static_cast<char>(symbol);
            }
        }
    }

    file.close();

    return true;
}


void writeGameSummaryReport(
    const char* filename,
    int score, int remainingEnergy, int remainingTime,
    const bool objectives[NUM_OBJECTIVES], bool victory)
{
    ofstream file(filename);

    if (!file)
    {
        cout << "Could not create the game summary file." << endl;
        return;
    }

    file << "===================================" << endl;
    file << "             GAME SUMMARY          " << endl;
    file << "===================================" << endl;

    if (victory)
    {
        file << "Mission Status: COMPLETED" << endl;
    }
    else
    {
        file << "Mission Status: FAILED" << endl;
    }

    file << "Final Score: " << score << endl;
    file << "Remaining Energy: " << remainingEnergy << endl;
    file << "Remaining Time: " << remainingTime << endl;

    file << endl;
    file << "Objectives:" << endl;

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        file << "Objective " << i + 1 << ": ";

        if (objectives[i])
        {
            file << "Completed";
        }
        else
        {
            file << "Not Completed";
        }

        file << endl;
    }

    file << "===================================" << endl;

    file.close();
}