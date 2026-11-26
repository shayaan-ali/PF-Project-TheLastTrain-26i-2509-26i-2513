#include "physics.h"
#include "util.h"


bool isDirectlyConnected(
    int fromF,
    int fromR,
    int toF,
    int toR,
    const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
    char& outConnType)
{
    outConnType = CONN_NONE;

    if (fromF < 1 || fromF > NUM_FLOORS ||
        toF < 1 || toF > NUM_FLOORS ||
        fromR < 1 || fromR > ROOMS_PER_FLOOR ||
        toR < 1 || toR > ROOMS_PER_FLOOR)
    {
        return false;
    }

    int floorDifference = fromF - toF;
    int roomDifference = fromR - toR;

    if (floorDifference == 0 && roomDifference == 1)
    {
        outConnType = horizontalConn[fromF - 1][toR - 1];
        return outConnType != CONN_NONE;
    }

    if (floorDifference == 0 && roomDifference == -1)
    {
        outConnType = horizontalConn[fromF - 1][fromR - 1];
        return outConnType != CONN_NONE;
    }

    if (fromR == 2 && toR == 2 &&
        ((fromF == 1 && toF == 2) ||
         (fromF == 2 && toF == 1)))
    {
        outConnType = '1';
        return true;
    }

    if (fromR == 3 && toR == 3 &&
        ((fromF == 1 && toF == 2) ||
         (fromF == 2 && toF == 1)))
    {
        outConnType = '1';
        return true;
    }

    if (fromR == 1 && toR == 1 &&
        ((fromF == 1 && toF == 2) ||
         (fromF == 2 && toF == 1) ||
         (fromF == 2 && toF == 3) ||
         (fromF == 3 && toF == 2) ||
         (fromF == 4 && toF == 5) ||
         (fromF == 5 && toF == 4)))
    {
        outConnType = 'S';
        return true;
    }

   if (fromR == 4 && toR == 4 &&
    ((fromF == 2 && toF == 4) ||
     (fromF == 4 && toF == 2) ||
     (fromF == 2 && toF == 5) ||
     (fromF == 5 && toF == 2) ||
     (fromF == 4 && toF == 5) ||
     (fromF == 5 && toF == 4)))
{
    outConnType = '2';
    return true;
}

    return false;
}


bool canTraverse(
    int targetFloor,
    int targetRoom,
    char connType,
    const char inventory[MAX_INVENTORY_CAPACITY],
    int inventoryCount,
    int emergencyTripsLeft,
    bool lift2Operational)
{
    if (targetFloor < 1 || targetFloor > NUM_FLOORS ||
        targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR)
    {
        return false;
    }

    if (connType == CONN_DOOR ||
        connType == CONN_WINDOW ||
        connType == '1' ||
        connType == 'S')
    {
        return true;
    }

    if (connType == CONN_LOCKED_DOOR)
    {
        return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
    }

    if (connType == '#')
    {
        return false;
    }

    if (connType == '2')
    {
        if (lift2Operational)
        {
            return true;
        }

        if (hasItem(inventory, inventoryCount, ENT_EMERGENCY_CARD) &&
            emergencyTripsLeft > 0)
        {
            return true;
        }

        return false;
    }

    return false;
}


void applyResourceDelta(
    int& energy,
    int& time,
    int deltaEnergy,
    int deltaTime)
{
    energy = clampInt(energy + deltaEnergy, 0, MAX_ENERGY);
    time = clampInt(time + deltaTime, 0, MAX_TIME);
}


void applyScoreDelta(int& score, int deltaScore)
{
    score = score + deltaScore;

    if (score < 0)
    {
        score = 0;
    }
}


bool hasItem(
    const char inventory[MAX_INVENTORY_CAPACITY],
    int inventoryCount,
    char itemSymbol)
{
    for (int i = 0; i < inventoryCount; i++)
    {
        if (inventory[i] == itemSymbol)
        {
            return true;
        }
    }

    return false;
}


bool addItem(
    char inventory[MAX_INVENTORY_CAPACITY],
    int& inventoryCount,
    char itemSymbol)
{
    if (inventoryCount >= MAX_INVENTORY_CAPACITY)
    {
        return false;
    }

    if (hasItem(inventory, inventoryCount, itemSymbol))
    {
        return false;
    }

    inventory[inventoryCount] = itemSymbol;
    inventoryCount++;

    return true;
}


bool removeItem(
    char inventory[MAX_INVENTORY_CAPACITY],
    int& inventoryCount,
    char itemSymbol)
{
    for (int i = 0; i < inventoryCount; i++)
    {
        if (inventory[i] == itemSymbol)
        {
            for (int j = i; j < inventoryCount - 1; j++)
            {
                inventory[j] = inventory[j + 1];
            }

            inventoryCount--;
            inventory[inventoryCount] = ENT_NONE;

            return true;
        }
    }

    return false;
}