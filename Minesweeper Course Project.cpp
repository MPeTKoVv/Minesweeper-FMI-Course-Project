#include <iostream>

using namespace std;
int main()
{
    int difficultyLevel;
    cout << "Please, choose difficulty level:" << endl;
    cout << "(1) Beginner" << endl;
    cout << "(2) Intermediate" << endl;
    cout << "(3) Expert" << endl;
    cout << "(Enter the the number in brackets): ";
    cin >> difficultyLevel;

    char matrix[16][30];
    int currentRows;
    int currentCols;

    if (difficultyLevel == 1)
    {
        currentRows = 9;
        currentRows = 9;
    }
    else if (difficultyLevel == 2)
    {
        currentRows = 16;
        currentRows = 16;
    }
    else if (difficultyLevel == 3)
    {
        currentRows = 16;
        currentRows = 30;
    }
}