#include "switches.h"
#include "util.h"
#include "physics.h"


// Door lock mechanics, lifts, and cabinet verification without structures
bool canUseLift1(int fromFloor, int toFloor){
    if (fromFloor==1 && toFloor==2){
        return true;
    }
    else if (fromFloor==2 && toFloor==1){
        return true;
    }
    return false;
}
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft){
    if (fromFloor==2 && toFloor==4 && lift2Operational){
        return true;
    }
    else if (fromFloor==2 && toFloor==5 && lift2Operational ){
        return true;
    }
    else if (fromFloor==4 && toFloor==2 && lift2Operational){
        return true;
    }
    else if (fromFloor==4 && toFloor==5 && lift2Operational){
        return true;
    }
    else if (fromFloor==5 && toFloor==2 && lift2Operational){
        return true;
    }
    else if (fromFloor==5 && toFloor==4 && lift2Operational){
        return true;
    }
    else if (fromFloor==2 && toFloor==4 &&(emergencyTripsLeft>0) && (!lift2Operational) ){
        return true;
    }
    else if (fromFloor==2 && toFloor==5 &&(emergencyTripsLeft>0)&& (!lift2Operational)){
        return true;
    }
    else if (fromFloor==4 && toFloor==2 &&(emergencyTripsLeft>0)&& (!lift2Operational)){
        return true;
    }
    else if (fromFloor==4 && toFloor==5 &&(emergencyTripsLeft>0)&& (!lift2Operational)){
        return true;
    }
    else if (fromFloor==5 && toFloor==2 &&(emergencyTripsLeft>0)&& (!lift2Operational)){
        return true;
    }
    else if (fromFloor==5 && toFloor==4 && (emergencyTripsLeft>0)&& (!lift2Operational)){
        return true;}
    return false;
}

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount){
    if (hasItem(inventory,inventoryCount,'<')){
        return true;
    }
    return false;
}

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                             bool objectives[NUM_OBJECTIVES], int& score){
                                
                                if(hasItem(inventory,inventoryCount,'*')){
                                    removeItem(inventory,inventoryCount,'*');
                                    objectives[7]=true;
                                    applyScoreDelta(score,20);
                                    return true;
                                }
                                return false;
                             }
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]);