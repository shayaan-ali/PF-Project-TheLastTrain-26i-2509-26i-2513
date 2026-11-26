#include "logger.h"
#include "util.h"
#include <iostream>
#include <fstream>
using namespace std;
bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ofstream file(filename);
    if(!file.is_open()) {
        cerr << "Error: Could not open file for saving game state." << endl;
        return false;
    }
file<<playerFloor<<" "<<playerRoom<<" "<<energy<<" "<<time<<" "<<score<<" "<<inventoryCount<<" ";
    for(int i = 0; i < inventoryCount; ++i) {
        file << inventory[i] << " ";
    }
    file << emergencyTripsLeft << " ";
    for(int i = 0; i < NUM_OBJECTIVES; ++i) {
        file << objectives[i] << " ";
    }
    for(int f = 0; f < NUM_FLOORS; ++f) {
        for(int r = 0; r < ROOMS_PER_FLOOR; ++r) {
            file << entityCounts[f][r] << " ";
            for(int e = 0; e < entityCounts[f][r]; ++e) {
                file << roomEntities[f][r][e] << " ";
            }
        }
    }
    file.close();
    return true;}
bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ifstream file(filename);
    if(!file.is_open()) {
        cerr << "Error: Could not open file for loading game state." << endl;
        return false;
    }
    file >> playerFloor >> playerRoom >> energy >> time >> score >> inventoryCount;
    for(int i = 0; i < inventoryCount; ++i) {
        file >> inventory[i];
    }
    file >> emergencyTripsLeft;
    for(int i = 0; i < NUM_OBJECTIVES; ++i) {
        file >> objectives[i];
    }
    for(int f = 0; f < NUM_FLOORS; ++f) {
        for(int r = 0; r < ROOMS_PER_FLOOR; ++r) {
            file >> entityCounts[f][r];
            for(int e = 0; e < entityCounts[f][r]; ++e) {
                file >> roomEntities[f][r][e];
            }
        }
    }
    file.close();
    return true;
}
void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
{
    ofstream file(filename);
    if(!file.is_open()) {
        cerr << "Error: Could not open file for writing game summary report." << endl;
        return;
    }
    file << "Game Summary Report\n";
    file << "-------------------\n";
    file << "Final Score: " << score << "\n";
    file << "Remaining Energy: " << remainingEnergy << "\n";
    file << "Remaining Time: " << remainingTime << "\n";
    file << "Objectives Status:\n";
    file << "  Master Key Collected: " << (objectives[OBJ_MASTER_KEY] ? "Yes" : "No") << "\n";
    file << "  Clue 4 Found: " << (objectives[OBJ_CLUE_4] ? "Yes" : "No") << "\n";
    file << "  Clue 2 Found: "<< (objectives[OBJ_CLUE_2] ? "Yes" : "No") << "\n";
    file << "  Clue 7 Found: " << (objectives[OBJ_CLUE_7] ? "Yes" : "No") << "\n";
    file    << "  Cabinet Unlocked: " << (objectives[OBJ_CABINET_UNLOCKED] ? "Yes" : "No") << "\n";
    file << "  Train Key Collected: " << (objectives[OBJ_TRAIN_KEY] ? "Yes" : "No") << "\n";
    file << "  Fuse Collected: " << (objectives[OBJ_FUSE_COL        LECTED] ? "Yes" : "No") << "\n";
    file << "  Fuse Installed: " << (objectives[OBJ_FUSE_INSTALLED] ? "Yes" : "No") << "\n";
    file << "  Lift Pass Collected: " << (objectives[OBJ_LIFT_PASS] ? "Yes" : "No") << "\n";
    file << "  Lift 2 Activated: " << (objectives[OBJ_LIFT2_ACTIVE] ? "Yes" : "No") << "\n";
    file << "  Passenger Rescued: " << (objectives[OBJ_PASSENGER_RESCUED] ? "Yes" : "No") << "\n";
    file << "  Cat Carrier Collected: " << (objectives[OBJ_CAT_CARRIER] ? "Yes" : "No") << "\n";
    file << "  Cat Secured: "<< (objectives[OBJ_CAT_SECURED] ? "Yes" : "No") << "\n";
    file << "  Train Prepared: " << (objectives[OBJ_TRAIN_PREPARED] ? "Yes" : "No") << "\n";
    file << "  Mission Victory: " << (objectives[OBJ_MISSION_WON] ? "Yes" : "No") << "\n";
    file << "  Mission Failed: " << (objectives[OBJ_MISSION_FAILED] ? "Yes" : "No") << "\n";
    file << "Overall Outcome: " << (victory ? "Victory" : "Defeat") << "\n";
    file.close();
}




