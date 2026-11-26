#include "viewer_iface.h"
#include "util.h"
#include <iostream>

using namespace std;


void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft)
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "              PLAYER STATUS             " << endl;
    cout << "========================================" << endl;

    cout << "Current Floor: " << playerFloor << endl;
    cout << "Current Room: " << playerRoom << endl;
    cout << "Energy: " << energy << endl;
    cout << "Time Left: " << time << endl;
    cout << "Score: " << score << endl;
    cout << "Emergency Lift Trips: " << emergencyTripsLeft << endl;

    cout << endl;
    cout << "Inventory: ";

    if (inventoryCount == 0)
    {
        cout << "Empty";
    }
    else
    {
        for (int i = 0; i < inventoryCount; i++)
        {
            cout << inventory[i] << " ";
        }
    }

    cout << endl;
    cout << "========================================" << endl;
}


void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount)
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "             ROOM INFORMATION           " << endl;
    cout << "========================================" << endl;

    cout << "Floor: " << floor << endl;
    cout << "Room: " << room << endl;

    if (floor < 1 || floor > NUM_FLOORS ||
        room < 1 || room > ROOMS_PER_FLOOR)
    {
        cout << "Invalid room." << endl;
        return;
    }

    if (entityCount <= 0)
    {
        cout << "No items or characters in this room." << endl;
    }
    else
    {
        cout << "Items and characters: ";

        for (int i = 0; i < entityCount && i < MAX_ENTITIES_PER_ROOM; i++)
        {
            char symbol = roomEntities[floor - 1][room - 1][i];

            if (symbol != ENT_NONE)
            {
                cout << symbol << " ";
            }
        }

        cout << endl;
    }

    cout << "========================================" << endl;
}


void renderAsciiBuilding(int playerFloor, int playerRoom)
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "              BUILDING MAP              " << endl;
    cout << "========================================" << endl;

    for (int floor = NUM_FLOORS; floor >= 1; floor--)
    {
        cout << "Floor " << floor << ": ";

        for (int room = 1; room <= ROOMS_PER_FLOOR; room++)
        {
            if (floor == playerFloor && room == playerRoom)
            {
                cout << "[X]";
            }
            else
            {
                cout << "[ " << room << " ]";
            }

            if (room < ROOMS_PER_FLOOR)
            {
                cout << "---";
            }
        }

        cout << endl;
    }

    cout << endl;
    cout << "P = Your current position" << endl;
    cout << "========================================" << endl;
}


void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "            OBJECTIVES CHECKLIST        " << endl;
    cout << "========================================" << endl;

    if (objectives[OBJ_MASTER_KEY])
    {
        cout << "[X] Master Key collected" << endl;
    }
    else
    {
        cout << "[ ] Master Key collected" << endl;
    }

    if (objectives[OBJ_CLUE_4])
    {
        cout << "[X] Clue 4 collected" << endl;
    }
    else
    {
        cout << "[ ] Clue 4 collected" << endl;
    }

    if (objectives[OBJ_CLUE_2])
    {
        cout << "[X] Clue 2 collected" << endl;
    }
    else
    {
        cout << "[ ] Clue 2 collected" << endl;
    }

    if (objectives[OBJ_CLUE_7])
    {
        cout << "[X] Clue 7 collected" << endl;
    }
    else
    {
        cout << "[ ] Clue 7 collected" << endl;
    }

    if (objectives[OBJ_CABINET_UNLOCKED])
    {
        cout << "[X] Cabinet unlocked" << endl;
    }
    else
    {
        cout << "[ ] Cabinet unlocked" << endl;
    }

    if (objectives[OBJ_TRAIN_KEY])
    {
        cout << "[X] Train Key collected" << endl;
    }
    else
    {
        cout << "[ ] Train Key collected" << endl;
    }

    if (objectives[OBJ_FUSE_COLLECTED])
    {
        cout << "[X] Fuse collected" << endl;
    }
    else
    {
        cout << "[ ] Fuse collected" << endl;
    }

    if (objectives[OBJ_FUSE_INSTALLED])
    {
        cout << "[X] Fuse installed" << endl;
    }
    else
    {
        cout << "[ ] Fuse installed" << endl;
    }

    if (objectives[OBJ_LIFT_PASS])
    {
        cout << "[X] Lift Pass collected" << endl;
    }
    else
    {
        cout << "[ ] Lift Pass collected" << endl;
    }

    if (objectives[OBJ_LIFT2_ACTIVE])
    {
        cout << "[X] Lift 2 activated" << endl;
    }
    else
    {
        cout << "[ ] Lift 2 activated" << endl;
    }

    if (objectives[OBJ_PASSENGER_RESCUED])
    {
        cout << "[X] Passenger rescued" << endl;
    }
    else
    {
        cout << "[ ] Passenger rescued" << endl;
    }

    if (objectives[OBJ_CAT_CARRIER])
    {
        cout << "[X] Cat Carrier collected" << endl;
    }
    else
    {
        cout << "[ ] Cat Carrier collected" << endl;
    }

    if (objectives[OBJ_CAT_SECURED])
    {
        cout << "[X] Cat secured" << endl;
    }
    else
    {
        cout << "[ ] Cat secured" << endl;
    }

    if (objectives[OBJ_TRAIN_PREPARED])
    {
        cout << "[X] Train prepared" << endl;
    }
    else
    {
        cout << "[ ] Train prepared" << endl;
    }

    if (objectives[OBJ_MISSION_WON])
    {
        cout << "[X] Mission completed" << endl;
    }
    else
    {
        cout << "[ ] Mission completed" << endl;
    }

    if (objectives[OBJ_MISSION_FAILED])
    {
        cout << "[X] Mission failed" << endl;
    }
    else
    {
        cout << "[ ] Mission failed" << endl;
    }

    cout << "========================================" << endl;
}