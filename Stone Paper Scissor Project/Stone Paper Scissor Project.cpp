// Stone Paper Scissor Project.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
using namespace std;

enum enGameChoices{Paper = 1 , Rock = 2 , Scissors = 3};

enum enGameResult{win = 1 , draw = 2 , lose = 3};

short RandomNumber(int From, int To) {
	return rand() % (To - From + 1) + From;
}

enGameChoices PlayerChoice() {
	int PlayerChoice;
	do {
		cout << "your choice: [1]: Paper , [2]: Rock , [3]: scissors ?";
		cin >> PlayerChoice;
	} while (PlayerChoice > 3 || PlayerChoice <= 0);
		return (enGameChoices)PlayerChoice;

}

string PrintPlayersChoices(enGameChoices PlayersChoices) {
	switch (PlayersChoices) {
	case enGameChoices::Paper:
		return "Paper";

	case enGameChoices::Rock:
		return "Rock";

	case enGameChoices::Scissors:
		return "Scissors";
	}

}

enGameChoices ComputerChoice() {
	short ComputerChoice = RandomNumber(1, 3);
	return (enGameChoices)ComputerChoice;
}

short HowManyRounds() {
	int Rounds = 0;
	do {
		cout << "How many rounds you want to play from 1 to 10 ?\n";
		cin >> Rounds;
	} while(Rounds > 10|| Rounds <= 0);
	return Rounds;

}

enGameResult DefineWinner(enGameChoices player , enGameChoices computer)
{
	switch (player) {
	case enGameChoices::Paper:
		if (computer == enGameChoices::Paper) {
			return enGameResult::draw;
		}
		else if (computer == enGameChoices::Rock) {
			return enGameResult::win;
		}
		else if (computer == enGameChoices::Scissors) {
			return enGameResult::lose;
		}

	case enGameChoices::Rock:
		if (computer == enGameChoices::Paper) {
			return enGameResult::lose;
		}
		else if (computer == enGameChoices::Rock) {
			return enGameResult::draw;
		}
		else if (computer == enGameChoices::Scissors) {
			return enGameResult::win;
		}

	case enGameChoices::Scissors:
		if (computer == enGameChoices::Paper) {
			return enGameResult::win;
		}
		else if (computer == enGameChoices::Rock) {
			return enGameResult::lose;
		}
		else if (computer == enGameChoices::Scissors) {
			return enGameResult::draw;
		}
	
	}
};

string PrintRoundWinner(enGameResult GameResult) {
	switch (GameResult) {
	case enGameResult::win:
		return "Player";

	case enGameResult::lose:
		return "Computer";

	case enGameResult::draw:
		return "No Winner";
	}
}

void ScreenState(enGameResult GameResult) {
	switch (GameResult) {
	case enGameResult::win:
		system("color 2E");
		break;


	case enGameResult::lose:
		cout << "\a";
		system("color 47");
		break;

	case enGameResult::draw:
		
		system("color E0");
		break;
	}
	
}

void RoundBoard(int Round , string PlayerChoice , string ComputerChoice , string Winner){
	cout << "--------------- round[" << Round << "---------------\n\n";
	cout << "Player1 choice: " << PlayerChoice << endl;
	cout << "computer choice: " << ComputerChoice << endl;
	cout << "Round Winner: " << Winner << endl;
	cout << "--------------------------------------\n\n";

   
}

void GameResult(int PlayerScore, int ComputerScore, int DrawTimes , int NumberOfRound, string FinalWinner) {
	cout<<"\t\t-------------------------------------\n";
	cout << "*** Game Over ***" << endl;
	cout <<"\t\t-------------------------------------\n";
	cout << "\t\t-------------{Game Result}-----------\n";
	cout << "Round Played: " << NumberOfRound << endl;
	cout << "player1 won times: " << PlayerScore << endl;
	cout << "Computer won times: " << ComputerScore << endl;
	cout << "draw times: " << DrawTimes << endl;
	cout << "Final winner: " << FinalWinner << endl;
	cout << "\t\t-------------------------------------\n";
}

void StartGame() {
	bool PlayAgain;
	do {
		
		int PlayerWonTimeCounter = 0;
		int ComputerWonTime = 0;
		int DrawTimes = 0;
		string FinalWinner = "";

		int NumberOfRounds = HowManyRounds();
		for (int i = 1; i <= NumberOfRounds; i++) {
			cout << "Round[" << i << "] begins:\n";
			enGameChoices player1 = PlayerChoice();
			enGameChoices Computer = ComputerChoice();
			string Player1Choice = PrintPlayersChoices(player1);
			string ComputerChoice = PrintPlayersChoices(Computer);
			enGameResult Winner = DefineWinner(player1, Computer);
			string PrintWinner = PrintRoundWinner(Winner);
			ScreenState(Winner);
			RoundBoard(i, Player1Choice, ComputerChoice, PrintWinner);
			
			switch (Winner) {
			case enGameResult::win:
				PlayerWonTimeCounter++;
				break;

			case enGameResult::lose:
				ComputerWonTime++;
				break;

			case enGameResult::draw:
				DrawTimes++;
				break;
			}
				

		}
		if (PlayerWonTimeCounter > ComputerWonTime) {
			FinalWinner = "Player";
		}
		else if(PlayerWonTimeCounter == ComputerWonTime){
			FinalWinner = "No winner ";

		}
		else {
			FinalWinner = "computer";
		}

		GameResult(PlayerWonTimeCounter, ComputerWonTime, DrawTimes, NumberOfRounds, FinalWinner);
		cout << "do you want to play again(1,0)? ";
		cin >> PlayAgain;

	}while (PlayAgain == true);
	
}

int main()
{
	srand((unsigned)time(NULL));
	StartGame();

}

