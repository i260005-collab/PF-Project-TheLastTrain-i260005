#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;
// Game loop and command handlers without structures
void runSimulation(int& pf, int& pr,int& en, int& t, int& sc,char inv[MAX_INVENTORY_CAPACITY], int& ic,bool obj[NUM_OBJECTIVES], int& trips,char hc[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char re[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int ec[NUM_FLOORS][ROOMS_PER_FLOOR]){
   char cmd[MAX_NAME_LEN];
   char code[MAX_NAME_LEN];
   char ch=' ';
   int f=0, r=0;
   int sf=0, sr=0;         // position kept before loading a save
   int step=0;             // command counter for the action log
   bool ok=false;
   bool op=false;          // is lift 2 working?
   bool win=false;
   bool over=false;
   bool quit=false;
   // one line per command, so two runs with the same input can be compared
   ofstream logFile("out/action_log.txt");
   cout<<"MISSION: rescue the passenger and the cat, then prepare the train in Floor 5, Room 2.\n";
   cout<<"Every action costs energy and time. If one of them reaches 0 you lose.\n";
   // the player chooses where to start
   bool good=false;
   while(!good){
      cout<<"Choose your starting floor (1-5) and room (1-4), for example: 1 1\n> ";
      cin>>f>>r;
      if(cin.fail()){
         if(cin.eof())
            return;
         cin.clear();
         cin.ignore(1000, '\n');
         cout<<"Please type two numbers.\n";
      }
      else{
         cin.ignore(1000, '\n');
         if(f>=1 && f<=NUM_FLOORS && r>=1 && r<=ROOMS_PER_FLOOR && validateStartingRoom(f, r, hc)){
            pf=f;
            pr=r;
            good=true;
         }
         else
            cout<<"You cannot start in that room.\n";
      }
   }
   cout<<"You start in Floor "<<pf<<", Room "<<pr<<". Type help to see the commands.\n";
   while(!over && !quit){
      // lift 2 works when the fuse is installed and you have the Lift Pass
      op=(obj[OBJ_LIFT2_ACTIVE] && obj[OBJ_LIFT_PASS]);

      cout<<"\n[F"<<pf<<"-R"<<pr<<"]  Energy "<<en<<"  Time "<<t<<"  Score "<<sc<<"\n> ";
      cin>>setw(MAX_NAME_LEN)>>cmd;
      if(cin.fail())
         quit=true;
      else if(stringEquals(cmd, "move")){
         cin>>f>>r;
         if(cin.fail()){
            cin.clear();
            cout<<"Use: move <floor> <room>, for example: move 1 2\n";
         }
         else
            handleMoveCommand(f, r, pf, pr, en, t, hc, inv, ic, trips, op);
      }
      else if(stringEquals(cmd, "inspect"))
         handleInspectCommand(pf, pr, en, t, re, ec[pf-1][pr-1], obj, sc);
      else if(stringEquals(cmd, "collect")){
         cin>>ch;
         if(cin.fail()){
            cin.clear();
            cout<<"Use: collect <symbol>, for example: collect <\n";
         }
         else{
            ok=handleCollectCommand(ch, pf, pr, en, t, sc, re, ec[pf-1][pr-1], inv, ic, obj);
            // the Emergency Access Card gives up to 3 emergency trips for lift 2
            if(ok && ch==ENT_EMERGENCY_CARD){
   trips=3;
   cout<<"The card gives you up to 3 emergency trips on Lift 2.\n";
}
         }
      }
      else if(stringEquals(cmd, "use")){
         cin>>ch;
         if(cin.fail()){
            cin.clear();
            cout<<"Use: use <symbol>, for example: use )\n";
         }
         else
            handleUseCommand(ch, pf, pr, en, t, sc, inv, ic, obj);
      }
      else if(stringEquals(cmd, "unlock")){
         cin>>setw(MAX_NAME_LEN)>>code;
         if(cin.fail()){
            cin.clear();
            cout<<"Use: unlock <code>, for example: unlock 123\n";
         }
         else{
   if(handleUnlockCabinetCommand(code, pf, pr, obj, sc, re, ec[pf-1][pr-1])){
      applyResourceDelta(en, t, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
   }
}
      }
      else if(stringEquals(cmd, "status"))
         renderDashboard(pf, pr, en, t, sc, inv, ic, trips);
      else if(stringEquals(cmd, "map"))
         renderAsciiBuilding(pf, pr);
      else if(stringEquals(cmd, "goals"))
         renderObjectivesChecklist(obj);
      else if(stringEquals(cmd, "save")){
         if(saveGameStateToFile("out/savegame.txt", pf, pr, en, t, sc, inv, ic, obj, trips, re, ec))
            cout<<"Game saved.\n";
         else
            cout<<"Could not save. Make sure the folder out exists.\n";
      }
      else if(stringEquals(cmd, "load")){
         sf=pf;
         sr=pr;
         if(loadGameStateFromFile("out/savegame.txt", pf, pr, en, t, sc, inv, ic, obj, trips, re, ec)){
            // a damaged save must never put the player outside the building
            if(pf<1 || pf>NUM_FLOORS || pr<1 || pr>ROOMS_PER_FLOOR){
               pf=sf;
               pr=sr;
               cout<<"The saved position is not valid, so your position was kept.\n";
            }
            else
               cout<<"Game loaded.\n";
         }
         else
            cout<<"Could not load out/savegame.txt.\n";
      }
      else if(stringEquals(cmd, "help")){
         cout<<"move <floor> <room>  go to a room next to you, example: move 1 2\n";
         cout<<"inspect              look around the room, this also reads clues\n";
         cout<<"collect <symbol>     pick up an item or rescue someone, example: collect <\n";
         cout<<"use <symbol>         use an item you carry, example: use )\n";
         cout<<"unlock <code>        try a code on the cabinet\n";
         cout<<"status, map, goals   show your status, the building, your objectives\n";
         cout<<"save, load, quit\n";
      }
      else if(stringEquals(cmd, "quit"))
         quit=true;
      else
         cout<<"Unknown command. Type help to see the commands.\n";

      if(!quit){
         cin.ignore(1000, '\n');
         step++;
         if(logFile.is_open())
            logFile<<step<<" "<<cmd<<" F"<<pf<<"-R"<<pr<<" Energy "<<en<<" Time "<<t<<" Score "<<sc<<"\n";
         win=(obj[OBJ_PASSENGER_RESCUED] && obj[OBJ_CAT_SECURED] && obj[OBJ_TRAIN_PREPARED]);
         if(checkEndConditions(en, t, obj))
            over=true;
      }
   }
   if(quit){
      cout<<"Game ended.\n";
      return;
   }
   if(win){
      obj[OBJ_MISSION_WON]=true;
      applyScoreDelta(sc, SCORE_MISSION_VICTORY);
      cout<<"\nMISSION COMPLETE! The train leaves with everyone on board.\n";
   }
   else{
      obj[OBJ_MISSION_FAILED]=true;
      if(en<=0)
         cout<<"\nYou ran out of energy. The mission failed.\n";
      else
         cout<<"\nYou ran out of time. The train left without you. The mission failed.\n";
   }
   renderDashboard(pf, pr, en, t, sc, inv, ic, trips);
   renderObjectivesChecklist(obj);
   writeGameSummaryReport("out/game_summary.txt", sc, en, t, obj, win);
   cout<<"Summary report: out/game_summary.txt\n";
}
bool handleMoveCommand(int tf, int tr,int& cf, int& cr,int& en, int& t,const char hc[NUM_FLOORS][ROOMS_PER_FLOOR - 1],const char inv[MAX_INVENTORY_CAPACITY], int ic,int& trips, bool op){
   char ct;      // what is between the two rooms: D W L S 1 2
   // the target room must exist before anything else is checked
   if(tf<1 || tf>NUM_FLOORS || tr<1 || tr>ROOMS_PER_FLOOR){
      cout<<"That room does not exist. Floors are 1-"<<NUM_FLOORS<<" and rooms are 1-"<<ROOMS_PER_FLOOR<<".\n";
      return false;
   }
   if(!isDirectlyConnected(cf, cr, tf, tr, hc, ct)){
      cout<<"You cannot go there directly from here.\n";
      return false;
   }
   if(!canTraverse(tf, tr, ct, inv, ic, trips, op)){
      if(ct=='L')
         cout<<"The door is locked. You need the Master Key.\n";
      else if(ct=='2')
         cout<<"Lift 2 is not working. It needs the fuse and the Lift Pass, or an emergency trip.\n";
      else
         cout<<"You cannot go through there.\n";
      return false;
   }
   // cost of this move
   int de=COST_MOVE_ORDINARY_ENERGY;
   int dt=COST_MOVE_ORDINARY_TIME;
   if(ct=='W'){
      de=COST_MOVE_WINDOW_ENERGY;
      dt=COST_MOVE_WINDOW_TIME;
   }
   else if(ct=='1' || ct=='2'){
      de=COST_MOVE_LIFT_ENERGY;
      dt=COST_MOVE_LIFT_TIME;
   }
   applyResourceDelta(en, t, de, dt);
   // if lift 2 is broken, an emergency trip is used
   if(ct=='2' && !op){
      trips--;
      cout<<"You used an emergency trip. Trips left: "<<trips<<"\n";
   }
   cf=tf;
   cr=tr;
   if(ct=='W')
      cout<<"You climbed through the window to Floor "<<cf<<", Room "<<cr<<".\n";
   else if(ct=='S')
      cout<<"You took the stairs to Floor "<<cf<<", Room "<<cr<<".\n";
   else if(ct=='1' || ct=='2')
      cout<<"You took the lift to Floor "<<cf<<", Room "<<cr<<".\n";
   else
      cout<<"You walked to Floor "<<cf<<", Room "<<cr<<".\n";
   return true;
}
bool handleInspectCommand(int cf, int cr,int& en, int& t,const char re[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int cnt,bool obj[NUM_OBJECTIVES], int& sc){
   applyResourceDelta(en, t, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
   renderRoomDetails(cf, cr, re, cnt);
   // reading a clue for the first time gives points
   for(int k=0; k<cnt; k++){
      char s=re[cf-1][cr-1][k];
      if(s==ENT_CLUE_4 && !obj[OBJ_CLUE_4]){
         obj[OBJ_CLUE_4]=true;
         applyScoreDelta(sc, SCORE_CLUE_FOUND);
         cout<<"You found a clue: digit 4!\n";
      }
      else if(s==ENT_CLUE_2 && !obj[OBJ_CLUE_2]){
         obj[OBJ_CLUE_2]=true;
         applyScoreDelta(sc, SCORE_CLUE_FOUND);
         cout<<"You found a clue: digit 2!\n";
      }
      else if(s==ENT_CLUE_7 && !obj[OBJ_CLUE_7]){
         obj[OBJ_CLUE_7]=true;
         applyScoreDelta(sc, SCORE_CLUE_FOUND);
         cout<<"You found a clue: digit 7!\n";
      }
   }
   return true;
}
bool handleCollectCommand(char s, int cf, int cr,int& en, int& t, int& sc,char re[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& cnt,char inv[MAX_INVENTORY_CAPACITY], int& ic,bool obj[NUM_OBJECTIVES]){
   int f=cf-1;
   int r=cr-1;
   // is it really in this room?
   int k=0;
   while(k<cnt && re[f][r][k] != s)
      k++;
   if(k==cnt){
      cout<<"There is no such thing in this room.\n";
      return false;
   }
   // things that cannot be collected yet
   if(s==ENT_CLUE_4 || s==ENT_CLUE_2 || s==ENT_CLUE_7){
      cout<<"That is a clue, you cannot pick it up. Use inspect to read it.\n";
      return false;
   }
   if(s==ENT_CONTROL_PANEL){
      cout<<"The control panel is fixed to the wall.\n";
      return false;
   }
   if(s==ENT_PASSENGER && !hasItem(inv, ic, ENT_MEDICAL_KIT)){
      cout<<"The passenger is hurt. You need a Medical Kit first.\n";
      return false;
   }
   if(s==ENT_CAT && !hasItem(inv, ic, ENT_CAT_CARRIER)){
      cout<<"The cat is scared. You need the Cat Carrier first.\n";
      return false;
   }
   if(s==ENT_CABINET_TRAIN_KEY && !obj[OBJ_CABINET_UNLOCKED]){
      cout<<"The cabinet is locked. Find the code and use: unlock <code>\n";
      return false;
   }
   // rescuing is free, normal items go into the inventory
   if(s==ENT_PASSENGER){
      removeItem(inv, ic, ENT_MEDICAL_KIT);
      obj[OBJ_PASSENGER_RESCUED]=true;
      applyScoreDelta(sc, SCORE_RESCUE_PASSENGER);
      cout<<"You treated the passenger and led them to safety!\n";
   }
 else if(s==ENT_CAT){
   removeItem(inv, ic, ENT_CAT_CARRIER);
   obj[OBJ_CAT_SECURED]=true;
   applyScoreDelta(sc, SCORE_SECURE_CAT);
   cout<<"The cat is safe in the carrier!\n";
}
else if(s==ENT_ENERGY_PACK){
   applyResourceDelta(en, t, BONUS_ENERGY_PACK, 0);
   cout<<"Energy Pack collected. Energy +25.\n";
}
else if(s==ENT_EMERGENCY_TOOLKIT){
   applyResourceDelta(en, t, BONUS_EMERGENCY_TOOLKIT, 0);
   cout<<"Emergency Toolkit collected. Energy +15.\n";
}
else if(s==ENT_OBSERVATION_TOKEN){
   applyResourceDelta(en, t, 0, BONUS_OBSERVATION_TOKEN);
   cout<<"Observation Token collected. Time +15.\n";
}
else{
      if(!addItem(inv, ic, s)){
         cout<<"Your inventory is full.\n";
         return false;
      }
      applyResourceDelta(en, t, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
      cout<<"You picked up: "<<getEntityName(s)<<"\n";

      if(s==ENT_MASTER_KEY){
         obj[OBJ_MASTER_KEY]=true;
         applyScoreDelta(sc, SCORE_KEY_COLLECT);
      }
      else if(s==ENT_FUSE)
         obj[OBJ_FUSE_COLLECTED]=true;
      else if(s==ENT_LIFT_PASS){
         obj[OBJ_LIFT_PASS]=true;
         applyScoreDelta(sc, SCORE_LIFT_PASS);
      }
      else if(s==ENT_CAT_CARRIER)
         obj[OBJ_CAT_CARRIER]=true;
      else if(s==ENT_CABINET_TRAIN_KEY){
         obj[OBJ_TRAIN_KEY]=true;
         applyScoreDelta(sc, SCORE_TRAIN_KEY);
      }
   }
   // take it out of the room, the items after it move one step left
   for(int j=k; j<cnt-1; j++)
      re[f][r][j]=re[f][r][j+1];
   re[f][r][cnt-1]=ENT_NONE;
   cnt--;
   return true;
}
bool handleUseCommand(char s, int cf, int cr,
                      int& en, int& t, int& sc,
                      char inv[MAX_INVENTORY_CAPACITY], int& ic,
                      bool obj[NUM_OBJECTIVES]){
   if(!hasItem(inv, ic, s)){
      cout<<"You do not have that item.\n";
      return false;
   }
   if(s==ENT_FUSE){
      // the control panel is in floor 3, room 4
      if(cf != 3 || cr != 4){
         cout<<"The control panel is in Floor 3, Room 4.\n";
         return false;
      }
      if(!installFuseControlPanel(inv, ic, obj, sc)){
         cout<<"The control panel already has a fuse.\n";
         return false;
      }
      applyResourceDelta(en, t, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
      if(obj[OBJ_LIFT_PASS])
         cout<<"Fuse installed. Lift 2 is working now!\n";
      else
         cout<<"Fuse installed. Lift 2 will work when you also have the Lift Pass.\n";
      return true;
   }
   else if(s==ENT_CABINET_TRAIN_KEY){
   // the train is in floor 5, room 2
   if(cf != 5 || cr != 2){
      cout<<"The train is in Floor 5, Room 2.\n";
      return false;
   }
      if(obj[OBJ_TRAIN_PREPARED]){
         cout<<"The train is already prepared.\n";
         return false;
      }
      obj[OBJ_TRAIN_PREPARED]=true;
      applyScoreDelta(sc, SCORE_PREPARE_TRAIN);
      applyResourceDelta(en, t, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
      cout<<"You started the train with the Train Key. It is ready to leave!\n";
      return true;
   }
   else{
      cout<<"You cannot use that item right now.\n";
      return false;
   }
}
bool handleUnlockCabinetCommand(const char* code, int cf, int cr,bool obj[NUM_OBJECTIVES], int& sc,char re[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& cnt){
   // the cabinet is the ^ symbol in the room
   bool here=false;
   for(int k=0; k<cnt; k++){
      if(re[cf-1][cr-1][k]==ENT_CABINET_TRAIN_KEY)
         here=true;
   }
   if(!here){
      cout<<"There is no cabinet in this room.\n";
      return false;
   }
   if(obj[OBJ_CABINET_UNLOCKED]){
      cout<<"The cabinet is already open.\n";
      return false;
   }
   if(!obj[OBJ_CLUE_4] || !obj[OBJ_CLUE_2] || !obj[OBJ_CLUE_7]){
      cout<<"You have not found all the clues yet.\n";
      return false;
   }
   if(!verifyCabinetCode(code, obj)){
      cout<<"Wrong code. The cabinet stays locked.\n";
      return false;
   }
   obj[OBJ_CABINET_UNLOCKED]=true;
   applyScoreDelta(sc, SCORE_CABINET_UNLOCK);
   cout<<"The cabinet opens! The Train Key is inside. Take it with: collect ^\n";
   return true;
}
bool checkEndConditions(int en, int t, const bool obj[NUM_OBJECTIVES]){
   // won: passenger and cat are safe and the train is ready
   if(obj[OBJ_PASSENGER_RESCUED] && obj[OBJ_CAT_SECURED] && obj[OBJ_TRAIN_PREPARED])
      return true;
   // lost: no energy or no time left
   if(en<=0 || t<=0)
      return true;
   return false;
}
