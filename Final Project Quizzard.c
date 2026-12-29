#include <stdio.h>
#include <ctype.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

/* CONSTANTS */
#define TOTAL      8
#define CATEGORIES 4
#define MAX_SCORE  10   
#define TIME_LIMIT 20

/* Console colors */
#define BROWN  6
#define NORMAL 7
#define GREEN  10
#define CYAN   11
#define RED    12
#define PINK   13
#define YELLOW 14
#define WHITE  15

/* FUNCTION DECLARATIONS  */
void setColor(int color);
void showWelcome(void);
void showInstructions(void);
void showMenu(void);
void showGoodbye(void);
char getTimedAnswer(int seconds);
int  playQuiz(char name[], int cat);
void drawBadgeShape(int shape);
void showResult(char name[], int score, int cat);
char askPlayAgain(void);

/*GLOBAL VARIABLES*/
int knockedOut = 0;
int correctAnswers = 0;

/*QUIZ DATA*/
char categoryNames[CATEGORIES][40] = {
    "C Programming",
    "General Knowledge",
    "Physics",
    "Trending Memes"
};

char questions[CATEGORIES][TOTAL][100] = {
    { /* C Programming */
        "Which symbol ends a statement in C?",
        "Which function prints output in C?",
        "Which header file is needed for printf()?",
        "Which format specifier is used for an integer?",
        "Which loop always runs at least once?",
        "Which keyword exits a loop immediately?",
        "What is the first index of an array in C?",
        "If x = 5, what does printf(\"%d\", x++); print?"
    },
    { /* General Knowledge */
        "What is the capital of Pakistan?",
        "Who is the founder of Pakistan?",
        "Who is the national poet of Pakistan?",
        "Which is the highest mountain in Pakistan?",
        "Which is the largest planet in our solar system?",
        "What is the national animal of Pakistan?",
        "How many continents are there?",
        "In which year was the Pakistan Resolution passed?"
    },
    { /* Physics */
        "What is the SI unit of force?",
        "What is the SI unit of electric current?",
        "What is the SI unit of energy?",
        "What is the SI unit of power?",
        "What is the approximate value of g on Earth?",
        "Which of these is a scalar quantity?",
        "What is the approximate speed of light in vacuum?",
        "\"Every action has an equal and opposite reaction\" is Newton's:"
    },
    { /* Trending Memes */
        "Complete the line: Yeh hamari car hai, aur yeh hamari ____ ho rahi hai",
        "Complete the line: Yeh bik gayi hai ____",
        "Complete the viral line: Welcome to BMWWWWWRRRRR ________",
        "Exams me marks achey nhi aey to kia karengy?",
        "Fill in the blank: Stop being so ____ about this, Tumhe lagta hai you have the ____?",
        "Complete Ravi Kishan's famous dialogue: Money ________",
        "Complete the line: My pledge is that i'll be a ______",
        "Which line is correct?"
    }
};

char options[CATEGORIES][TOTAL][4][40] = {
    { /* C Programming */
        {":", ";", ".", ","},
        {"scanf()", "getch()", "printf()", "main()"},
        {"stdio.h", "conio.h", "math.h", "string.h"},
        {"%f", "%c", "%s", "%d"},
        {"for", "while", "do-while", "None of these"},
        {"continue", "break", "return", "goto"},
        {"0", "1", "-1", "2"},
        {"4", "6", "5", "Error"}
    },
    { /* General Knowledge */
        {"Lahore", "Karachi", "Islamabad", "Peshawar"},
        {"Liaquat Ali Khan", "Muhammad Ali Jinnah", "Allama Iqbal", "Sir Syed Ahmad Khan"},
        {"Faiz Ahmed Faiz", "Mirza Ghalib", "Allama Iqbal", "Ahmed Faraz"},
        {"Nanga Parbat", "Tirich Mir", "Rakaposhi", "K2"},
        {"Saturn", "Jupiter", "Neptune", "Earth"},
        {"Markhor", "Lion", "Snow leopard", "Camel"},
        {"5", "6", "7", "8"},
        {"1930", "1940", "1946", "1947"}
    },
    { /* Physics */
        {"Joule", "Newton", "Watt", "Pascal"},
        {"Volt", "Ohm", "Ampere", "Coulomb"},
        {"Watt", "Newton", "Hertz", "Joule"},
        {"Watt", "Joule", "Volt", "Pascal"},
        {"9.8 m/s^2", "98 m/s^2", "0.98 m/s^2", "1.8 m/s^2"},
        {"Force", "Velocity", "Mass", "Acceleration"},
        {"3 x 10^6 m/s", "3 x 10^10 m/s", "3 x 10^5 m/s", "3 x 10^8 m/s"},
        {"First law", "Second law", "Third law", "Law of gravitation"}
    },
    { /* Trending Memes */
        {"fighting", "pawri", "dawat", "shaadi"},
        {"gormint", "market", "team", "gaari"},
        {"Sabka hoga apna plot", "Sabka hoga apna ghar", "Sabka hoga apna bangla", "Sabka hoga apna flat"},
        {"Parhengy", "Dua karengy", "Grout bhar Dengy", "Sojaengy"},
        {"Sweet, Aura", "Bitter, Clout", "Chill, Simp", "Salty, Rizz"},
        {"comes and goes, my brother", "is temporary, my brother", "talks, my brother", "follows, my brother"},
        {"mechanic", "pilot", "driver", "teacher"},
        {"Acha ge, kya baat hai", "Acha ge, esa kyun hai", "Acha ge, esa hai kia", "Acha ge, wesa hai kia"}
    }
};

char answers[CATEGORIES][TOTAL] = {
    {'B', 'C', 'A', 'D', 'C', 'B', 'A', 'C'},   /* C Programming     */
    {'C', 'B', 'C', 'D', 'B', 'A', 'C', 'B'},   /* General Knowledge */
    {'B', 'C', 'D', 'A', 'A', 'C', 'D', 'C'},   /* Physics           */
    {'B', 'A', 'B', 'C', 'D', 'D', 'B', 'C'}    /* Trending Memes    */
};

/* MAIN*/
int main(void)
{
    int choice;
    int score;
    char name[50] = "";

    showWelcome();
    showInstructions(); 

    while (1)
    {
        showMenu();

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            choice = 0;
        }

        if (choice == CATEGORIES + 1)   /* Exit */
        {
            break;
        }

        if (choice < 1 || choice > CATEGORIES)
        {
            setColor(RED);
            printf("\nInvalid choice! Enter a number from 1 to 5.\n");
            setColor(NORMAL);
            continue;
        }

        setColor(GREEN);
        printf("\nCategory selected: %s\n", categoryNames[choice - 1]);

        /* Ask name only the first time */
        if (name[0] == '\0')
        {
            setColor(WHITE);
            printf("Enter your name: ");
            setColor(YELLOW);
            scanf(" %49[^\n]", name);
            setColor(NORMAL);
        }

        score = playQuiz(name, choice - 1);
        showResult(name, score, choice - 1);

        if (askPlayAgain() == 'N')
        {
            break;
        }
    }

    showGoodbye();
    return 0;
}

/* SCREENS */
void setColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void showWelcome(void)
{
    setColor(CYAN);
    printf("****************************************\n");
    printf("*                                      *\n");
    setColor(YELLOW);
    printf("*         WELCOME TO QUIZZARD!         *\n");
    setColor(WHITE);
    printf("*   A Simple C Programming Quiz Game   *\n");
    setColor(CYAN);
    printf("*                                      *\n");
    printf("****************************************\n");
    setColor(NORMAL);
}

void showInstructions(void)
{
    setColor(CYAN);
    printf("\n--------------- INSTRUCTIONS ---------------\n");
    setColor(WHITE);
    printf("1. Pick a category. Each has %d questions.\n", TOTAL);
    printf("2. Each question has four options: A, B, C and D.\n");
    printf("3. You have %d seconds per question.\n", TIME_LIMIT);
    printf("4. Press the letter of your answer.\n");
    printf("5. Time runs out = Wrong answer.\n");
    printf("6. Each normal correct answer gives 1 point.\n");
    printf("7. Last question is a Jackpot worth 3 points.\n");
    printf("8. Three wrong answers mean Knockout.\n");
    printf("9. Achievement badges are awarded at the end.\n");
    setColor(CYAN);
    printf("--------------------------------------------\n");
    setColor(NORMAL);
}

void showMenu(void)
{
    int i;

    setColor(CYAN);
    printf("\n================ QUIZZARD ================\n");
    setColor(WHITE);
    printf("Choose a category:\n");
    for (i = 0; i < CATEGORIES; i++)
    {
        printf("%d. %s\n", i + 1, categoryNames[i]);
    }
    printf("%d. Exit\n", CATEGORIES + 1);
    printf("Enter your choice: ");
    setColor(NORMAL);
}

void showGoodbye(void)
{
    setColor(CYAN);
    printf("\n========================================\n");
    printf("   Thank you for playing QUIZZARD!\n");
    printf("   Keep learning, keep laughing.\n");
    printf("   See you next time. Goodbye!\n");
    printf("========================================\n");
    setColor(NORMAL);
}

char getTimedAnswer(int seconds)
{
    time_t start = time(NULL);
    int lastShown = -1;
    int left;
    char ch;

    
    while (_kbhit())
    {
        _getch();
    }

    while (1)
    {
        left = seconds - (int)difftime(time(NULL), start);

        if (left <= 0)
        {
            printf("\n");
            return 0;
        }

        if (left != lastShown)
        {
            printf("\rTime left: %2d sec | Your answer (A/B/C/D): ", left);
            fflush(stdout);
            lastShown = left;
        }

        if (_kbhit())
        {
            ch = (char)toupper((unsigned char)_getch());

            if (ch >= 'A' && ch <= 'D')
            {
                printf("%c\n", ch);
                return ch;
            }
        }

        Sleep(50);
    }
}

int playQuiz(char name[], int cat)
{
    int i, j;
    int points;
    int score = 0;
    int wrongAnswers = 0;
    char answer;

    knockedOut = 0;
    correctAnswers = 0;

    setColor(CYAN);
    printf("\n----------------------------------------\n");
    setColor(GREEN);
    printf("  Good luck, %s!\n", name);
    setColor(WHITE);
    printf("  Category : %s\n", categoryNames[cat]);
    printf("  Time     : %d seconds per question\n", TIME_LIMIT);
    setColor(CYAN);
    printf("----------------------------------------\n");
    setColor(NORMAL);

    for (i = 0; i < TOTAL; i++)
    {
        /* Show the question */
        setColor(CYAN);
        printf("\nQuestion %d of %d\n", i + 1, TOTAL);

        if (i == TOTAL - 1)
        {
            setColor(PINK);
            printf("\n*** JACKPOT QUESTION - 3 POINTS! ***\n");
        }

        setColor(YELLOW);
        printf("%s\n", questions[cat][i]);

        setColor(WHITE);
        for (j = 0; j < 4; j++)
        {
            printf("  %c. %s\n", 'A' + j, options[cat][i][j]);
        }
        setColor(NORMAL);

        answer = getTimedAnswer(TIME_LIMIT);

        /* Check the answer */
        if (answer == answers[cat][i])
        {
            points = (i == TOTAL - 1) ? 3 : 1;
            score += points;
            correctAnswers++;

            setColor(GREEN);
            printf("Correct!\n");
            if (i == TOTAL - 1)
            {
                printf("JACKPOT! You earned %d points!\n", points);
            }
            else
            {
                printf("You earned %d point!\n", points);
            }
        }
        else
        {
            wrongAnswers++;

            setColor(RED);
            printf("%s The correct answer is %c.\n",
                   answer == 0 ? "Time's up!" : "Wrong!", answers[cat][i]);
        }
        setColor(NORMAL);

        if (wrongAnswers >= 3)
        {
            knockedOut = 1;

            setColor(RED);
            printf("\n========================================\n");
            printf("         PLAYER KNOCKED OUT!\n");
            printf("   You gave 3 wrong answers.\n");
            printf("             GAME OVER!\n");
            printf("========================================\n");
            setColor(NORMAL);

            break;
        }
    }

    return score;
}

void drawBadgeShape(int shape)
{
    switch (shape)
    {
        case 0:
            setColor(CYAN);
            printf("           /\\\n");
            printf("          /  \\\n");
            printf("         /    \\\n");
            printf("         \\    /\n");
            printf("          \\  /\n");
            printf("           \\/\n");
            break;

        case 1:
            setColor(YELLOW);
            printf("        +--------+\n");
            printf("        |        |\n");
            printf("        |        |\n");
            printf("        +--------+\n");
            break;

        case 2:
            setColor(WHITE);
            printf("           .-\"\"-.\n");
            printf("          /      \\\n");
            printf("         |        |\n");
            printf("          \\      /\n");
            printf("           '-..-'\n");
            break;

        case 3:
            setColor(BROWN);
            printf("     +--------------------+\n");
            printf("     |                    |\n");
            printf("     +--------------------+\n");
            break;
    }
}

void showResult(char name[], int score, int cat)
{
    float percentage = (float)score * 100 / MAX_SCORE;
    int shape;
    const char *badgeTitle;

    setColor(CYAN);
    printf("\n================ RESULT ================\n");
    setColor(NORMAL);
    printf("Player          : %s\n", name);
    printf("Category        : %s\n", categoryNames[cat]);
    printf("Total Questions : %d\n", TOTAL);
    printf("Correct Answers : %d\n", correctAnswers);
    printf("Score           : %d / %d\n", score, MAX_SCORE);
    printf("Percentage      : %.1f%%\n", percentage);
    printf("Status          : %s\n",
           knockedOut ? "KNOCKED OUT!" : "Quiz Completed!");

    printf("\n----------- ACHIEVEMENT BADGE -----------\n");

    /* Pick the shape and title based on the score */
    if (score == MAX_SCORE)
    {
        shape = 0;
        badgeTitle = "DIAMOND QUIZ MASTER!";
    }
    else if (score >= 7)
    {
        shape = 1;
        badgeTitle = "GOLD ACHIEVER!";
    }
    else if (score >= 4)
    {
        shape = 2;
        badgeTitle = "SILVER ACHIEVER!";
    }
    else
    {
        shape = 3;
        badgeTitle = "BRONZE BEGINNER!";
    }

    drawBadgeShape(shape);
    printf("\n%s\n", badgeTitle);

    setColor(CYAN);
    printf("*********************\n");
    setColor(NORMAL);
}


char askPlayAgain(void)
{
    char again;

    while (1)
    {
        printf("\nDo you want to play again? (Y/N): ");
        scanf(" %c", &again);
        again = (char)toupper((unsigned char)again);

        if (again == 'Y' || again == 'N')
        {
            return again;
        }

        printf("Invalid input! Enter Y or N.\n");
    }
}
