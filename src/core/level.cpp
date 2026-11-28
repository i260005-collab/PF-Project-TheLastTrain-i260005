#include "level.h"
#include "util.h"
#include "physics.h"
#include <fstream>
#include <cstdlib>
using namespace std;
bool loadBuildingMap(const char* fn,char hc[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char re[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int ec[NUM_FLOORS][ROOMS_PER_FLOOR]){
   ifstream file(fn);
   if(!file.is_open())
      return false;
   //initializing arrays with no connections recorded
   for(int i=0; i<NUM_FLOORS; i++){
      for(int j=0; j<ROOMS_PER_FLOOR-1; j++)
         hc[i][j]=CONN_NONE;
      for(int j=0; j<ROOMS_PER_FLOOR; j++){
         ec[i][j]=0;
         //every entity position is initially empty
         for (int k = 0; k<MAX_ENTITIES_PER_ROOM; k++)
            re[i][j][k]=ENT_NONE;
      }
   }
   //ln stores one line read from the building file whereas len stores length of that line
   char ln[MAX_LINE_LEN];
   int len;
   file.getline(ln, MAX_LINE_LEN);
   //file begins at 5 and work your way down
   for(int f=NUM_FLOORS-1; f>=0; f--){
      file.getline(ln, MAX_LINE_LEN);
      file.getline(ln, MAX_LINE_LEN);
      len=0;
      while(ln[len] != '\0')
         len++;
      //this program expects the connection line to have at least 57 characters
      if(file.fail() || len<57)
         return false;
      if(ln[11] != '1'+f)
         return false;
      for(int r=0; r<ROOMS_PER_FLOOR-1; r++){
         char c=ln[20+12*r];
         if(c == CONN_DOOR || c == CONN_WINDOW || c == CONN_LOCKED_DOOR || c == CONN_SOLID_WALL)
            hc[f][r]=c;
         else
            hc[f][r]=CONN_NONE;
      }
      //items line
      file.getline(ln, MAX_LINE_LEN);
      len=0;
      while(ln[len] != '\0')
         len++;
      if(file.fail() || len<57)
         return false;
      //st stores the starting position
      for(int r=0; r<ROOMS_PER_FLOOR; r++){
         int st=9+12*r;
         for(int k=st; k<st+11; k++){
            if(ln[k] != ENT_NONE && ec[f][r]<MAX_ENTITIES_PER_ROOM){
               re[f][r][ec[f][r]]=ln[k];
               ec[f][r]++;
            }
         }
      }
   }
   file.close();
   return true;
}
bool loadInitialState(const char* fn,int& pf, int& pr,int& en, int& t, int& sc,char inv[MAX_INVENTORY_CAPACITY], int& ic,bool obj[NUM_OBJECTIVES], int& trips){
   ifstream file(fn);
   if(!file.is_open())
      return false;
   pf=1;
   pr=1;
   en=INITIAL_ENERGY;
   t=INITIAL_TIME;
   sc=INITIAL_SCORE;
   ic=0;
   trips=0;
   for (int i = 0; i<NUM_OBJECTIVES; i++)
      obj[i]=false;
   char ln[MAX_LINE_LEN];
   char ky[MAX_NAME_LEN];
   char vl[MAX_LINE_LEN];
   int i, j, k;
   while(file.getline(ln, MAX_LINE_LEN)){
      k=0;
      while(ln[k] != '\0' && ln[k] != ':')
         k++;
      if(ln[k]=='\0')
         continue;
      i=0;
      while(i<k && i<MAX_NAME_LEN-1){
         ky[i]=ln[i];
         i++;
      }
      ky[i]='\0';
      j=0;
      k++;
      while(ln[k] != '\0'){
         vl[j]=ln[k];
         j++;
         k++;
      }
      vl[j]='\0';
      trimWhitespace(ky);
      trimWhitespace(vl);

      bool yes=stringEquals(vl, "YES");
      if(stringEquals(ky, "START_ROOM")){
         if(vl[0]=='F' && vl[2]=='-' && vl[3]=='R'){
            pf=vl[1]-'0';
            pr=vl[4]-'0';
         }
      }
      else if(stringEquals(ky, "INITIAL_ENERGY"))
         en=atoi(vl);
      else if(stringEquals(ky, "INITIAL_TIME"))
         t=atoi(vl);
      else if(stringEquals(ky, "INITIAL_SCORE"))
         sc=atoi(vl);
      else if(stringEquals(ky, "INITIAL_INVENTORY")){
         if(!stringEquals(vl, "NONE")){
            for(i=0; vl[i] != '\0'; i++){
               if(vl[i] != ' ' && vl[i] != ',' && ic<MAX_INVENTORY_CAPACITY){
                  inv[ic]=vl[i];
                  ic++;
               }
            }
         }
      }
      else if(stringEquals(ky, "CLUES_COLLECTED")){
         for(i=0; vl[i] != '\0'; i++){
            if(vl[i]==ENT_CLUE_4)
               obj[OBJ_CLUE_4]=true;
            else if(vl[i]==ENT_CLUE_2)
               obj[OBJ_CLUE_2]=true;
            else if(vl[i]==ENT_CLUE_7)
               obj[OBJ_CLUE_7]=true;
         }
      }
      else if(stringEquals(ky, "PASSENGER_RESCUED"))
         obj[OBJ_PASSENGER_RESCUED]=yes;
      else if(stringEquals(ky, "CAT_RESCUED"))
         obj[OBJ_CAT_SECURED]=yes;
      else if(stringEquals(ky, "CABINET_UNLOCKED"))
         obj[OBJ_CABINET_UNLOCKED]=yes;
      else if(stringEquals(ky, "TRAIN_KEY_COLLECTED"))
         obj[OBJ_TRAIN_KEY]=yes;
      else if(stringEquals(ky, "FUSE_INSTALLED"))
         obj[OBJ_FUSE_INSTALLED]=yes;
      else if(stringEquals(ky, "LIFT_PASS_COLLECTED"))
         obj[OBJ_LIFT_PASS]=yes;
      else if(stringEquals(ky, "TRAIN_PREPARED"))
         obj[OBJ_TRAIN_PREPARED]=yes;
   }
   en=clampInt(en, 0, MAX_ENERGY);
   t=clampInt(t, 0, MAX_TIME);
   file.close();
   return true;
}

bool validateStartingRoom(int sf, int sr,
                          const char hc[NUM_FLOORS][ROOMS_PER_FLOOR - 1]) {

    if(sf < 1 || sf > NUM_FLOORS)
        return false;

    if(sr < 1 || sr > ROOMS_PER_FLOOR)
        return false;

    bool visited[NUM_FLOORS][ROOMS_PER_FLOOR] = {};

    int queue[NUM_FLOORS * ROOMS_PER_FLOOR];
    int front = 0;
    int rear = 0;

    // Add the starting room to the queue
    queue[rear] = (sf - 1) * ROOMS_PER_FLOOR + (sr - 1);
    rear++;

    visited[sf - 1][sr - 1] = true;

    // Visit connected rooms
    while(front < rear) {

        int current = queue[front];
        front++;

        int cf = current / ROOMS_PER_FLOOR + 1;
        int cr = current % ROOMS_PER_FLOOR + 1;

        for(int f = 1; f <= NUM_FLOORS; f++) {
            for(int r = 1; r <= ROOMS_PER_FLOOR; r++) {

                if(!visited[f - 1][r - 1]) {

                    char ct;

                    if(isDirectlyConnected(cf, cr, f, r, hc, ct)) {

                        visited[f - 1][r - 1] = true;

                        queue[rear] =
                            (f - 1) * ROOMS_PER_FLOOR + (r - 1);

                        rear++;
                    }
                }
            }
        }
    }

    // Check whether all 20 rooms were reached
    for(int f = 0; f < NUM_FLOORS; f++) {
        for(int r = 0; r < ROOMS_PER_FLOOR; r++) {

            if(!visited[f][r])
                return false;
        }
    }

    return true;
}
const char* getEntityName(char s){
   if(s==ENT_MASTER_KEY)
      return "Master Key";
   else if(s==ENT_ENERGY_PACK)
      return "Energy Pack";
   else if(s==ENT_EMERGENCY_TOOLKIT)
      return "Emergency Toolkit";
   else if(s==ENT_CLUE_4)
      return "Clue Digit 4";
   else if(s==ENT_FUSE)
      return "Fuse";
   else if(s==ENT_CAT)
      return "Stranded Cat";
   else if(s==ENT_CONTROL_PANEL)
      return "Control Panel";
   else if(s==ENT_LIFT_PASS)
      return "Lift Pass";
   else if(s==ENT_PASSENGER)
      return "Stranded Passenger";
   else if(s==ENT_MEDICAL_KIT)
      return "Medical Kit";
   else if(s==ENT_EMERGENCY_CARD)
      return "Emergency Access Card";
   else if(s==ENT_CLUE_2)
      return "Clue Digit 2";
   else if(s==ENT_CLUE_7)
      return "Clue Digit 7";
   else if(s==ENT_CABINET_TRAIN_KEY)
      return "Cabinet / Train Key";
   else if(s==ENT_CAT_CARRIER)
      return "Cat Carrier";
   else if(s==ENT_OBSERVATION_TOKEN)
      return "Observation Token";
   else
      return "Unknown";
}
