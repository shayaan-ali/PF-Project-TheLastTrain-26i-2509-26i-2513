#include <iostream>
#include <fstream>
#include "level.h"
#include "util.h"
using namespace std;
<<<<<<< HEAD
=======
 
bool loadBuildingMap(const char* filename, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                 char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                 int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open " << filename << "\n";
        return false;
    
    }
    for (int i = 0; i < NUM_FLOORS; i++) {
    for (int j = 0; j < ROOMS_PER_FLOOR - 1; j++) {
        horizontalConn[i][j] = '\0';
    }
}
    char line[17][MAX_LINE_LEN];
    for (int i=0;i<17;i++)
     {if (!file.getline(line[i], MAX_LINE_LEN)) 
        {cout << "Error: Could not read line " << i+1 << " from " << filename << "\n";
        return false;}}
        
    
        for (int i = 0; i < NUM_FLOORS; i++) {
    for (int j = 0; j < ROOMS_PER_FLOOR ; j++) {
        for (int k = 0; k < MAX_ENTITIES_PER_ROOM; k++) {
            roomEntities[i][j][k] = '\0';
        }
    }}   
     for (int i = 0; i < NUM_FLOORS; i++) {
    for (int j = 0; j < ROOMS_PER_FLOOR ; j++) {
        entityCounts[i][j] = 0;
    }}

               int k=NUM_FLOORS-1;
        int z=0;
    for (int i=0;i<46;i++){
        
        if (i == 2 || i == 5 || i == 8 ||
            i == 11 || i == 14){
        for(int j=0;line[i][j]!='\0';j++){
                                                                                        
            if(line[i][j]== 'D'||line[i][j]== 'W'||
               line[i][j]== 'L'|| 
               line[i][j]== '#'){
            if (line[i][j+1]=='1'){
                horizontalConn[k][z]='\0';
                z++;
            }
            else if (line[i][j]=='L' && line[i][j+1]=='2'){
                j++;
            }
            else if (k>=0 && k<NUM_FLOORS && z>=0 && z<ROOMS_PER_FLOOR-1){   
            horizontalConn[k][z]=line[i][j];
            z++;
            }
            
            if (z==ROOMS_PER_FLOOR-1){
             k--;
             z=0;}}
            }
        }
    }
    int p=NUM_FLOORS-1;
    int q=0;
    for(int i=3;i<17;i+=3)
    {int r = 0;
    
        for(int j=8;line[i][j]!='\0';j++)
           { if (line[i][j]=='<' ||
                line[i][j]==')' ||
                line[i][j]=='*' ||
                line[i][j]=='$' ||
                line[i][j]=='%' ||
                line[i][j]=='&' ||
                line[i][j]=='@' ||
                line[i][j]=='!' ||
                line[i][j]=='^' ||
                line[i][j]=='~' ||
                line[i][j]=='\\' ||
                line[i][j]=='4' ||
                line[i][j]==';' ||
                line[i][j]=='(' ||
                line[i][j]=='2' ||
                line[i][j]=='7' )
                {if (p>=0 &&  p<NUM_FLOORS && q<ROOMS_PER_FLOOR && q>=0 && r < MAX_ENTITIES_PER_ROOM) {
                    roomEntities[p][q][r] = line[i][j];
                  r++;
                entityCounts[p][q]++;}}

                  if ((j==20 || j==33 || j==46)){q++;
                        r = 0;}}
                    
                q=0;r=0;
                p--;}

                    file.close();
        return true;}
bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
{
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open " << filename << "\n";
        return false;
    }

    playerFloor = 0;
    playerRoom = 0;
    energy = 0;
    time = 0;
    score = 0;
    inventoryCount = 0;
    emergencyTripsLeft = 3;

    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++) {
        inventory[i] = '\0';
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++) {
        objectives[i] = false;
    }

    int cluesCollected = 0;

    char line[MAX_LINE_LEN];

    while (file.getline(line, MAX_LINE_LEN)) {

        int colon_pos = -1;

        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == ':') {
                colon_pos = i;
                break;
            }
        }

        if (colon_pos == -1) {
            continue;
        }

        int i = colon_pos + 1;

        while (line[i] == ' ') {
            i++;
        }
        if (line[i] >= '0' && line[i] <= '9') {

            int value = 0;

            while (line[i] >= '0' && line[i] <= '9') {
                value = value * 10 + (line[i] - '0');
                i++;
            }

            if (line[0] == 'I' && line[8] == 'E') {
                energy = value;
            }
            else if (line[0] == 'I' && line[8] == 'T') {
                time = value;
            }
            else if (line[0] == 'I' && line[8] == 'S') {
                score = value;
            }

            continue;
        }

        
        bool isYes = (line[i] == 'Y');

        if (line[0] == 'P' && line[1] == 'A') {
            objectives[0] = isYes;
        }
        else if (line[0] == 'C' && line[1] == 'A' && line[2] == 'T') {
            objectives[1] = isYes;
        }
        else if (line[0] == 'C' && line[1] == 'L') {
            cluesCollected = (line[i] == 'N') ? 0 : 1;
        }
        else if (line[0] == 'C' && line[1] == 'A' && line[2] == 'B') {
            objectives[2] = isYes;
        }
        else if (line[0] == 'T' && line[1] == 'R' && line[5] == 'K') {
            objectives[3] = isYes;
        }
        else if (line[0] == 'F') {
            objectives[4] = isYes;
        }
        else if (line[0] == 'L') {
            objectives[5] = isYes;
        }
        else if (line[0] == 'T' && line[1] == 'R' && line[5] == 'P') {
            objectives[6] = isYes;
        }
        else if (line[0] == 'P' && line[1] == 'L') {
            objectives[7] = isYes;
        }
    }

    file.close();

    if (energy < 0 || energy > 100 ||
        time < 0 || time > 100 ||
        score < 0 ||
        inventoryCount < 0 ||
        inventoryCount > MAX_INVENTORY_CAPACITY ||
        emergencyTripsLeft < 0) {
        return false;
    }

    return true;
}

const char* getEntityName(char entitySymbol){

    switch (entitySymbol) {
        case ENT_MASTER_KEY: return "Master Key";
        case ENT_ENERGY_PACK: return "Energy Pack";
        case ENT_EMERGENCY_TOOLKIT: return "Emergency Toolkit";
        case ENT_CLUE_4: return "Clue Digit 4";
        case ENT_FUSE: return "Fuse";
        case ENT_CAT: return "Stranded Cat";
        case ENT_CONTROL_PANEL: return "Control Panel Terminal";
        case ENT_LIFT_PASS: return "Lift Pass";
        case ENT_PASSENGER: return "Stranded Passenger";
        case ENT_MEDICAL_KIT: return "Medical Kit";
        case ENT_EMERGENCY_CARD: return "Emergency Access Card";
        case ENT_CLUE_2: return "Clue Digit 2";
        case ENT_CLUE_7: return "Clue Digit 7";
        case ENT_CABINET_TRAIN_KEY: return "Cabinet / Train Key";
        case ENT_CAT_CARRIER: return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN: return "Observation Token";
        default: return "Unknown Entity";
    }
    
}

bool validateStartingRoom(int startFloor, int startRoom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
    if(startFloor < 1 || startFloor > NUM_FLOORS || startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
    {
        return false;
    }

bool visited[20] = {false};
int queue[20];
int front = 0;
int end = 0;
queue[end] = 0;
end++;
visited[0] = true;
while(front < end)
    {
    int current_room = queue[front];
    front++;
    int floorNum = current_room / ROOMS_PER_FLOOR;
    int roomNum = current_room % ROOMS_PER_FLOOR;
    int next_room;

    if(roomNum > 0)
        {
        char connection = horizontalConn[floorNum][roomNum - 1];
        if(connection == 'D' || connection == 'W')
            {
            next_room = current_room - 1;
            if(visited[next_room] == false)
                {
                visited[next_room] = true;
                queue[end] = next_room;
                end++;
                }
            }
        }

        if(roomNum < ROOMS_PER_FLOOR - 1)
        {char connection = horizontalConn[floorNum][roomNum];
        if(connection == 'D' || connection == 'W')
            {
            next_room = current_room + 1;
            if(visited[next_room] == false)
        {
        visited[next_room] = true;
        queue[end] = next_room;
        end++;
        }}}

        if(current_room == 0 && visited[4] == false)
        {
        visited[4] = true;
        queue[end] = 4;
        end++;
        }

        if(current_room == 4 && visited[0] == false)
        {
        visited[0] = true;
        queue[end] = 0;
        end++;
        }

        if(current_room == 4 && visited[8] == false)
        {
        visited[8] = true;
        queue[end] = 8;
        end++;
        }

        if(current_room == 8 && visited[4] == false)
        {
        visited[4] = true;
        queue[end] = 4;
        end++;
        }

        if(current_room == 12 && visited[16] == false)
        {
        visited[16] = true;
        queue[end] = 16;
        end++;
        }

        if(current_room == 16 && visited[12] == false)
        {
        visited[12] = true;
        queue[end] = 12;
        end++;
        }

        if(current_room == 1 && visited[5] == false)
        {
        visited[5] = true;
        queue[end] = 5;
        end++;
        }

        if(current_room == 5 && visited[1] == false)
        {
        visited[1] = true;
        queue[end] = 1;
        end++;
        }

        if(current_room == 2 && visited[6] == false)
        {
        visited[6] = true;
        queue[end] = 6;
        end++;
        }

        if(current_room == 6 && visited[2] == false)
        {
        visited[2] = true;
        queue[end] = 2;
        end++;
        }
    }

    int targetRoom = (startFloor - 1) * ROOMS_PER_FLOOR + (startRoom - 1);

    return visited[targetRoom];
}


>>>>>>> 5665393921b231a9f6deb57a8613e3f6941b8b93
