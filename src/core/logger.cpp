#include "logger.h"
#include "util.h"
#include <fstream>
#include <iomanip>
using namespace std;
bool saveGameStateToFile(const char* fn,
                         int pf, int pr,
                         int en, int t, int sc,
                         const char inv[MAX_INVENTORY_CAPACITY], int ic,
                         const bool obj[NUM_OBJECTIVES], int trips,
                         const char re[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int ec[NUM_FLOORS][ROOMS_PER_FLOOR]){
   if(ic<0 || ic>MAX_INVENTORY_CAPACITY)
    return false;
   if(trips<0 || trips>3)
    return false;
   if(pf<1 || pf>NUM_FLOORS || pr<1 || pr>ROOMS_PER_FLOOR)
    return false;
    // Check the entity count of every room
for(int f=0; f<NUM_FLOORS; f++){
    for(int r=0; r<ROOMS_PER_FLOOR; r++){
        if(ec[f][r]<0 || ec[f][r]>MAX_ENTITIES_PER_ROOM)
            return false;
    }
}
   ofstream file(fn);
   if(!file.is_open())
      return false;
   file<<"THE_LAST_TRAIN_SAVE\n";
   file<<"FLOOR "<<pf<<"\n";
   file<<"ROOM "<<pr<<"\n";
   file<<"ENERGY "<<en<<"\n";
   file<<"TIME "<<t<<"\n";
   file<<"SCORE "<<sc<<"\n";
   file<<"TRIPS "<<trips<<"\n";
   file<<"INVENTORY_COUNT "<<ic<<"\n";
   file<<"INVENTORY";
   for(int i=0; i<ic; i++)
      file<<" "<<inv[i];
   file<<"\n";
   // 1 = done, 0 = not done
   file<<"OBJECTIVES";
   for(int i=0; i<NUM_OBJECTIVES; i++){
      if(obj[i])
         file<<" 1";
      else
         file<<" 0";
   }
   file<<"\n";
   // every room: its name, how many items, then the items
   file<<"ROOMS\n";
   for(int f=0; f<NUM_FLOORS; f++){
      for(int r=0; r<ROOMS_PER_FLOOR; r++){
         file<<"F"<<f+1<<"-R"<<r+1<<" "<<ec[f][r];
         for(int k=0; k<ec[f][r]; k++)
            file<<" "<<re[f][r][k];
         file<<"\n";
      }
   }
   if(file.fail()){
      file.close();
      return false;
   }
   file.close();
   return true;
}
bool loadGameStateFromFile(const char* fn,
                           int& pf, int& pr,
                           int& en, int& t, int& sc,
                           char inv[MAX_INVENTORY_CAPACITY], int& ic,
                           bool obj[NUM_OBJECTIVES], int& trips,
                           char re[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int ec[NUM_FLOORS][ROOMS_PER_FLOOR]){
   ifstream file(fn);
   if(!file.is_open())
      return false;
   // read everything into new variables (n...) first,
   // so a broken file cannot damage the game that is running
   int nf=0, nr=0, ne=0, nt=0, ns=0, ntr=0, nic=0;
   char ninv[MAX_INVENTORY_CAPACITY];
   bool nobj[NUM_OBJECTIVES];
   char nre[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
   int nec[NUM_FLOORS][ROOMS_PER_FLOOR];
   char w[MAX_NAME_LEN];       // a word like FLOOR, it is read and thrown away
   int v=0;
   int n=0;
   // setw makes sure a very long word cannot go outside the array w
   file>>setw(MAX_NAME_LEN)>>w;
   if(file.fail() || !stringEquals(w, "THE_LAST_TRAIN_SAVE"))
       return false;
   file>>setw(MAX_NAME_LEN)>>w>>nf;
   file>>setw(MAX_NAME_LEN)>>w>>nr;
   file>>setw(MAX_NAME_LEN)>>w>>ne;
   file>>setw(MAX_NAME_LEN)>>w>>nt;
   file>>setw(MAX_NAME_LEN)>>w>>ns;
   file>>setw(MAX_NAME_LEN)>>w>>ntr;
   file>>setw(MAX_NAME_LEN)>>w>>nic;
   if(file.fail())
      return false;
   if(nf<1 || nf>NUM_FLOORS || nr<1 || nr>ROOMS_PER_FLOOR)
      return false;
   if(ns<0 || ntr<0 || ntr>3)
    return false;
   if(nic<0 || nic>MAX_INVENTORY_CAPACITY)
      return false;
   file>>setw(MAX_NAME_LEN)>>w;
   for(int i=0; i<nic; i++){
    file>>ninv[i];
    if(file.fail())
        return false;
}
   file>>setw(MAX_NAME_LEN)>>w;
   for(int i=0; i<NUM_OBJECTIVES; i++){
    file>>v;
    if(file.fail() || (v!=0 && v!=1))
        return false;

    if(v==1)
        nobj[i]=true;
    else
        nobj[i]=false;
}
   file>>setw(MAX_NAME_LEN)>>w;
   for(int f=0; f<NUM_FLOORS; f++){
      for(int r=0; r<ROOMS_PER_FLOOR; r++){
         file>>setw(MAX_NAME_LEN)>>w>>n;
         if(file.fail() || n<0 || n>MAX_ENTITIES_PER_ROOM)
            return false;
         for(int k=0; k<MAX_ENTITIES_PER_ROOM; k++)
            nre[f][r][k]=ENT_NONE;
         for(int k=0; k<n; k++){
    file>>nre[f][r][k];
    if(file.fail())
        return false;
}
         nec[f][r]=n;
      }
   }
   if(file.fail())
      return false;
   file.close();
   // file is fine, now copy into the real game variables
   pf=nf;
   pr=nr;
   en=clampInt(ne, 0, MAX_ENERGY);
   t=clampInt(nt, 0, MAX_TIME);
   sc=ns;
   trips=ntr;
   ic=nic;
   for(int i=0; i<nic; i++)
      inv[i]=ninv[i];
   for(int i=0; i<NUM_OBJECTIVES; i++)
      obj[i]=nobj[i];
   for(int f=0; f<NUM_FLOORS; f++){
      for(int r=0; r<ROOMS_PER_FLOOR; r++){
         ec[f][r]=nec[f][r];
         for(int k=0; k<MAX_ENTITIES_PER_ROOM; k++)
            re[f][r][k]=nre[f][r][k];
      }
   }
   return true;
}

void writeGameSummaryReport(const char* fn,
                            int sc, int en, int t,
                            const bool obj[NUM_OBJECTIVES], bool win){
   ofstream file(fn);
   if(!file.is_open())
      return;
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
   file<<"THE LAST TRAIN - GAME SUMMARY\n";
   if(win)
      file<<"Result: VICTORY\n";
   else
      file<<"Result: DEFEAT\n";
   file<<"Final score      : "<<sc<<"\n";
   file<<"Energy remaining : "<<en<<"\n";
   file<<"Time remaining   : "<<t<<"\n";

   file<<"Objectives:\n";
   for(int i=0; i<NUM_OBJECTIVES; i++){
      if(obj[i])
         file<<"[X] ";
      else
         file<<"[ ] ";
      file<<nm[i]<<"\n";
   }
   file.close();
}
