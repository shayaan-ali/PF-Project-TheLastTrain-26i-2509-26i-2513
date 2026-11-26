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

if(targetFloor < 1 || targetFloor > NUM_FLOORS || targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR) {
    cout << "Invalid floor or room number." << endl;
    return false;
}
if(targetFloor == currentFloor && targetRoom == currentRoom) {
    cout << "You are already in that room." << endl;
    return false;
}
char outConnType;
if(!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, outConnType)) {
    cout << "No direct connection to the target room." << endl;
    return false;
}
if(!canTraverse(targetFloor, targetRoom, outConnType, inventory, inventoryCount, emergencyTripsLeft, lift2Operational)) {
    cout << "You cannot traverse to the target room due to connection type or missing items." << endl;
    return false;
}
  bool usingLift2 = false;
 if (outConnType == 'E')
 {if (targetRoom == 4 &&
  (targetFloor == 2 || targetFloor == 4 || targetFloor == 5))
 {
  usingLift2 = true; }
 }
if (outConnType == 'D' || outConnType == 'L' ||
 outConnType == 'S')
 { applyResourceDelta(energy, time, -2, -1); }
 else if (outConnType == 'W')
 {applyResourceDelta(energy, time, -3, -2); }
 else if (outConnType == 'E')
 {     applyResourceDelta(energy, time, -4, -3);}
 if (usingLift2 && !lift2Operational)
 {     emergencyTripsLeft--; }
currentFloor = targetFloor;
 currentRoom = targetRoom;
 cout << "Movement successful!" << endl;
 cout << "Current location: Floor " << currentFloor   << ", Room " << currentRoom << endl;
 cout << "Energy remaining: " << energy << endl;
 cout << "Time remaining: " << time << endl;
return true;
}
bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
                          {
 if(currentFloor < 1 || currentFloor > NUM_FLOORS || currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR) {
    cout << "Invalid floor or room number." << endl;
    return false;                     
 cout << "Inspecting room: Floor " << currentFloor << ", Room " << currentRoom << endl;
 if(entitycount<0 || entityCount > MAX_ENTITIES_PER_ROOM) {
    cout << "Invalid entity count." << endl;
    return false;
    }if(entityCount>MAX_ENTITIES_PER_ROOM) {
        entityCount = MAX_ENTITIES_PER_ROOM;
    }
    if{entityCount == 0){
        cout << "The room is empty." << endl;
    } else {
        cout << "Entities in the room: ";
        for(int i = 0; i < entityCount; ++i) {
            cout<< roomEntities[currentFloor - 1][currentRoom - 1][i] << " "<<endl;
        }
        
    }
 applyResourceDelta(energy, time, -1, -1);            
   cout << "Energy remaining: " << energy << endl;
   cout << "Time remaining: " << time << endl;
   return true;
}
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES])
{
if(currentFloor < 1 || currentFloor > NUM_FLOORS || currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR) {
    cout << "Invalid floor or room number." << endl;
    return false;
}
if(entityCount <= 0) {
    cout << "No entities to collect in this room." << endl;
    return false;
}
if(entitycount>MAX_ENTITIES_PER_ROOM) {
    cout << "Invalid entity count." << endl;
    return false;
}
for(int i=0;i<entityCount;i++)
{
    cout<<"Entity "<<i+1<<": "<<roomEntities[currentFloor-1][currentRoom-1][i]<<endl;
}
cout<< "Enter the symbol of the item you want to collect: ";
char chosenItem;
cin >> chosenItem;
int itemIndex = -1;
for(int i = 0; i < entityCount; ++i) {
    if(roomEntities[currentFloor - 1][currentRoom - 1][i] == chosenItem) {
        itemIndex = i;
        break;
    }
}
if(itemIndex == -1) {
    cout << "Item not found in the room." << endl;
    return false;
}
switch(chosenItem)
{
    case ENT_MASTER_KEY:
    case ENT_ENERGY_PACK:
    case ENT_EMERGENCY_TOOLKIT:
    case ENT_CLUE_4:
    case ENT_FUSE:
    case ENT_CAT:
    case ENT_CONTROL_PANEL:
    case ENT_LIFT_PASS:
    case ENT_PASSENGER:
    case ENT_MEDICAL_KIT:
    case ENT_EMERGENCY_CARD:
    case ENT_CLUE_2:
    case ENT_CLUE_7:
    case ENT_CABINET_TRAIN_KEY:
    case ENT_CAT_CARRIER:
    case ENT_OBSERVATION_TOKEN:
    break;
    default:
        cout << "This item cannot be collected." << endl;
        return false;
       if(!addItem(inventory, inventoryCount, chosenItem)) {
        cout << "Inventory full. Cannot collect more items." << endl;
        return false;
    }

        removeItem(roomEntities[currentFloor-1][currentRoom-1], entityCount, chosenItem);
        applyResourceDelta(energy, time, -1, -1);
        cout << "Collected item: " << getEntityName(chosenItem) << endl;
        cout << "Energy remaining: " << energy << endl;
        cout << "Time remaining: " << time << endl;
        return true;}
bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])
 {
 char itemSymbol;
    cout << "Enter the symbol of the item you want to use: ";
    Cin >> itemSymbol;
    if(!hasItem(inventory, inventoryCount, itemSymbol)) {
        cout << "You do not have this item in your inventory." << endl;
        return false;
        switch(itemSymbol) {
        case ENT_MASTER_KEY:
            cout << "Using Master Key..." << endl;
            objectives[OBJ_MASTER_KEY] = true;
            applyResourceDelta(energy, time, -1, -1);
            cout << "Master Key used successfully!" << endl;
            break;
        case ENT_ENERGY_PACK:
            cout << "Using Energy Pack..." << endl;
            applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
            removeItem(inventory, inventoryCount, ENT_ENERGY_PACK);
            cout << "Energy Pack used! Energy increased by " << BONUS_ENERGY_PACK << "." << endl;
            break;
        case ENT_EMERGENCY_TOOLKIT:
            cout << "Using Emergency Toolkit..." << endl;
            applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
            removeItem(inventory, inventoryCount, ENT_EMERGENCY_TOOLKIT);
            cout << "Emergency Toolkit used! Energy increased by " << BONUS_EMERGENCY_TOOLKIT << "." << endl;
            break;
        case ENT_fUSE:
            cout << "Using Fuse..." << endl;
            objectives[OBJ_FUSE_COLLECTED] = true;
            applyResourceDelta(energy, time, -1, -1);
            cout << "Fuse used successfully!" << endl;
            break;
        case LIFT_PASS:
            cout << "Using Lift Pass..." << endl;
            objectives[OBJ_LIFT_PASS] = true;
            applyResourceDelta(energy, time, -1, -1);
            cout << "Lift Pass used successfully!" << endl;
            break;
        case MEDICAL_KIT:
            cout << "Using Medical Kit..." << endl;
            applyResourceDelta(energy, time, BONUS_OBSERVATION_TOKEN, 0);
            removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
            cout << "Medical Kit used! Energy increased by " << BONUS_OBSERVATION_TOKEN << "." << endl;
            break;
               
 }                     













































