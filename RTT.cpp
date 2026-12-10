// My main goal is to build a program with minimal dependencies
#include <iostream>
#include "rlutil.h" // Used to see key presses. Pulled from: https://github.com/tapio/rlutil
using namespace std;
using namespace rlutil; // Used to make rlutil cleaner in code (functions from rlutil will be commented to show)
int timetest (int ReactionDelay);
//void clearscreen();
int calcscore(int *array);
int main(){
	// Hide the delay text and add another indicator when ReactionDelay hits 0.
	// Make it save lowest scores for P1 and P2 to a file
	// Make a function to clear the file
	
	bool PlayerTurn=true; //True=Player1, False=Player2
	int ReactionTime, TurnIndex=0, P1total=0, P2total=0;
	//string nothing=0; // Burner variable for cin statement to wait for the player to hit enter
	int P1[3]={0,0,0};
	int P2[3]={0,0,0};
	int index=0;
	
	char askReplay;
	while (true){
		for (int a=0; a<3; a++){
			P1[a]=0;
			P2[a]=0;
		}
		P1total=0;
		P2total=0;
		TurnIndex=0;
		while (kbhit()){ // clear key buffer from kbhit so it can return false
				getkey();
		}
		setColor(LIGHTRED);
		cout<<"Player 1 press enter when ready!"<<endl;
		setColor(WHITE);
		cin.get();
		
		while(TurnIndex<3){
			unsigned volatile long garbagevalue[6]; //garbage variable for a garbage value
			for (int i=0; i<6; i++){
				garbagevalue[i]=(long long)&garbagevalue[i]*(i+1);
			}	
			int ReactionDelay;
			ReactionDelay=500; // SET DELAY
			ReactionDelay-=garbagevalue[index]%300; // SET DELAY MODIFIER
			cout<<"Delay: "<<ReactionDelay;
			ReactionTime=timetest(ReactionDelay);
			if (ReactionTime<0){
				ReactionTime-=ReactionTime*2; 
			}
			if (PlayerTurn==true){
				P1[TurnIndex]=ReactionTime;
				P1total=calcscore(P1);
				//cout<<ReactionTime;
			
				PlayerTurn=false;
			}
			else{
				P2[TurnIndex]=ReactionTime;
				P2total=calcscore(P2);
			
				TurnIndex++;
				PlayerTurn=true;
			}
			cout<<"P1 total delay: "<<P1total<<endl;
			cout<<"P2 total delay: "<<P2total<<endl;
			if (PlayerTurn==false){
				cout<<"Round "<<TurnIndex+1<<" of 3."<<endl;
				setColor(LIGHTRED);
				cout<<"Player 2 press enter when ready!"<<endl;
				setColor(WHITE);
				cin.ignore();
				cin.get();
			}
			else if (TurnIndex<3){
				cout<<"Round "<<TurnIndex+1<<" of 3."<<endl;
				setColor(LIGHTRED);
				cout<<"Player 1 press enter when ready!"<<endl;
				setColor(WHITE);
				cin.ignore();
				cin.get();
			}
			index++;
		}
		if (P1total<=5){
			setColor(LIGHTRED);
			cout<<"Player 1 is either Crazy, or Cheating..."<<endl;
			setColor(WHITE);
		}
		else if (P1total<=10){
			setColor(YELLOW);
			cout<<"Player 1 has Mythical Timing!"<<endl;
			setColor(WHITE);
		}
		else if (P1total<=25){
			setColor(YELLOW);
			cout<<"Player 1 has Legendary Timing!"<<endl;
			setColor(WHITE);
		}
		else if (P1total<=50){
			setColor(MAGENTA);
			cout<<"Player 1 has Epic Timing!"<<endl;
			setColor(WHITE);
		}
		else if (P1total<=100){
			setColor(BLUE);
			cout<<"Player 1 has Rare Timing!"<<endl;
			setColor(WHITE);
		}
		else if (P1total<=250){
			setColor(GREEN);
			cout<<"Player 1 has Uncommon Timing."<<endl;
			setColor(WHITE);
		}
		else if (P1total<=500){
			setColor(GREY);
			cout<<"Player 1 has Common Timing."<<endl;
			setColor(WHITE);
		}
		else{
			setColor(LIGHTRED);
			cout<<"Player 1... Lock in bro."<<endl;
			setColor(WHITE);
		}
		
		if (P2total<=5){
			setColor(LIGHTRED);
			cout<<"Player 2 is either Crazy, or Cheating..."<<endl;
			setColor(WHITE);
		}
		else if (P2total<=10){
			setColor(YELLOW);
			cout<<"Player 2 has Mythical Timing!"<<endl;
			setColor(WHITE);
		}
		else if (P2total<=25){
			setColor(YELLOW);
			cout<<"Player 2 has Legendary Timing!"<<endl;
			setColor(WHITE);
		}
		else if (P2total<=50){
			setColor(MAGENTA);
			cout<<"Player 2 has Epic Timing!"<<endl;
			setColor(WHITE);
		}
		else if (P2total<=100){
			setColor(BLUE);
			cout<<"Player 2 has Rare Timing!"<<endl;
			setColor(WHITE);
		}
		else if (P2total<=250){
			setColor(GREEN);
			cout<<"Player 2 has Uncommon Timing."<<endl;
			setColor(WHITE);
		}
		else if (P2total<=500){
			setColor(GREY);
			cout<<"Player 2 has Common Timing."<<endl;
			setColor(WHITE);
		}
		else{
			setColor(LIGHTRED);
			cout<<"Player 2... Lock in bro."<<endl;
			setColor(WHITE);
		}		
		askAgain:
		cout<<"Do you want to Replay? [Y or N]: ";
		cin>>askReplay;
		if ((askReplay=='Y')||(askReplay=='y')){
			msleep(500);
			cin.get();
		}
		else if ((askReplay=='N')||(askReplay=='n')){
			break;
		}
		else{
			goto askAgain;
		}
		
	}
}
int timetest (int ReactionDelay){
	bool KeyPressed=false;
	while (kbhit()){ // clear key buffer from kbhit so it can return false
		getkey();
	}


	while ((KeyPressed==false)&&(ReactionDelay>=-300)){
		msleep(5); // Pause 1 millisecond (rlutil function)																SLEEP STATEMENT
		ReactionDelay-=1; // Take 1 ms away from ReactionDelay
		//clearscreen();
		cls();
		cout<<"Delay: "<<ReactionDelay<<endl;
		cout<<"Press any key. Try to Click as close to Delay: 0!"<<endl;
		KeyPressed=kbhit(); // Checks if key is pressed, if not continue (rlutil)
	}
	if (KeyPressed==true){
		cout<<"You clicked within "<<ReactionDelay<<" Delay."<<endl;
		//cout<<KeyPressed<<endl;
		if (ReactionDelay<0){
			ReactionDelay=ReactionDelay*(-1);
		}
		return ReactionDelay;
	}
	else{
		cout<<"You did not click after 300ms!"<<endl;
		return 300;
	}
}
/*void clearscreen(){
	int a=0;
	while (a<50){
		cout<<"\n";
		a++;
	}
}*/
int calcscore(int *array){ // Used to add up all indexes in an array
	int count=0;
	for (int index=0; index<3; index++){
		count+=*(array+index);
	}
	return count;
}


