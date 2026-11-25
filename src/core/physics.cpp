#include "physics.h"
#include "util.h"
#include "config.h"
#include <iostream>
using namespace std;

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                         char& outConnType)
                         {outConnType = ' ';
   if (fromF>NUM_FLOORS || fromF<1 || toF>NUM_FLOORS || toF<1 || fromR>ROOMS_PER_FLOOR || fromR<1 || toR>ROOMS_PER_FLOOR || toR<1){
      return false;
   }

   if (fromF == toF) {
      if (fromR == toR - 1){
         if (horizontalConn[fromF - 1 ][fromR-1] == '#') 
         {return false;}
          else {
            outConnType = horizontalConn[fromF - 1][fromR - 1];
         }
      }}
   
   if (fromF == toF) {
      if (fromR == toR + 1){
      if (horizontalConn[fromF - 1 ][fromR-2] == '#') 
         {return false;}
      else 
      {
         outConnType = horizontalConn[fromF - 1][fromR - 2];
      }
   }}
   if (fromF== toF-1 && (fromF==1 || fromF==2 ||  fromF==4) && fromR==1 && toR==1){
      outConnType = 'S';
   }
   else if (fromF== toF+1 && (fromF==2 || fromF==3 ||  fromF==5) && fromR==1 && toR==1){
      outConnType = 'S';
   }
   if (fromF== toF-1 && (fromF==1 ) && fromR==toR && (fromR==2 || fromR==3)){
      outConnType = 'E';
   }
   else if (fromF== toF+1 && (fromF==2) && fromR==toR && (fromR==2 || fromR==3)){
      outConnType = 'E';
   }
   
   if ((toF==2) && (fromF==4 || fromF==5) && (fromR==toR) && (fromR==4)){
      outConnType = 'E';
   }
   else if ((toF==4) && (fromF==2 || fromF==5) && (fromR==toR) && (fromR==4)){
      outConnType = 'E';
   }
   else if ((toF==5) && (fromF==2 || fromF==4)&& (fromR==toR) && (fromR==4)){
      outConnType = 'E';
   }

   if (outConnType == 'D' || outConnType == 'W' || outConnType == 'L' || outConnType == 'S' || outConnType == 'E') {
      return true;
   }
   else {
      return false;
   }
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol){
   for (int i=0; i<inventoryCount;i++){
      if (inventory[i]==itemSymbol){
         return true; }
} return false;}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
   if (inventoryCount>=MAX_INVENTORY_CAPACITY){
      return false;
   }
   else{
      inventory[inventoryCount]=itemSymbol;
      inventoryCount++;
      return true;
   }
} 

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
   for (int i=0; i<inventoryCount; i++){
      if (inventory[i]==itemSymbol){
         for (int j=i; j<inventoryCount-1; j++){
            inventory[j]=inventory[j+1];
         }
         inventoryCount--;
         return true;
      }
   }
   return false;
}

bool canTraverse(int targetFloor, int targetRoom, char connType,
                 const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                 int emergencyTripsLeft, bool lift2Operational){
         
                  
               if (targetFloor>NUM_FLOORS || targetFloor<1 || targetRoom>ROOMS_PER_FLOOR || targetRoom<1){
                  return false;
               
                 }
               if (connType=='D' || connType=='W'){
                  return true;
               }
               else if (connType=='L'){
                  if (hasItem(inventory, inventoryCount, ENT_MASTER_KEY)){
                     return true;
                  }
                  else{
                     return false;
                  }
               }
               else if (connType=='E')
               {  if (targetFloor==1 && targetRoom==2 ){
                     return true;
               }
                  else if (targetFloor==1 && targetRoom==3 ){
                     return true;
               }
                  else if (targetFloor==2 && targetRoom==2){
                     return true;
                  }
                  else if (targetFloor==2 && targetRoom==3){
                     return true;
                  }
                  else if (targetFloor==2 && targetRoom==4 && lift2Operational && (hasItem(inventory,inventoryCount,'('))){
                     return true;
                  }
                  else if (targetFloor==4 && targetRoom==4 && lift2Operational && (hasItem(inventory,inventoryCount,'('))){
                     return true;
                  }
                  else if (targetFloor==5 && targetRoom==4 && lift2Operational && (hasItem(inventory,inventoryCount,'('))){
                                         
                     return true;
                  }
                  else if (!lift2Operational && emergencyTripsLeft>0 && (hasItem(inventory,inventoryCount,'$'))&& (targetFloor==2||targetFloor==4||targetFloor==5)&& (targetRoom==4)){
                  return true;
                  }
                  else{
                     return false;
                  }
               }
return false;}

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime)
{
    energy += deltaEnergy;
    time += deltaTime;

    energy = clampInt(energy, 0, 100);
    time = clampInt(time, 0, 100);
}

void applyScoreDelta(int& score, int deltaScore){
   score+=deltaScore;
   score=clampInt(score,0,520);
}

   

            

// Movement validation and resource adjustments without structures
