#include<iostream>
#include<cstdlib>

using namespace std;

enum enGame { Stone = 1, Paper = 2, Scissors = 3 };

struct stGameResult { int DrawGame;int  UserResult;int ComputerResult; };

string GameChoice(int Number)
{
	if (Number == 1)
		return "Stone";
	else if (Number == 2)
		return "Paper";
	else
		return "Scissors";
}

int RandomNumber(int From, int To)
{
	int random = rand() % (To - From + 1) + From;
	return random;
}

int ReadPositiveNumber(string Message)
{
	int Number;
	do
	{
		cout << Message ;
		cin >> Number;
	} while (Number <= 0);
	return Number;
}

int GetComputerChoice()
{
	int ComputerChoice = RandomNumber(1, 3);
	return ComputerChoice;
}

int GetPlayer1Choice()
{
	int Player1Choice;
	do {
		Player1Choice = ReadPositiveNumber("Your Choice : ([1]:stone) , ([2]: Paper) , ([3]:Scissors) ? ");
	} while (Player1Choice > 3);
	return Player1Choice;
}

stGameResult WhoWinnerInRound(int UserChoice, int ComputerChoice,stGameResult& GameResult)
{
	int Help = UserChoice - ComputerChoice;
	switch (Help)
	{
	case 0:
	{
		GameResult.DrawGame = GameResult.DrawGame + 1;
		system("color E0");
		cout<< "[ No Winner ]";
		break;
	}
	case -2:

	case 1 :
	{
		GameResult.UserResult = GameResult.UserResult + 1;
		system("color 2F");
		cout<< "[ Winner is User ]";
		break;
	}
	
	case 2:

	case -1:
	{
		GameResult.ComputerResult = GameResult.ComputerResult + 1;
		system("color 4F");
		cout<< "[ Winner is Computer ]";
		cout << "\a";
		break;
	}
	}
	return 	GameResult;
}

short ReadHowManyRounds()
{
	int Round;
	do
	{
		Round = ReadPositiveNumber("How Many Numbers of Round 1 To 10 ? ");
	} while (Round > 10);
	return Round;
}

void ShowRound(short HowManyRound, stGameResult& GameResult)
{
	int i = 1;int Player1Choice, ComputerChoice;
	while (i <= HowManyRound)
	{
		cout << "\nRound [" << i << "] begins :\n" << endl;
		Player1Choice = GetPlayer1Choice();
		ComputerChoice = GetComputerChoice();

		cout << "\n\n------------------Round [" << i << "]----------------------\n";
		cout << "Player1 Choice  : " << GameChoice( Player1Choice) << endl;
		cout << "Computer Choice : " << GameChoice( ComputerChoice) << endl;

		cout << "Round Winner : ";
		GameResult = WhoWinnerInRound(Player1Choice, ComputerChoice, GameResult);
		cout << "\n-------------------------------------------------\n";

		i++;

	}
}

string FindWinner(int Player1Choice,int ComputerChoice)
{
	if (Player1Choice > ComputerChoice)
	{
		return "[Winner is User ]";
	}
	else if (Player1Choice < ComputerChoice)
		return "[Winner is Computer ]";
	else
		return "[No winner]";
}

void ShowGameOver(stGameResult GameResult)
{
	cout<<"\n\n\t\t\t------------------------------------------------------- \n";
	
	cout << "\t\t\t\t\t+++  G a m e   O v e r  +++" << endl;
	
	cout << "\t\t\t-------------------------------------------------------- \n";

	cout << "\t\t\t------------------ [ Game Results ] -------------------- \n";

	cout << "\t\t\tGame Rounds        : " << GameResult.UserResult + GameResult.ComputerResult + GameResult.DrawGame << endl;

	cout << "\t\t\tPlayer1 won times  : " << GameResult.UserResult << endl;

	cout << "\t\t\tComputer won times : " << GameResult.ComputerResult << endl;

	cout << "\t\t\tDraw times         : " << GameResult.DrawGame << endl;

	cout << "\t\t\tFinal Winner       : " << FindWinner(GameResult.UserResult, GameResult.ComputerResult) << endl;
	
	cout << "\n\t\t\t---------------------------------------------------- \n";

}

void StartGame()
{
	char countinue = '\0';
	stGameResult GameResult;

	do
	{
		 GameResult.DrawGame = 0, GameResult.UserResult = 0, GameResult.ComputerResult = 0;
		system("color 07");
		ShowRound(ReadHowManyRounds(), GameResult);

		ShowGameOver(GameResult);

		cout << "\t\tDo you want to play again? Y/N ? ";
		cin >> countinue;
	} while (countinue == 'y' || countinue == 'Y');
}

int main()
{
	srand((unsigned)time(NULL));
	StartGame();
	return 0;
}

