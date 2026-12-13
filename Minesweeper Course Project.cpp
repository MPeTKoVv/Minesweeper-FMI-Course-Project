#include <iostream>

using namespace std;

const int MATRIX_MAX_ROWS = 16;
const int MATRIX_MAX_COLS = 30;

const int BEGINNER_MATRIX_MAX_ROWS = 9;
const int BEGINNER_MATRIX_MAX_COLS = 9;
const int BEGINNER_MINES_COUNT = 10;

const int INTERMEDIATE_MATRIX_MAX_ROWS = 16;
const int INTERMEDIATE_MATRIX_MAX_COLS = 16;
const int INTERMEDIATE_MINES_COUNT = 40;

const int EXPERT_MATRIX_MAX_ROWS = 16;
const int EXPERT_MATRIX_MAX_COLS = 30;
const int EXPERT_MINES_COUNT = 99;


int main()
{
    int difficultyLevel;
    cout << "Please, choose difficulty level:" << endl;
    cout << "(1) Beginner" << endl;
    cout << "(2) Intermediate" << endl;
    cout << "(3) Expert" << endl;
    cout << "(Enter the the number in brackets): ";
    cin >> difficultyLevel;

    char matrix[MATRIX_MAX_ROWS][MATRIX_MAX_COLS];
    int currentRows;
    int currentCols;
    int currentMines;

    if (difficultyLevel == 1)
    {
        currentRows = BEGINNER_MATRIX_MAX_ROWS;
        currentRows = BEGINNER_MATRIX_MAX_COLS;
        currentMines = BEGINNER_MINES_COUNT;
    }
    else if (difficultyLevel == 2)
    {
        currentRows = INTERMEDIATE_MATRIX_MAX_ROWS;
        currentRows = INTERMEDIATE_MATRIX_MAX_COLS;
        currentMines = INTERMEDIATE_MINES_COUNT;
    }
    else if (difficultyLevel == 3)
    {
        currentRows = EXPERT_MATRIX_MAX_ROWS;
        currentRows = EXPERT_MATRIX_MAX_COLS;
        currentMines = EXPERT_MINES_COUNT;
    }


}