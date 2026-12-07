/*****************************************************************************************************************************************************
Program: MathTutorV6
Programmers: Brayden Tolle
Date: 12/2/2026
Section 3: 12:00
Github Repo:https://github.com/Insanedoomed/MathTutorV6
Description: A wizard/magic themed math tutor for children

* Displays the intro featuring ASCII art and jokes

* Asks a simple math question which is checked for correctness

* Gives the user 3 attempts to get the question right

* After 3 correct answers the program levels up

* If there are 3 incorrect answers in a row, the user levels down

* Asks the user if they want to play again

* Stores every math question and answer then displays it at the end in a summary report

****************************************************************************************************************************************************/
#include <iostream> //required for cout and cin
#include <ctime> // for time seeding
#include <sstream> // ostringstream
#include <stdexcept> // runtime_error, caught when saving fails
#include "mathtutor.h"// Includes the prototypes so we can call the functions

using namespace std; //sets standard namespace

//start of the main function
int main() {

    EnableAnsiColors(); // must run first, before any input or output
    srand(time(0)); // Seed first; used to randomize the numeric operator (+,-,*,/)

    // used to store all the questions for a summary report
    vector<int> currentQuestion; // vector for the question we are on

    vector<vector<int> > questions; // holds every question for the summary report and the save file

    //initializing variables
    int LevelRange = LEVEL_RANGE; // turns it into a variable that later is used to check for equality
    int mathLevel = 1; // Current Math level
    int totalIncorrect = 0; // Current number of incorrect questions; used later for leveling down
    int totalCorrect = 0; // Current number of Correct questions; used for later for leveling up
    int questionNumber = 0; // To know what question number you're on (resets to 1 after each level)
    int oldLevel = mathLevel; // remember the level before the check

    string border = " |" + string(BOX_INNER, '-') + "|"; // builds the box's top/bottom line: " |" + 40 dashes + "|"
    string userName; // User's name
    string userInput = "?"; // User input
    bool isCorrect = false;// true if the user answered the current question correctly within 3 attempts

    DisplayGameIntro();// Displays the Game intro

    userName = GetUserName(); // Gets the username

    try {
        mathLevel = LoadPreviousGame(userName, questions); // asks to load; returns the level to resume at
    } catch (runtime_error &e) {
        cout << endl;
        cout << e.what() << endl;
    }
    LevelRange = mathLevel * LEVEL_RANGE; // keep the number range in step with the loaded level
    oldLevel = mathLevel; // so the level-change check doesn't think the level just changed


    // start of loop
    do {
        questionNumber++; // adds 1 to each question in a level

        try {
            currentQuestion = GenerateRandomQuestions(mathLevel); // current question's data: level, numbers, operator, answer, attempts used
        } catch (runtime_error &e) {
            cout << endl;
            cout << e.what() << endl;
            break; // no question was made, so leave the loop instead of asking it
        }

        isCorrect = GiveThreeAttempts(userName, currentQuestion, questionNumber); // current isCorrect data: userName, currentQuestion, questionNumber

        // if correct the add 1 to total correct then vise versa
        if (isCorrect) {
            totalCorrect++;
        } else {
            totalIncorrect++;
        }

        questions.push_back(currentQuestion); // attempts already added inside GiveThreeAttempts

        CheckForLevelRangeChange(totalCorrect, totalIncorrect, mathLevel, LevelRange); // Determines if you level down or not

        if (mathLevel != oldLevel) {   // level went up or down
            questionNumber = 0;        // next question will be #1
            oldLevel = mathLevel;      // remember the new level so this only runs once per level change
        }

        getline(cin, userInput); // Clears user input

        userInput = YesNoQuestion(userName + ", would you like another question");

    } while (userInput == "y" || userInput == "yes"); // User's answer to the yes or no


    DisplaySummaryReport(questions);

    try {
        SaveCurrentGame(userName, questions); // asks the user, then writes the 2D vector to the file
    } catch (runtime_error &e) {
        cout << endl;
        cout << e.what() << endl;
    }

    cout << "Keep Calm and do math!" << endl; // closing messages printed outside the box
    cout << "This is MathTutorV4, thanks for playing!" << endl;
    cout << "Thank you this is all for now!" << endl;

    return 0;
} // end of main