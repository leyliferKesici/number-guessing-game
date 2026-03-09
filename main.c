#define _CRT_SECURE_NO_WARNINGS//To use scanf instead of scanf_s
#include <stdio.h>
#include<stdlib.h>//for both srand and backgrounds and the rand command
#include<time.h>//Making the random number change over time
#include <conio.h>//for _getch command
#define esc 27

int main(); void escControl(char key);//I have predefined functions so I can call them within each other.
int guess[6];/*A series of predicted numbers*/  int random[6];/*The order of numbers produced by the computer*/ int i;/*for loops*/
int correctGuess = 0;/*Variable used to equate computer generated numbers with predicted numbers.*/
int main()
{
	srand(time(NULL));//To generate different random numbers each time the function is called
	//If we use this it always produces the same number
	for (i = 0; i < 6; i++)
	{
		int newNmbr;//computer generated number
		int repeatNmbr;//To avoid more than 2 repetitions
		do {
			repeatNmbr = 0;
			newNmbr = rand() % 10 + 1; //Generates numbers 1-10
			for (int j = 0; j < i; j++)/*We check whether the generated numbers are equal to each other.
            I haven't defined J here from the beginning because I'm only using it within this loop. 
			If I used it outside I would have to define it before the loop. */
			{
				if (random[j] == newNmbr)
				{
					repeatNmbr++;
				}
			}
		} while (repeatNmbr >= 2);//When the same digit is produced, it will go back to the beginning and select a new digit thanks to DO-WHILE.

		random[i] = newNmbr; //Array containing at most 2 of the same number
	}

	system("CLS");
	system("color 2F");//green background white text
	printf("\n\n\n\t\t          NUMBER GUESSING GAME\n\t\t             WELCOME\n\t\t\t\t");
	printf("\n\n\t\tGuess 6 numbers\n\t\tPress D or d to continue");
	printf("\n\n\t\tPress ESC button to EXIT\n\n");
	char key = _getch();//Since we get character
	if (key == esc) { escControl(key); }
	else if (key == 'D' || key == 'd')
	{
		for (i = 0; i < 6; i++)//To avoid leaving the game before entering 6 numbers
		{
			system("cls");
			system("color 5F");//purple background white text
			printf("\n\n\n\t\t\tNUMBER GUESSING GAME\n\t\t\t\t");
			printf("\n\n\t\tEnter numbers between 1-10.\n\t\t");
			printf("\n\n\t\t%d. enter the number: ", i + 1);
			scanf("%d", &guess[i]);
			if (guess[i] == random[i]) { correctGuess++; }
		}

		printf("\n\n\t\tNumbers entered:");
		for (i = 0; i < 6; i++)
		{
			printf("%d ", guess[i]);
		}
		printf("\n\n\t\tNumbers produced:");
		for (i = 0; i < 6; i++)
		{
			printf("%d ", random[i]);
		}
		printf("\n\n\t\tNumber of guesses: %d\n\n\t\t", correctGuess);
		if (correctGuess == 6) { printf("BINGO! Congratulations! You know all the numbers. Your score: 1000000"); }
		else if (correctGuess == 5) { printf("Congratulations, you guessed 5 numbers. Your score: 100000"); }
		else if (correctGuess == 4) { printf("Congratulations, you guessed 4 numbers. Your score: 10000"); }
		else if (correctGuess == 3) { printf("Congratulations, you guessed 3 numbers. Your score: 1000"); }
		else if (correctGuess == 2) { printf("Congratulations, you guessed 2 numbers. Your score: 100"); }
		else if (correctGuess == 1) { printf("Congratulations, you guessed 1 numbers. Your score: 10"); }
		else { printf("Unfortunately you didn't know any numbers. Your score: 0"); }

		printf("\n\n\t\tPress any key to try again");
		key = _getch();
		if (key == esc)
		{
			system("cls");
			system("color 5F");
			escControl(key);
		}
		else { main(); }
	}
	else { main(); }
}

void escControl(char key)
{
	if (key == esc)
	{
		printf("\n\n\n\n\n\nAre you sure you want to quit? (Y/N)");
		key = _getche();
		if (key == 'Y' || key == 'y')
		{
			system("cls");
			printf("You are logged out");
			/*Normally, I would put return here, but the screen turned off
			immediately and even the text could not be read, so I used the getch command.*/
			key = _getch();//To prevent the user from leaving the page without pressing a key


		}
		else
		{
			system("cls");
			main();
		}
	}
}
