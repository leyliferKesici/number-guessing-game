#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#ifdef _WIN32
#include <conio.h>
#endif

enum { COUNT = 6, MAX_NUMBER = 10, ESC = 27 };

static int menu_key(void)
{
    fflush(stdout);
#ifdef _WIN32
    int key = _getch();
    if (key == 0 || key == 224) {
        (void)_getch();
        return 0;
    }
    return key;
#else
    int key = getchar();
    if (key != '\n' && key != EOF) {
        int ch;
        do { ch = getchar(); } while (ch != '\n' && ch != EOF);
    }
    return key;
#endif
}

static void screen(int welcome)
{
#ifdef _WIN32
    system(welcome ? "color 2F" : "color 5F");
    system("cls");
#else
    (void)welcome;
#endif
    puts("\n\t\tNUMBER GUESSING GAME\n");
}

// Count previous occurrences before accepting a new number.
static void generate_numbers(int numbers[])
{
    for (int i = 0; i < COUNT; i++) {
        int newNmbr, repeatNmbr;
        do {
            repeatNmbr = 0;
            newNmbr = rand() % MAX_NUMBER + 1;
            for (int j = 0; j < i; j++) {
                if (numbers[j] == newNmbr) repeatNmbr++;
            }
        } while (repeatNmbr >= 2);
        numbers[i] = newNmbr;
    }
}

static int read_guess(int position)
{
    char line[64];
    for (;;) {
        printf("Guess %d/%d (1-10): ", position, COUNT);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) return 0;

        char *end;
        long value = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\r') end++;
        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            do { ch = getchar(); } while (ch != '\n' && ch != EOF);
        } else if ((*end == '\n' || *end == '\0') &&
                   value >= 1 && value <= MAX_NUMBER) {
            return (int)value;
        }
        puts("Enter one whole number from 1 to 10.");
    }
}

static void show_numbers(const int numbers[])
{
    for (int i = 0; i < COUNT; i++) printf("%3d", numbers[i]);
    putchar('\n');
}

static void show_score(int matches)
{
    if (matches == 6) { printf("BINGO! Congratulations! You got all the numbers right. Your score: 1000000"); }
    else if (matches == 5) { printf("Congratulations, you guessed 5 numbers. Your score: 100000"); }
    else if (matches == 4) { printf("Congratulations, you guessed 4 numbers. Your score: 10000"); }
    else if (matches == 3) { printf("Congratulations, you guessed 3 numbers. Your score: 1000"); }
    else if (matches == 2) { printf("Congratulations, you guessed 2 numbers. Your score: 100"); }
    else if (matches == 1) { printf("Congratulations, you guessed 1 number. Your score: 10"); }
    else { printf("No matches this time. Your score: 0"); }
    putchar('\n');
}

static int play_round(void)
{
    int numbers[COUNT], guess[COUNT];
    int matches = 0; // Each round starts with a fresh score.
    generate_numbers(numbers);

    for (int i = 0; i < COUNT; i++) {
        screen(0);
        guess[i] = read_guess(i + 1);
        if (guess[i] == 0) return 0; // Input closed.
        if (guess[i] == numbers[i]) matches++;
    }
    printf("\nNumbers entered:  ");
    show_numbers(guess);
    printf("Numbers produced: ");
    show_numbers(numbers);
    printf("Correct guesses: %d/%d\n", matches, COUNT);
    show_score(matches);
    return 1;
}

static int confirm_exit(void)
{
    for (;;) {
        printf("\nAre you sure you want to quit? (Y/N) ");
        int key = menu_key();
        if (key == 'Y' || key == 'y' || key == EOF) return 1;
        if (key == 'N' || key == 'n') return 0;
    }
}

int main(void)
{
    srand((unsigned)time(NULL));
    for (;;) {
        screen(1);
        puts("\t\tWELCOME\n\nGuess 6 numbers between 1 and 10.");
#ifdef _WIN32
        puts("Press D to continue or Esc to exit.");
#else
        puts("Enter D  to continue or Q to exit. Press Enter after each choice.");
#endif
        int key = menu_key();
        if (key == EOF) break;
        if (key == 'd' || key == 'D') {
            if (!play_round()) break;
#ifdef _WIN32
            puts("\nPress any key to try again or Esc to exit.");
#else
            puts("\nPress Enter to try again or enter Q to exit.");
#endif
            key = menu_key();
            if (key == EOF) break;
        }
        if ((key == ESC || key == 'Q' || key == 'q') && confirm_exit()) break;
    }
#ifdef _WIN32
    system("color");
#endif
    puts("\nThanks for playing!");
    return 0;
}
