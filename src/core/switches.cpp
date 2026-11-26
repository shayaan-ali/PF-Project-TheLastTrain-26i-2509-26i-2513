#include "switches.h"


bool canUseLift1(int fromFloor, int toFloor)
{
    if ((fromFloor == 1 && toFloor == 2) ||
        (fromFloor == 2 && toFloor == 1))
    {
        return true;
    }

    return false;
}


bool canUseLift2(int fromFloor, int toFloor,
                 bool lift2Operational, int emergencyTripsLeft)
{
    if (lift2Operational)
    {
        if ((fromFloor == 2 && toFloor == 4) ||
            (fromFloor == 4 && toFloor == 2) ||
            (fromFloor == 2 && toFloor == 5) ||
            (fromFloor == 5 && toFloor == 2) ||
            (fromFloor == 4 && toFloor == 5) ||
            (fromFloor == 5 && toFloor == 4))
        {
            return true;
        }
    }

    if (emergencyTripsLeft > 0)
    {
        if ((fromFloor == 2 && toFloor == 4) ||
            (fromFloor == 4 && toFloor == 2) ||
            (fromFloor == 2 && toFloor == 5) ||
            (fromFloor == 5 && toFloor == 2) ||
            (fromFloor == 4 && toFloor == 5) ||
            (fromFloor == 5 && toFloor == 4))
        {
            return true;
        }
    }

    return false;
}


bool unlockFloor3Door(
    const char inventory[MAX_INVENTORY_CAPACITY],
    int inventoryCount)
{
    for (int i = 0; i < inventoryCount; i++)
    {
        if (inventory[i] == ENT_MASTER_KEY)
        {
            return true;
        }
    }

    return false;
}


bool installFuseControlPanel(
    char inventory[MAX_INVENTORY_CAPACITY],
    int& inventoryCount,
    bool objectives[NUM_OBJECTIVES],
    int& score)
{
    if (objectives[OBJ_FUSE_INSTALLED])
    {
        return false;
    }

    int fusePosition = -1;

    for (int i = 0; i < inventoryCount; i++)
    {
        if (inventory[i] == ENT_FUSE)
        {
            fusePosition = i;
            break;
        }
    }

    if (fusePosition == -1)
    {
        return false;
    }

    for (int i = fusePosition; i < inventoryCount - 1; i++)
    {
        inventory[i] = inventory[i + 1];
    }

    inventoryCount--;
    inventory[inventoryCount] = ENT_NONE;

    objectives[OBJ_FUSE_INSTALLED] = true;
    objectives[OBJ_LIFT2_ACTIVE] = true;

    score = score + SCORE_INSTALL_FUSE;

    return true;
}


bool verifyCabinetCode(
    const char* enteredCode,
    const bool objectives[NUM_OBJECTIVES])
{
    if (enteredCode == nullptr)
    {
        return false;
    }

    if (!objectives[OBJ_CLUE_4] ||
        !objectives[OBJ_CLUE_2] ||
        !objectives[OBJ_CLUE_7])
    {
        return false;
    }

    if (enteredCode[0] == '4' &&
        enteredCode[1] == '2' &&
        enteredCode[2] == '7' &&
        enteredCode[3] == '\0')
    {
        return true;
    }

    return false;
}