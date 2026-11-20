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
    for (int i=0;i<17;i++){
     {if (!file.getline(line[i], MAX_LINE_LEN)) 
        {cout << "Error: Could not read line " << i+1 << " from " << filename << "\n";
        return false;}}
        int k=0, z=0,counter_z=1;
    for (int i=0 ;i<17;i++)
        for(int j=0;line[i][j]!='\0';j++){
            if(line[i][j]== 'D'||line[i][j]== 'W'||
               line[i][j]== 'L'|| 
               line[i][j]== '#'){
        
            

               
            horizontalConn[k][z]=line[i][j];
            z++;
            counter_z++;}
            
            if (counter_z==4||counter_z==7 || counter_z==10 || counter_z==13){
             k++;
                z = 0;
        }}}
        file.close();
        return true;}
    int main() {
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR];

    bool result = loadBuildingMap(
        "data/building.txt",
        horizontalConn,
        roomEntities,
        entityCounts
    );

    if (result) {
        cout << "\n===== HORIZONTAL CONNECTIONS =====\n";

        for (int i = 0; i < NUM_FLOORS; i++) {
            cout << "Floor " << i + 1 << ": ";

            for (int j = 0; j < ROOMS_PER_FLOOR - 1; j++) {
                cout << horizontalConn[i][j] << " ";
            }
            cout<<endl;
        }
    }
return 0;
}
        
 