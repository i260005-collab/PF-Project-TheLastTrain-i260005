#include "physics.h"
#include "util.h"
// Movement validation and resource adjustments without structures
bool isDirectlyConnected(int ff, int fr, int tf, int tr,
                         const char hc[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                         char& ct){
   ct=CONN_NONE;
   // both rooms must exist
   if(ff<1 || ff>NUM_FLOORS || tf<1 || tf>NUM_FLOORS)
      return false;
   if(fr<1 || fr>ROOMS_PER_FLOOR || tr<1 || tr>ROOMS_PER_FLOOR)
      return false;
   // staying in the same room is not a move
   if(ff==tf && fr==tr)
      return false;
   // same floor and rooms next to each other: use the door/window/wall from the map
   if(ff==tf && (fr-tr==1 || tr-fr==1)){
      int k=fr;                            // k = the left room of the two
      if(tr<k)
         k=tr;
      char c=hc[ff-1][k-1];
      if(c==CONN_DOOR || c==CONN_WINDOW || c==CONN_LOCKED_DOOR){
         ct=c;
         return true;
      }
   }
   // lift 1: floors 1 and 2, sits between room 2 and room 3
   // works sideways (room 2 <-> room 3) or up/down (same room number)
   bool a=(ff<=2 && fr>=2 && fr<=3);
   bool b=(tf<=2 && tr>=2 && tr<=3);
   if(a && b && (ff==tf || fr==tr)){
      ct='1';
      return true;
   }
   // stairs: room 1, between floors 1-2, 2-3 and 4-5
   if(fr==1 && tr==1 && (ff-tf==1 || tf-ff==1)){
      int lo=ff;                           // lo = the lower floor of the two
      if(tf<lo)
         lo=tf;
      if(lo != 3){
         ct='S';
         return true;
      }
   }
   // lift 2: room 4, stops only at floors 2, 4 and 5
   if(fr==4 && tr==4 && ff != tf){
      bool x=(ff==2 || ff==4 || ff==5);
      bool y=(tf==2 || tf==4 || tf==5);
      if(x && y){
         ct='2';
         return true;
      }
   }

   return false;
}
bool canTraverse(int tf, int tr, char ct,
                 const char inv[MAX_INVENTORY_CAPACITY], int ic,
                 int trips, bool op){
   // target room must exist
   if(tf<1 || tf>NUM_FLOORS)
      return false;
   if(tr<1 || tr>ROOMS_PER_FLOOR)
      return false;

   if(ct=='D' || ct=='W' || ct=='S' || ct=='1')
      return true;
   else if(ct=='L')
      return hasItem(inv, ic, ENT_MASTER_KEY);   // locked door needs Master Key
   else if(ct=='2'){
      // an emergency trip always works
      if(!op && trips>0)
         return true;
      // normal use needs the repaired lift AND the Lift Pass
      if(op && hasItem(inv, ic, ENT_LIFT_PASS))
         return true;
      return false;
   }
   else
      return false;                        // wall, no connection or unknown type
}
void applyResourceDelta(int& en, int& t, int de, int dt){
   en=en+de;
   t=t+dt;
   en=clampInt(en, 0, MAX_ENERGY);
   t=clampInt(t, 0, MAX_TIME);
}
void applyScoreDelta(int& sc, int ds){
   sc=sc+ds;
   if(sc<0)
      sc=0;
}
bool hasItem(const char inv[MAX_INVENTORY_CAPACITY], int ic, char s){
   // a count that is negative or too big is not valid
   if(ic<0 || ic>MAX_INVENTORY_CAPACITY)
      return false;
   for(int i=0; i<ic; i++){
      if(inv[i]==s)
         return true;
   }
   return false;
}
bool addItem(char inv[MAX_INVENTORY_CAPACITY], int& ic, char s){
   if(ic<0 || ic>=MAX_INVENTORY_CAPACITY)
      return false;                        // bag is full or count is not valid
   inv[ic]=s;
   ic++;
   return true;
}
bool removeItem(char inv[MAX_INVENTORY_CAPACITY], int& ic, char s){
   if(ic<0 || ic>MAX_INVENTORY_CAPACITY)
      return false;
   int i=0;
   while(i<ic && inv[i] != s)
      i++;
   if(i==ic)
      return false;                        // item not found
   // shift everything after it one step to the left
   for(int j=i; j<ic-1; j++)
      inv[j]=inv[j+1];
   ic--;
   return true;
}
