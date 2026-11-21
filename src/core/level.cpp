#include "level.h"
#include "util.h"
#include <iostream>
#include <fstream>
using namespace std;
 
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


int main() {

    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1] = {};

    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {};

    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = {};

    bool result = loadBuildingMap(
        "data/building.txt",
        horizontalConn,
        roomEntities,
        entityCounts
    );

    if (!result) {
        cout << "Failed to load building map.\n";
        return 1;
    }

    cout << "\n========== ROOM ENTITIES AND COUNTS ==========\n";

    for (int i = NUM_FLOORS - 1; i >= 0; i--) {

        cout << "\nFLOOR " << i + 1 << "\n";

        for (int j = 0; j < ROOMS_PER_FLOOR; j++) {

            cout << "Room " << j + 1 << endl;

            cout << "Entity Count: " << entityCounts[i][j] << endl;

            cout << "Entities: ";

            if (entityCounts[i][j] == 0) {
                cout << "EMPTY";
            }
            else {
                for (int k = 0; k < entityCounts[i][j]; k++) {
                    cout << roomEntities[i][j][k] << " ";
                }
            }

            cout << "\n------------------------\n";
        }
    }

    return 0;
}