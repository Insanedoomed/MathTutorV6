# Math Tutor V6

A wizard-themed console math tutor written in C++, built up over six versions for
CSC150 Program Fundamentals I.

## Table of Contents

- [Summary](#summary)
- [Version History](#version-history)
- [Features](#features)
- [Saving and Loading](#saving-and-loading)
- [Console Colors](#console-colors)
- [New Concepts Used](#new-concepts-used)
- [Build and Run](#build-and-run)
- [Console Output](#console-output)
- [Function Reference](#function-reference)
- [Author](#author)

## Summary

Math Tutor is a C++ console program that quizzes the player on random addition,
subtraction, multiplication, and division problems. It greets the player by
name, shares a few wizard jokes, and tracks how they do along the way.

Each question allows three attempts. Three correct answers in a row level the
player up, which raises the number range by ten; a question missed on all three
attempts levels them down. When the player quits, the program prints a summary
table of every question, a letter grade for the session, and then offers to save
the game so it can be picked up again later.

## Version History

Each version is its own project and adds one layer to the same program.

| Version | Chapters | What it added |
| --- | --- | --- |
| **V1** | 1 | The program's intro, a prompt for the player's name, and one math question using two numbers set in code, followed by an end-of-program message. |
| **V2** | 2–3 | Random questions: numbers are seeded with `srand(time(0))` and a `switch` picks one of the four math types, with a `getline` name, non-negative subtraction, whole-number division, and a `default` case for an invalid math type. |
| **V3** | 4 | Game rules: three attempts per question with a numeric-input guard, leveling up and down, a range that grows by ten, an `enum MathType`, and a validated yes/no prompt around a `do-while` so the player can keep answering. |
| **V4** | 5 | The summary report: every question is stored in a 2D vector and printed after the game with `setw` columns, totals, and percent correct. |
| **V5** | 6–8 | Structure: the program is split into functions with prototypes in `mathtutor.h`, including a reusable yes/no prompt, so the intro, name, question, and report are each their own function. |
| **V6** | 9, 12 | Persistence: the 2D vector is saved to and loaded from `mathtutor.txt`, file and input errors are handled with `try` / `catch`, and the yes/no prompt is generalized to ask about saving and loading as well as replaying. |

## Features

- Wizard-themed header, ASCII art, and jokes
- Colored console output, with ANSI escapes enabled at startup on Windows
- Asks for the player's name and greets them
- Random questions using `+`, `-`, `*`, and `/` with whole-number answers
- Three attempts per question, with the correct answer shown after the last one
- Levels up after three correct answers and down after one missed question
- Question range grows by ten with each level
- Summary table listing every question and the attempts it took
- Letter grade from A+ to F based on the percent correct
- Save and load the game through `mathtutor.txt`

## Saving and Loading

The whole game is one 2D vector, and `mathtutor.txt` is that vector written one
question per line. Each line holds six integers: level, left number, math symbol
(stored as its character code), right number, correct answer, and the attempts it
took, where `0` means the question was missed.

### Saving

`SaveCurrentGame()` runs after the summary report. It asks with
`YesNoQuestion()`, writes the file, and reports how many questions were stored:

```text
Brayden, do you want to save your game (y=yes | n=no): y
Saving game, please wait...
4 questions saved to mathtutor.txt
Game saved successfully.
```

If the player answers no, it prints `Save game cancelled.` and returns to
`main()` without touching the file.

### Loading

`LoadPreviousGame()` runs right after the welcome. If `mathtutor.txt` is missing
the player is told it looks like they never played before; otherwise it asks,
reads every question back into the 2D vector, and resumes at the last level in
the file:

```text
Brayden, it looks like you played this game before.
Would you like to load your previous game (y=yes | n=no): y
Loading previous game. Please wait...
4 questions loaded from mathtutor.txt
Previous game loaded successfully.
```

Both functions throw a `runtime_error` if the file cannot be opened or fully
read, and `main()` calls each one inside `try` / `catch` so a bad file prints a
message instead of crashing.

## Console Colors

Every color is an ANSI escape code defined in `mathtutor.h`, and
`EnableAnsiColors()` turns them on when the program starts. Each constant
colors one part of the output:

| Constant | Color | Used for |
| --- | --- | --- |
| `INPUT_COLOR` | Bright cyan | What the player types |
| `BORDER_COLOR` | Yellow | Box borders and info panels |
| `ART_COLOR` | Magenta | The ASCII art |
| `TEXT_COLOR` | Bright blue | The wizard's dialogue |
| `GOOD_COLOR` | Green | Correct answers and correct totals |
| `BAD_COLOR` | Red | Wrong answers and incorrect totals |
| `RESET_COLOR` | Default | Returns the console to normal |

To recolor the program, change the escape number in the matching constant.

## New Concepts Used

- `switch` over an `enum MathType` for the four math types
- `srand()` / `rand()` with a seeded range that grows with the level
- `getline()` for names with spaces, `cin.clear()` and `cin.ignore()` for bad input
- `do-while` for repeated questions and a `for` loop for the three attempts
- User-defined functions with prototypes in `mathtutor.h`
- Single-dimension `vector` for the current question and a 2D `vector` for the game
- `push_back` to store questions and the attempts they took
- `<iomanip>` and `setw` to align the summary table
- `ifstream` and `ofstream` to save and load a game
- `try` / `catch` with `runtime_error` for file errors
- ANSI escape codes for color, enabled with the Windows console API

## Build and Run

```bash
cmake -S . -B build
cmake --build build
```

Run the resulting `MathTutorV6` executable (on Windows with the default
generator it is under `build\Debug\`). The program creates `mathtutor.txt` in
whatever directory it is run from, so running it from two places means two
separate saved games.

## Console Output

Every screenshot below is from the current build, so the colors and boxes match
the program as it runs now.

### Correct answer

![Correct answer](images/right-answer.png)

### Wrong answer

After the third miss the wizard gives up and shows the answer in a green box.

![Wrong answer](images/wrong-answer.png)

### Invalid input

`GetNumericValue()` rejects anything that is not a number and asks again instead
of breaking the input stream.

![Invalid input](images/invalid-question.png)

### Level, question number, and attempts left

![Level, question number, and attempts left](images/displaying-lqa.png)

### Asking for another question

![Asking for another question](images/ask-for-another-question.png)

### Leveling up

Three correct answers in a row raise the level and the number range.

![Leveling up](images/leveling-up.png)

### Leveling down

One missed question lowers the level and the range, down to level 1.

![Leveling down](images/leveling-down.png)

### Summary report

Every question from the session with the attempts it took, plus the four totals
and the average.

![Summary report](images/summary.png)

### Grade

The grade for the session in its own box after the summary.

![Grade](images/grade.png)

### Saving the game

![Saving the game](images/save-game.png)

### Loading a saved game

![Loading a saved game](images/load-game.png)

## Function Reference

### `DisplayGameIntro()`

Prints the program header, ASCII art, and wizard jokes.

![DisplayGameIntro](images/functionDisplayGameIntro.png)

### `GetUserName()`

Asks for the player's name and welcomes them.

![GetUserName](images/functionGetUserName.png)

### `GetNumericValue()`

Re-prompts until the player enters a valid number.

![GetNumericValue](images/functionGetNumericValue.png)

### `YesNoQuestion()`

Asks any yes/no question until the answer is `y`, `yes`, `n`, or `no`, so the
same prompt serves replay, save, and load.

![YesNoQuestion](images/functionAskToPlayAgain.png)

### `GiveThreeAttempts()`

Shows the level and attempts left, checks the answer, and reveals the correct
answer after the third miss.

![GiveThreeAttempts](images/functionGiveThreeAttempts.png)

### `CheckForLevelRangeChange()`

Decides whether the player levels up or down after each question.

![CheckForLevelRangeChange](images/functionCheckForLevelRangeChange.png)

### `GenerateRandomQuestions()`

Builds a random question for the current level's number range.

![GenerateRandomQuestions](images/functionGenerateRandomQuestions.png)

### `DisplaySummaryReport()`

Prints the question table, grand totals, and final grade.

![DisplaySummaryReport](images/functionDisplaySummaryReport.png)

### `SaveCurrentGame()`

Asks with `YesNoQuestion()`, then writes the 2D vector to `mathtutor.txt` and
reports how many questions were saved.

![SaveCurrentGame](images/functionSaveCurrentGame.png)

### `LoadPreviousGame()`

Asks, then reads `mathtutor.txt` back into the 2D vector and resumes at the last
level in the file.

![LoadPreviousGame](images/functionLoadPreviousGame.png)

## Author

Brayden Tolle ([@Insanedoomed](https://github.com/Insanedoomed))

Built with a partner on V3; peer review feedback is in
[PeerReview](PeerReview).

[Back to Top](#math-tutor-v6)
