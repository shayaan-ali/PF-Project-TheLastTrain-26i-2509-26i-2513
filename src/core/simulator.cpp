#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>

using namespace std;


bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational)
{
    char connectionType = CONN_NONE;

    if (!isDirectlyConnected(currentFloor, currentRoom,
                             targetFloor, targetRoom,
                             horizontalConn, connectionType))
    {
        cout << "There is no direct connection to that room." << endl;
        return false;
    }

    if (!canTraverse(targetFloor, targetRoom, connectionType,
                     inventory, inventoryCount,
                     emergencyTripsLeft, lift2Operational))
    {
        cout << "You cannot use this connection yet." << endl;
        return false;
    }

    int energyCost = COST_MOVE_ORDINARY_ENERGY;
    int timeCost = COST_MOVE_ORDINARY_TIME;

    if (connectionType == CONN_WINDOW)
    {
        energyCost = COST_MOVE_WINDOW_ENERGY;
        timeCost = COST_MOVE_WINDOW_TIME;
    }
    else if (connectionType == '1' || connectionType == '2')
    {
        energyCost = COST_MOVE_LIFT_ENERGY;
        timeCost = COST_MOVE_LIFT_TIME;
    }

    if (energy + energyCost < 0 || time + timeCost < 0)
    {
        cout << "Not enough energy or time to move." << endl;
        return false;
    }

    if (connectionType == '2' && !lift2Operational)
    {
        emergencyTripsLeft--;
    }

    applyResourceDelta(energy, time, energyCost, timeCost);

    currentFloor = targetFloor;
    currentRoom = targetRoom;

    cout << "You moved successfully." << endl;

    return true;
}


bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
{
    if (currentFloor < 1 || currentFloor > NUM_FLOORS ||
        currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
    {
        return false;
    }

    if (energy < 1 || time < 1)
    {
        cout << "Not enough energy or time to inspect." << endl;
        return false;
    }

    applyResourceDelta(energy, time,
                       COST_INSPECT_ENERGY, COST_INSPECT_TIME);

    renderRoomDetails(currentFloor, currentRoom,
                      roomEntities, entityCount);

    cout << "Room inspection completed." << endl;

    return true;
}


bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES])
{
    if (currentFloor < 1 || currentFloor > NUM_FLOORS ||
        currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
    {
        return false;
    }

    if (energy < 1 || time < 1)
    {
        cout << "Not enough energy or time to collect an item." << endl;
        return false;
    }

    int itemPosition = -1;

    for (int i = 0; i < entityCount; i++)
    {
        if (roomEntities[currentFloor - 1][currentRoom - 1][i] == itemSymbol)
        {
            itemPosition = i;
            break;
        }
    }

    if (itemPosition == -1)
    {
        cout << "That item is not in this room." << endl;
        return false;
    }

    if (itemSymbol == ENT_CONTROL_PANEL ||
        itemSymbol == ENT_CAT ||
        itemSymbol == ENT_PASSENGER)
    {
        cout << "This is not an item you can collect directly." << endl;
        return false;
    }

    if (!addItem(inventory, inventoryCount, itemSymbol))
    {
        cout << "Your inventory is full." << endl;
        return false;
    }

    for (int i = itemPosition; i < entityCount - 1; i++)
    {
        roomEntities[currentFloor - 1][currentRoom - 1][i] =
            roomEntities[currentFloor - 1][currentRoom - 1][i + 1];
    }

    entityCount--;

    roomEntities[currentFloor - 1][currentRoom - 1][entityCount] = ENT_NONE;

    applyResourceDelta(energy, time,
                       COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);

    if (itemSymbol == ENT_MASTER_KEY)
    {
        objectives[OBJ_MASTER_KEY] = true;
        score += SCORE_KEY_COLLECT;
    }
    else if (itemSymbol == ENT_CLUE_4)
    {
        objectives[OBJ_CLUE_4] = true;
        score += SCORE_CLUE_FOUND;
    }
    else if (itemSymbol == ENT_CLUE_2)
    {
        objectives[OBJ_CLUE_2] = true;
        score += SCORE_CLUE_FOUND;
    }
    else if (itemSymbol == ENT_CLUE_7)
    {
        objectives[OBJ_CLUE_7] = true;
        score += SCORE_CLUE_FOUND;
    }
    else if (itemSymbol == ENT_FUSE)
    {
        objectives[OBJ_FUSE_COLLECTED] = true;
    }
    else if (itemSymbol == ENT_LIFT_PASS)
    {
        objectives[OBJ_LIFT_PASS] = true;
        score += SCORE_LIFT_PASS;
    }
    else if (itemSymbol == ENT_CABINET_TRAIN_KEY)
    {
        objectives[OBJ_TRAIN_KEY] = true;
        score += SCORE_TRAIN_KEY;
    }
    else if (itemSymbol == ENT_CAT_CARRIER)
    {
        objectives[OBJ_CAT_CARRIER] = true;
    }
    else if (itemSymbol == ENT_ENERGY_PACK)
    {
        energy += BONUS_ENERGY_PACK;

        if (energy > MAX_ENERGY)
        {
            energy = MAX_ENERGY;
        }
    }
    else if (itemSymbol == ENT_EMERGENCY_TOOLKIT)
    {
        energy += BONUS_EMERGENCY_TOOLKIT;

        if (energy > MAX_ENERGY)
        {
            energy = MAX_ENERGY;
        }


    }
    else if (itemSymbol == ENT_OBSERVATION_TOKEN)
    {
        energy += BONUS_OBSERVATION_TOKEN;

        if (energy > MAX_ENERGY)
        {
            energy = MAX_ENERGY;
        }
    }

    cout << "Item collected successfully." << endl;

    return true;
}


bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])
{
    if (currentFloor < 1 || currentFloor > NUM_FLOORS ||
        currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR)
    {
        return false;
    }

    if (energy < 1 || time < 1)
    {
        cout << "Not enough energy or time to use an item." << endl;
        return false;
    }

    if (!hasItem(inventory, inventoryCount, itemSymbol))
    {
        cout << "You do not have that item." << endl;
        return false;
    }

    if (itemSymbol == ENT_MASTER_KEY)
    {
        cout << "The Master Key is used automatically at locked doors." << endl;
        return false;
    }

    if (itemSymbol == ENT_FUSE)
    {
        if (currentFloor != 3 || currentRoom != 4)
        {
            cout << "You must be at the Control Panel in Floor 3, Room 4." << endl;
            return false;
        }

        if (!installFuseControlPanel(inventory, inventoryCount,
                                     objectives, score))
        {
            cout << "The Fuse could not be installed." << endl;
            return false;
        }
    }
    else if (itemSymbol == ENT_ENERGY_PACK)
    {
        energy += BONUS_ENERGY_PACK;

        if (energy > MAX_ENERGY)
        {
            energy = MAX_ENERGY;
        }

        removeItem(inventory, inventoryCount, itemSymbol);
    }
    else if (itemSymbol == ENT_EMERGENCY_TOOLKIT)
    {
        energy += BONUS_EMERGENCY_TOOLKIT;

        if (energy > MAX_ENERGY)
        {
            energy = MAX_ENERGY;
        }

        removeItem(inventory, inventoryCount, itemSymbol);
    }
    else if (itemSymbol == ENT_OBSERVATION_TOKEN)
    {
        energy += BONUS_OBSERVATION_TOKEN;

        if (energy > MAX_ENERGY)
        {
            energy = MAX_ENERGY;
        }

        removeItem(inventory, inventoryCount, itemSymbol);
    }
   else if (itemSymbol == ENT_MEDICAL_KIT)
{
    energy += BONUS_ENERGY_PACK;

    if (energy > MAX_ENERGY)
    {
        energy = MAX_ENERGY;
    }

    removeItem(inventory, inventoryCount, itemSymbol);
}
else if (itemSymbol == ENT_CAT_CARRIER)
{
    if (currentFloor != 3 || currentRoom != 3)
    {
        cout << "You must be in Floor 3, Room 3 to secure the cat." << endl;
        return false;
    }

    if (objectives[OBJ_CAT_SECURED])
    {
        cout << "The cat has already been secured." << endl;
        return false;
    }

    objectives[OBJ_CAT_SECURED] = true;

    removeItem(inventory, inventoryCount, itemSymbol);

    cout << "The cat has been secured successfully!" << endl;
}
else
{
    cout << "This item cannot be used right now." << endl;
    return false;
}

    applyResourceDelta(energy, time,
                       COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);

    cout << "Item used successfully." << endl;

    return true;
}


bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
{
    if (currentFloor != 5 || currentRoom != 1)
    {
        cout << "The cabinet is located in Floor 5, Room 1." << endl;
        return false;
    }

    if (objectives[OBJ_CABINET_UNLOCKED])
    {
        cout << "The cabinet is already unlocked." << endl;
        return false;
    }

    if (!verifyCabinetCode(code, objectives))
    {
        cout << "Incorrect code or clues are missing." << endl;
        return false;
    }

    objectives[OBJ_CABINET_UNLOCKED] = true;

    bool keyFound = false;

    for (int i = 0; i < entityCount; i++)
    {
        if (roomEntities[currentFloor - 1][currentRoom - 1][i] == ENT_CABINET_TRAIN_KEY)
        {
            keyFound = true;
            break;
        }
    }

    if (keyFound)
    {
        cout << "The cabinet is unlocked. Collect the Train Key." << endl;
    }

    score += SCORE_CABINET_UNLOCK;

    cout << "Cabinet unlocked successfully." << endl;

    return true;
}


bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
    if (energy <= 0 || time <= 0)
    {
        return true;
    }

    if (objectives[OBJ_MISSION_WON] || objectives[OBJ_MISSION_FAILED])
    {
        return true;
    }

    return false;
}


void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    int choice;
    int targetFloor;
    int targetRoom;
    char itemSymbol;
    char code[10];
    bool running = true;

    while (running)
    {
        cout << endl;
        cout << "========================================" << endl;
        cout << "             THE LAST TRAIN             " << endl;
        cout << "========================================" << endl;

        renderAsciiBuilding(playerFloor, playerRoom);

        renderDashboard(playerFloor, playerRoom, energy, time, score,
                        inventory, inventoryCount, emergencyTripsLeft);

        

        cout << endl;
        cout << "1. Move" << endl;
        cout << "2. Inspect Room" << endl;
        cout << "3. Collect Item" << endl;
        cout << "4. Use Item" << endl;
        cout << "5. Unlock Cabinet" << endl;
        cout << "6. Save Game" << endl;
        cout << "7. Quit Game" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input. Game stopped." << endl;
            break;
        }

        if (choice == 1)
        {
            cout << "Enter target floor and room: ";

            if (!(cin >> targetFloor >> targetRoom))
            {
                cout << "Invalid input. Game stopped." << endl;
                break;
            }

            handleMoveCommand(targetFloor, targetRoom,
                              playerFloor, playerRoom,
                              energy, time,
                              horizontalConn,
                              inventory, inventoryCount,
                              emergencyTripsLeft,
                              objectives[OBJ_LIFT2_ACTIVE]);
        }
        else if (choice == 2)
        {
            handleInspectCommand(playerFloor, playerRoom,
                                 energy, time,
                                 roomEntities,
                                 entityCounts[playerFloor - 1][playerRoom - 1],
                                 objectives, score);
        }
        else if (choice == 3)
        {
            cout << "Enter item symbol to collect: ";
            cin >> itemSymbol;

            handleCollectCommand(itemSymbol, playerFloor, playerRoom,
                                 energy, time, score,
                                 roomEntities,
                                 entityCounts[playerFloor - 1][playerRoom - 1],
                                 inventory, inventoryCount,
                                 objectives);
        }
        else if (choice == 4)
        {
            cout << "Enter item symbol to use: ";
            cin >> itemSymbol;

            handleUseCommand(itemSymbol, playerFloor, playerRoom,
                             energy, time, score,
                             inventory, inventoryCount,
                             objectives);
        }
        else if (choice == 5)
        {
            cout << "Enter the three-digit cabinet code: ";
            cin >> code;

            handleUnlockCabinetCommand(code,
                                       playerFloor, playerRoom,
                                       objectives, score,
                                       roomEntities,
                                       entityCounts[playerFloor - 1][playerRoom - 1]);
        }
        else if (choice == 6)
        {
            if (saveGameStateToFile("out/savegame.txt",
                                    playerFloor, playerRoom,
                                    energy, time, score,
                                    inventory, inventoryCount,
                                    objectives, emergencyTripsLeft,
                                    roomEntities, entityCounts))
            {
                cout << "Game saved successfully." << endl;
            }
            else
            {
                cout << "Could not save the game." << endl;
            }
        }
        else if (choice == 7)
        {
            running = false;
        }
        else
        {
            cout << "Invalid choice. Try again." << endl;
        }

        if (energy <= 0 || time <= 0)
        {
            objectives[OBJ_MISSION_FAILED] = true;
            cout << "Mission failed. You ran out of energy or time." << endl;
            running = false;
        }

        if (objectives[OBJ_TRAIN_KEY] &&
            objectives[OBJ_PASSENGER_RESCUED] &&
            objectives[OBJ_CAT_SECURED] &&
            objectives[OBJ_FUSE_INSTALLED] &&
            playerFloor == 1 && playerRoom == 4)
        {
            objectives[OBJ_TRAIN_PREPARED] = true;
            objectives[OBJ_MISSION_WON] = true;
            score += SCORE_PREPARE_TRAIN;
            score += SCORE_MISSION_VICTORY;

            cout << "Congratulations! You have completed the mission." << endl;
            running = false;
        }
    }

    bool victory = objectives[OBJ_MISSION_WON];

    writeGameSummaryReport("out/game_summary.txt",
                           score, energy, time,
                           objectives, victory);

    cout << endl;
    cout << "Game ended." << endl;
    cout << "Final Score: " << score << endl;
}