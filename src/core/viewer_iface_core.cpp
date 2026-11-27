#include "viewer_iface.h"
#include "level.h"
#include "util.h"
#include <iostream>
using namespace std;

void renderDashboard(int pf, int pr, int en, int t, int sc,
                     const char inv[MAX_INVENTORY_CAPACITY], int ic, int trips){
   printHeader("STATUS");
   cout<<"Location : Floor "<<pf<<", Room "<<pr<<"\n";
   cout<<"Energy   : "<<en<<" / "<<MAX_ENERGY<<"\n";
   cout<<"Time     : "<<t<<" / "<<MAX_TIME<<"\n";
   cout<<"Score    : "<<sc<<"\n";
   cout<<"Lift 2 emergency trips : "<<trips<<"\n";

   cout<<"Inventory ("<<ic<<"/"<<MAX_INVENTORY_CAPACITY<<"):\n";
   if(ic==0)
      cout<<"   empty\n";
   for(int i=0; i<ic; i++)
      cout<<"   "<<inv[i]<<"  "<<getEntityName(inv[i])<<"\n";
}

void renderRoomDetails(int fl, int rm,
                       const char re[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int cnt){
   if(fl<1 || fl>NUM_FLOORS || rm<1 || rm>ROOMS_PER_FLOOR){
      cout<<"This room does not exist.\n";
      return;
   }

   cout<<"Room F"<<fl<<"-R"<<rm<<":\n";
   if(cnt==0)
      cout<<"   Nothing here.\n";
   for(int k=0; k<cnt; k++)
      cout<<"   "<<re[fl-1][rm-1][k]<<"  "<<getEntityName(re[fl-1][rm-1][k])<<"\n";
}

void renderAsciiBuilding(int pf, int pr){
   // what is between room 1-2, 2-3 and 3-4 on each floor (floor 1 first)
   char c[5][3]={{'W','1','D'},
                 {'D','1','D'},
                 {'L','W','D'},
                 {'W','#','D'},
                 {'D','D','W'}};

   printHeader("BUILDING");
   for(int i=5; i>=1; i--){
      cout<<"F"<<i<<":  ";
      for(int j=1; j<=4; j++){
         if(i==pf && j==pr)
            cout<<"[R"<<j<<"]";
         else
            cout<<" R"<<j<<" ";
         if(j<4)
            cout<<" "<<c[i-1][j-1]<<" ";
      }
      cout<<"\n";
   }
   cout<<"[R#] = your current room\n";
   cout<<"D = door, W = window, L = locked door, # = wall, 1 = lift 1\n";
   cout<<"Stairs in room 1: F1-F2, F2-F3, F4-F5\n";
   cout<<"Lift 2 in room 4: floors 2, 4, 5\n";
}

void renderObjectivesChecklist(const bool obj[NUM_OBJECTIVES]){
   const char* nm[NUM_OBJECTIVES]={
      "Master Key collected",
      "Clue digit 4 found",
      "Clue digit 2 found",
      "Clue digit 7 found",
      "Cabinet unlocked",
      "Train Key collected",
      "Fuse collected",
      "Fuse installed",
      "Lift Pass collected",
      "Lift 2 active",
      "Passenger rescued",
      "Cat Carrier collected",
      "Cat secured",
      "Train prepared",
      "Mission won",
      "Mission failed"};

   printHeader("OBJECTIVES");
   for(int i=0; i<NUM_OBJECTIVES; i++){
      if(obj[i])
         cout<<"[X] ";
      else
         cout<<"[ ] ";
      cout<<nm[i]<<"\n";
   }
}
