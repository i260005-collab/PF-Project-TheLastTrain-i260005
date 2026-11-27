#include "switches.h"
#include "physics.h"
#include "util.h"
bool canUseLift1(int ff, int tf){
   // lift 1 only serves floors 1 and 2
   if(ff==tf)
      return false;
   if((ff==1 || ff==2) && (tf==1 || tf==2))
      return true;
   else
      return false;
}
bool canUseLift2(int ff, int tf, bool op, int trips){
   if(ff==tf)
      return false;
   // lift 2 only stops at floors 2, 4 and 5
   bool a=(ff==2 || ff==4 || ff==5);
   bool b=(tf==2 || tf==4 || tf==5);

   if(!a || !b)
      return false;
   // works if it is repaired or if an emergency trip is left
   if(op || trips>0)
      return true;
   else
      return false;
}
bool unlockFloor3Door(const char inv[MAX_INVENTORY_CAPACITY], int ic){
   // locked door needs the master key
   if(hasItem(inv, ic, ENT_MASTER_KEY))
      return true;
   else
      return false;
}
bool installFuseControlPanel(char inv[MAX_INVENTORY_CAPACITY], int& ic,
                             bool obj[NUM_OBJECTIVES], int& sc){
   if(obj[OBJ_FUSE_INSTALLED])
      return false;
   if(!hasItem(inv, ic, ENT_FUSE))
      return false;
   removeItem(inv, ic, ENT_FUSE);
   obj[OBJ_FUSE_INSTALLED]=true;
   obj[OBJ_LIFT2_ACTIVE]=true;
   applyScoreDelta(sc, SCORE_INSTALL_FUSE);
   return true;
}
bool verifyCabinetCode(const char* code, const bool obj[NUM_OBJECTIVES]){
   // all 3 clues must be found first
   if(!obj[OBJ_CLUE_4] || !obj[OBJ_CLUE_2] || !obj[OBJ_CLUE_7])
      return false;
   if(stringEquals(code, "427"))
      return true;
   else
      return false;
}
