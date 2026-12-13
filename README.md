# Number Guessing Game

A C console game about matching six numbers **in the right positions**.
Each target is between 1 and 10 inclusive. No number occurs more than twice in the target sequence.

## Play

1. Choose **D** to start a round.
2. Enter one whole number per line. Invalid entries do not use up a guess.
3. Compare your guesses with the target and check your score.
4. After the results, return to the welcome screen and press D for another round.

On Windows, menu keys work immediately. Press Esc or Q at the welcome
or results screen, then Y to quit or N to return to the menu.
On Linux and macOS, use Q and press Enter after each menu choice.
The green welcome and purple game screens use the Windows console.

## Example round

    Numbers entered:    2  7  5 10  3  1
    Numbers produced:   2  5  7 10  8  1
    Correct guesses: 3/6
    Congratulations, you guessed 3 numbers. Your score: 1000

Positions 1, 4 and 6 match. The swapped 5 and 7 earn no points.
Zero matches score zero. Otherwise the score is 10 raised to the number of matches.

## Build and run

With GCC in Windows PowerShell:

    gcc -std=c11 -Wall -Wextra main.c -o game.exe
    .\game.exe

With GCC or Clang on Linux or macOS:

    cc -std=c11 -Wall -Wextra main.c -o game
    ./game

With Visual Studio, add main.c to an empty C++ project and run it as C.

## What I practiced

- Comparing arrays by index and limiting repetitions by counting earlier occurrences
- Validating input with fgets and strtol
- Keeping each round's score local to the round
