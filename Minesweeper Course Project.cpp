#include <iostream>
#include <random>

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

int matrix[MATRIX_MAX_ROWS][MATRIX_MAX_COLS];
int rows, cols, mines;

void clearMatrix()
{
	for (int r = 0; r < rows; r++)
		for (int c = 0; c < cols; c++)
			matrix[r][c] = 0;
}

void printMatrix()
{
	cout << endl;
	if (cols > 9)
	{
		for (int i = 0; i < 9 * 2 + 3; i++)
		{
			cout << ' ';
		}
		for (int i = 10; i <= cols; i++)
		{
			cout << i / 10 << ' ';
		}
		cout << endl;
	}
	cout << "  |";

	for (int i = 1; i <= cols; i++)
	{
		cout << i % 10 << ' ';
	}
	cout << endl << "--+";
	for (int i = 0; i < cols * 2 - 1; i++)
	{
		cout << "-";
	}
	cout << endl;

	for (int r = 0; r < rows; r++)
	{
		if (r < 9)
		{
			cout << " ";
		}
		cout << r + 1 << "|";

		for (int c = 0; c < cols; c++)
		{
			if (matrix[r][c] == -1)
				cout << "* ";
			else
				cout << matrix[r][c] << ' ';
		}
		cout << endl;
	}
}

void placeMines()
{
	random_device rd;                               // random seed from the system
	mt19937 gen(rd());                              // random number generator
	uniform_int_distribution<int> rowDist(0, rows - 1);
	uniform_int_distribution<int> colDist(0, cols - 1);

	int safeRow, safeCol;
	cin >> safeRow >> safeCol;

	int placed = 0;
	while (placed < mines)
	{
		int r = rowDist(gen);   // random row 0 .. ROWS-1
		int c = colDist(gen);   // random column 0 .. COLS-1

		if (matrix[r][c] == 0 && !(r == safeRow && c == safeCol))
		{
			matrix[r][c] = -1;
			placed++;
		}
	}
}

void generateNumbers()
{
	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < cols; c++)
		{
			if (matrix[r][c] != -1)
			{
				for (int rowAroundThisCell = r - 1; rowAroundThisCell <= r + 1; rowAroundThisCell++)
				{
					for (int colAroundThisCell = c - 1; colAroundThisCell <= c + 1; colAroundThisCell++)
					{
						if (rowAroundThisCell >= 0 && rowAroundThisCell < rows &&
							colAroundThisCell >= 0 && colAroundThisCell < cols)
						{
							if (matrix[rowAroundThisCell][colAroundThisCell] == -1)
							{
								matrix[r][c]++;
							}
						}
					}
				}
			}
		}
	}
}

void setDifficultyLevel(int difficultyLevel)
{
	if (difficultyLevel == 1)
	{
		rows = BEGINNER_MATRIX_MAX_ROWS;
		cols = BEGINNER_MATRIX_MAX_COLS;
		mines = BEGINNER_MINES_COUNT;
	}
	else if (difficultyLevel == 2)
	{
		rows = INTERMEDIATE_MATRIX_MAX_ROWS;
		cols = INTERMEDIATE_MATRIX_MAX_COLS;
		mines = INTERMEDIATE_MINES_COUNT;
	}
	else if (difficultyLevel == 3)
	{
		rows = EXPERT_MATRIX_MAX_ROWS;
		cols = EXPERT_MATRIX_MAX_COLS;
		mines = EXPERT_MINES_COUNT;
	}
}

int main()
{
	cout << "Please, choose difficulty level:" << endl;
	cout << "(1) Beginner" << endl;
	cout << "(2) Intermediate" << endl;
	cout << "(3) Expert" << endl;
	cout << "(Enter the number in brackets): ";
	int difficultyLevel;
	cin >> difficultyLevel;
	setDifficultyLevel(difficultyLevel);

	//cout << "Enter first cell cordinates (row number, col number):";
	clearMatrix();

	placeMines();
	printMatrix();

	//int currentRow, currentCol;
	//cin >> currentRow >> currentCol;
	//while (true)
	//{
	//	if (matrix[currentRow - 1][currentCol - 1] == -1)
	//	{
	//		cout << "You lost :(";
	//		break;
	//	}


	//}
	generateNumbers();

	printMatrix();
}