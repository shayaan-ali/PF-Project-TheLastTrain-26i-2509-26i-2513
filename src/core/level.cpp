#include "level.h"
#include "util.h"

#include <iostream>
#include <fstream>

using namespace std;


const char* getEntityName(char entitySymbol)
{
    if (entitySymbol == ENT_MASTER_KEY)
    {
        return "Master Key";
    }

    if (entitySymbol == ENT_ENERGY_PACK)
    {
        return "Energy Pack";
    }

    if (entitySymbol == ENT_EMERGENCY_TOOLKIT)
    {
        return "Emergency Toolkit";
    }

    if (entitySymbol == ENT_CLUE_4)
    {
        return "Clue Digit 4";
    }

    if (entitySymbol == ENT_FUSE)
    {
        return "Fuse";
    }

    if (entitySymbol == ENT_CAT)
    {
        return "Cat";
    }

    if (entitySymbol == ENT_CONTROL_PANEL)
    {
        return "Control Panel";
    }

    if (entitySymbol == ENT_LIFT_PASS)
    {
        return "Lift Pass";
    }

    if (entitySymbol == ENT_PASSENGER)
    {
        return "Passenger";
    }

    if (entitySymbol == ENT_MEDICAL_KIT)
    {
        return "Medical Kit";
    }

    if (entitySymbol == ENT_EMERGENCY_CARD)
    {
        return "Emergency Access Card";
    }

    if (entitySymbol == ENT_CLUE_2)
    {
        return "Clue Digit 2";
    }

    if (entitySymbol == ENT_CLUE_7)
    {
        return "Clue Digit 7";
    }

    if (entitySymbol == ENT_CABINET_TRAIN_KEY)
    {
        return "Cabinet Train Key";
    }

    if (entitySymbol == ENT_CAT_CARRIER)
    {
        return "Cat Carrier";
    }

    if (entitySymbol == ENT_OBSERVATION_TOKEN)
    {
        return "Observation Token";
    }

    return "Unknown Entity";
}


bool loadBuildingMap(
    const char* filename,
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error opening building file." << endl;
        return false;
    }

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
        {
            horizontalConn[f][r] = CONN_NONE;
        }

        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            entityCounts[f][r] = 0;

            for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++)
            {
                roomEntities[f][r][e] = ENT_NONE;
            }
        }
    }

    char line[MAX_LINE_LEN];

    while (file.getline(line, MAX_LINE_LEN))
    {
        int positions[ROOMS_PER_FLOOR];
        int floorNumber = 0;

        for (int f = 1; f <= NUM_FLOORS; f++)
        {
            bool foundAllRooms = true;

            for (int r = 0; r < ROOMS_PER_FLOOR; r++)
            {
                positions[r] = -1;

                for (int i = 0; line[i] != '\0'; i++)
                {
                    if (line[i] == 'F' &&
                        line[i + 1] == '0' + f &&
                        line[i + 2] == '-' &&
                        line[i + 3] == 'R' &&
                        line[i + 4] == '1' + r)
                    {
                        positions[r] = i;
                        break;
                    }
                }

                if (positions[r] == -1)
                {
                    foundAllRooms = false;
                    break;
                }
            }

            if (foundAllRooms)
            {
                floorNumber = f;
                break;
            }
        }

        if (floorNumber == 0)
        {
            continue;
        }

        int floorIndex = floorNumber - 1;

        for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++)
        {
            int start = positions[r] + 5;
            int end = positions[r + 1];

            for (int i = start; i < end; i++)
            {
                if (line[i] == 'L' && line[i + 1] == '1')
                {
                    horizontalConn[floorIndex][r] = '1';
                    break;
                }

                if (line[i] == 'D' ||
                    line[i] == 'W' ||
                    line[i] == 'L' ||
                    line[i] == '#')
                {
                    horizontalConn[floorIndex][r] = line[i];
                    break;
                }
            }
        }

        if (file.getline(line, MAX_LINE_LEN))
        {
            for (int r = 0; r < ROOMS_PER_FLOOR; r++)
            {
                int start = positions[r];
                int end;

                if (r == ROOMS_PER_FLOOR - 1)
                {
                    end = 70;
                }
                else
                {
                    end = positions[r + 1];
                }

                for (int i = start; i < end; i++)
                {
                    char symbol = line[i];

                    if (symbol == ENT_MASTER_KEY ||
                        symbol == ENT_ENERGY_PACK ||
                        symbol == ENT_EMERGENCY_TOOLKIT ||
                        symbol == ENT_CLUE_4 ||
                        symbol == ENT_FUSE ||
                        symbol == ENT_CAT ||
                        symbol == ENT_CONTROL_PANEL ||
                        symbol == ENT_LIFT_PASS ||
                        symbol == ENT_PASSENGER ||
                        symbol == ENT_MEDICAL_KIT ||
                        symbol == ENT_EMERGENCY_CARD ||
                        symbol == ENT_CLUE_2 ||
                        symbol == ENT_CLUE_7 ||
                        symbol == ENT_CABINET_TRAIN_KEY ||
                        symbol == ENT_CAT_CARRIER ||
                        symbol == ENT_OBSERVATION_TOKEN)
                    {
                        if (entityCounts[floorIndex][r] < MAX_ENTITIES_PER_ROOM)
                        {
                            int count = entityCounts[floorIndex][r];

                            roomEntities[floorIndex][r][count] = symbol;
                            entityCounts[floorIndex][r]++;
                        }
                    }
                }
            }
        }
    }

    file.close();

    return true;
}


bool loadInitialState(
    const char* filename,
    int& playerFloor,
    int& playerRoom,
    int& energy,
    int& time,
    int& score,
    char inventory[MAX_INVENTORY_CAPACITY],
    int& inventoryCount,
    bool objectives[NUM_OBJECTIVES],
    int& emergencyTripsLeft)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error opening initial state file." << endl;
        return false;
    }

    playerFloor = 1;
    playerRoom = 1;

    energy = INITIAL_ENERGY;
    time = INITIAL_TIME;
    score = INITIAL_SCORE;

    inventoryCount = 0;
    emergencyTripsLeft = 3;

    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
    {
        inventory[i] = ENT_NONE;
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        objectives[i] = false;
    }

    char key[40];
    char value[40];

    while (file >> key >> value)
    {
        if (stringEquals(key, "INITIAL_ENERGY:"))
        {
            energy = 0;

            for (int i = 0; value[i] >= '0' && value[i] <= '9'; i++)
            {
                energy = energy * 10 + value[i] - '0';
            }
        }

        else if (stringEquals(key, "INITIAL_TIME:"))
        {
            time = 0;

            for (int i = 0; value[i] >= '0' && value[i] <= '9'; i++)
            {
                time = time * 10 + value[i] - '0';
            }
        }

        else if (stringEquals(key, "INITIAL_SCORE:"))
        {
            score = 0;

            for (int i = 0; value[i] >= '0' && value[i] <= '9'; i++)
            {
                score = score * 10 + value[i] - '0';
            }
        }

        else if (stringEquals(key, "PASSENGER_RESCUED:"))
        {
            objectives[OBJ_PASSENGER_RESCUED] = stringEquals(value, "YES");
        }

        else if (stringEquals(key, "CAT_RESCUED:"))
        {
            objectives[OBJ_CAT_SECURED] = stringEquals(value, "YES");
        }

        else if (stringEquals(key, "CABINET_UNLOCKED:"))
        {
            objectives[OBJ_CABINET_UNLOCKED] = stringEquals(value, "YES");
        }

        else if (stringEquals(key, "TRAIN_KEY_COLLECTED:"))
        {
            objectives[OBJ_TRAIN_KEY] = stringEquals(value, "YES");
        }

        else if (stringEquals(key, "FUSE_INSTALLED:"))
        {
            objectives[OBJ_FUSE_INSTALLED] = stringEquals(value, "YES");
        }

        else if (stringEquals(key, "LIFT_PASS_COLLECTED:"))
        {
            objectives[OBJ_LIFT_PASS] = stringEquals(value, "YES");
        }

        else if (stringEquals(key, "TRAIN_PREPARED:"))
        {
            objectives[OBJ_TRAIN_PREPARED] = stringEquals(value, "YES");
        }
    }

    file.close();

    return true;
}


bool validateStartingRoom(
    int startFloor,
    int startRoom,
    const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
    if (startFloor < 1 || startFloor > NUM_FLOORS)
    {
        return false;
    }

    if (startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
    {
        return false;
    }

    int floorIndex = startFloor - 1;
    int roomIndex = startRoom - 1;

    if (roomIndex > 0)
    {
        char connection = horizontalConn[floorIndex][roomIndex - 1];

        if (connection != CONN_NONE && connection != CONN_SOLID_WALL)
        {
            return true;
        }
    }

    if (roomIndex < ROOMS_PER_FLOOR - 1)
    {
        char connection = horizontalConn[floorIndex][roomIndex];

        if (connection != CONN_NONE && connection != CONN_SOLID_WALL)
        {
            return true;
        }
    }

    return false;
}