#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

enum engamechoice{stone=1,paper=2,scissor=3};
enum enwinner {player=1,computer=2,draw=3};

struct stRaoundinfo{

 short roundnumber;
 engamechoice  playerchoice;
 engamechoice computerchoice;
 enwinner winner;
 string winnername;
};

struct stGameresults{

short Gamerounds=0;
short playerwintimes=0;
short computerwintimes=0;
short drawtimes=0;
enwinner Gamewinner;
string winnername="";};

int randomnumber(int from, int to){

int randnumber = rand() % (to-from+1)+from;
return randnumber; }

engamechoice getcomputerchoice(){
 return   (engamechoice)randomnumber(1,3);
}

enwinner whowintheround(stRaoundinfo Roundinfo){

    if(Roundinfo.playerchoice==Roundinfo.computerchoice)
        return enwinner::draw;

        switch(Roundinfo.playerchoice){

        case engamechoice::stone:

        if (Roundinfo.computerchoice==engamechoice::paper) {return enwinner::computer;} break;

        case engamechoice::paper:

        if (Roundinfo.computerchoice==engamechoice::scissor) {return enwinner::computer;}break;

        case engamechoice::scissor:

        if (Roundinfo.computerchoice==engamechoice::stone) {return enwinner::computer;}break; }

      return enwinner::player;
     }

enwinner whowinthegame(short playerwintimes,short computerwintimes) {

if(playerwintimes>computerwintimes) return enwinner::player;
else if (playerwintimes<computerwintimes) return enwinner::computer;
else return enwinner::draw; }

string  winnername(enwinner winner){

string arrwinnername[3]{ "player", "computer", "draw" };
return arrwinnername[winner-1]; }

stGameresults fillGameresult(int gamerounds,short playerwintimes,short computerwintimes,short drawtimes){

stGameresults  Gameresults;

Gameresults.Gamerounds = gamerounds;
Gameresults.playerwintimes = playerwintimes;
Gameresults.computerwintimes = computerwintimes;
Gameresults.drawtimes = drawtimes;
Gameresults.Gamewinner = whowinthegame(playerwintimes,computerwintimes);
Gameresults.winnername = winnername(Gameresults.Gamewinner);

return Gameresults;
}

 string choicename(engamechoice choice) {
 string arrgamechoice[3]={ "stone", "paper", "scissore" };
 return arrgamechoice[choice-1]; }

 void  setwinnerscreencolor(enwinner winner){

     switch(winner)
     {
    case enwinner::player:
        system("color 2F");break;
    case  enwinner::computer:
        system("color 4F");
        cout << "\a";break;
    default : system("color 8F");break;
     }
 }

engamechoice readplayerchoice(){
short choice=0;
do{
     cout << "your choice :[1]stone,[2]paper,[3]scissore ? ";
     cin >> choice;
} while(choice<1||choice>3);
return (engamechoice)choice; }

void printroundresult(stRaoundinfo Roundinfo){

cout << "\n_______Round [" << Roundinfo.roundnumber << "] _________\n\n";
cout << "Player choice: " << choicename(Roundinfo.playerchoice) << endl;
cout << "Computer choice: " << choicename(Roundinfo.computerchoice) << endl;
cout << "Round winner: [" << Roundinfo.winnername << "]\n";
cout << "____________________________________________________\n" << endl; }

stGameresults PlayGame(short Howmanyrounds){

stRaoundinfo Roundinfo;

 short Playerwintimes=0,Computerwintimes=0,Drawtimes=0;
 for (short gameround=1;gameround<=Howmanyrounds;gameround++){

  cout << "\nRound [" << gameround << "] begins:\n";
 Roundinfo.roundnumber = gameround;
 Roundinfo.playerchoice = readplayerchoice();
 Roundinfo.computerchoice = getcomputerchoice();
 Roundinfo.winner = whowintheround(Roundinfo);
 Roundinfo.winnername = winnername(Roundinfo.winner);

setwinnerscreencolor(Roundinfo.winner);

 if (Roundinfo.winner==enwinner::player)
    Playerwintimes++;
else if (Roundinfo.winner==enwinner::computer)
    Computerwintimes++;
else Drawtimes++;

printroundresult(Roundinfo);
 }
 return fillGameresult(Howmanyrounds,Playerwintimes,Computerwintimes,Drawtimes);
 }

string tabs(short numberoftabs){
    string t="";
    for (short i=1;i<numberoftabs;i++){
     t=t+"\t";
     cout << t;
    }
    return t;
}

void showgameoverscreen(){
cout << tabs(2) << "____________________________________\n\n";
cout << tabs(2) << "        + + + G A M E O V E R + + + \n";
cout << tabs(2) << "_____________________________________\n\n";
}

void showfinalgameresults(stGameresults GameResults){
 cout << tabs(2) <<  "___________________[GAME RESULTS]______________\n\n";
 cout << tabs(2) << "    Rounds     :" << GameResults.Gamerounds << endl;
 cout << tabs(2) << "    Player wins : " << GameResults.playerwintimes << endl;
 cout << tabs(2) << "    Computer wins : " << GameResults.computerwintimes << endl;
 cout << tabs(2) << "    Draws times : " << GameResults.drawtimes << endl;
 cout << tabs(2) << "    Final Result : " << GameResults.winnername << endl;
 cout << tabs(2) << "__________________________________________________\n\n";
}

short readhowmanyrounds(){

    short GameRounds = 1;
    do {
        cout << "How many rounds you want?(1 to 10)\n";
        cin >> GameRounds;
    } while (GameRounds<1||GameRounds>10);

   return GameRounds;
}

void resetscreen(){
    system("cls");
    system("color 0F");
}

 void startthegame(){

 char playagain='Y';

 do { resetscreen();
 stGameresults Gameresult = PlayGame(readhowmanyrounds());
 showgameoverscreen();
 showfinalgameresults(Gameresult);

 cout<< tabs(3) << "\ndo you want to play again? (Y/N): ";
 cin >> playagain;

  } while(playagain=='Y'||playagain=='y'); }

 int main()
 {
 srand((unsigned)time(NULL));
 startthegame();
 return 0;
 }
