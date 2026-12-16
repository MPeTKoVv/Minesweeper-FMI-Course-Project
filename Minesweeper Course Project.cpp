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
bool revealed[MATRIX_MAX_ROWS][MATRIX_MAX_COLS];
bool flagged[MATRIX_MAX_ROWS][MATRIX_MAX_COLS];
int rows, cols, mines, curRow, curCol;
char action;
bool gameOver = 0;

void clearMatrix();
void printMatrix();
void generateNumbers();
void setDifficultyLevel(int difficultyLevel);
void setTheGame();
void playAgain();
void loseGame();
void currentIndexes();
bool isInside(int row, int col);
void reveal(int row, int col);
void placeMines(int safeRow, int safeCol);
bool checkWin();
void doAnAction();
void play();
void enterGameInput();


void clearMatrix()
{
	for (int r = 0; r < rows; r++)
	{

		for (int c = 0; c < cols; c++)
		{
			matrix[r][c] = 0;
			revealed[r][c] = false;
			flagged[r][c] = false;
		}
	}
}

void printMatrix()
{
	cout << endl;
	if (cols > 9)
	{
		cout << "  |";
		for (int i = 0; i < 9 * 2; i++)
		{
			cout << ' ';
		}
		for (int i = 10; i <= cols; i++)
		{
			cout << i / 10 << ' ';
		}
		cout << "|" << endl;
	}
	cout << "  |";

	for (int i = 1; i <= cols; i++)
	{
		cout << i % 10 << ' ';
	}
	cout << "|" << endl << "--+";
	for (int i = 0; i < cols; i++)
	{
		cout << "--";
	}
	cout << "+--";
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
			if (flagged[r][c])
			{
				if (matrix[r][c] == -1 && revealed[r][c])
				{
					cout << "\033[34m" << "F " << "\033[0m";
				}
				else
				{
					cout << "\033[31m" << "F " << "\033[0m";
				}
			}
			else if (!revealed[r][c])
			{
				cout << ". ";
			}
			else if (matrix[r][c] == -1)
			{
				cout << "* ";

			}
			else if (matrix[r][c] == 0)
			{
				cout << "  ";
			}
			else
			{
				cout << matrix[r][c] << ' ';
			}
		}
		cout << "|" << r + 1;
		cout << endl;
	}

	cout << "--+";
	for (int i = 0; i < cols; i++)
	{
		cout << "--";
	}
	cout << "+--" << endl;
	cout << "  |";


	for (int i = 1; i < 10; i++)
	{
		cout << i << " ";
	}
	if (cols > 9)
	{
		for (int i = 10; i <= cols; i++)
		{
			cout << i / 10 << " ";
		}
		cout << "|" << endl;
		cout << "  |";
		for (int i = 0; i < 9 * 2; i++)
		{
			cout << ' ';
		}
		for (int i = 10; i <= cols; i++)
		{
			cout << i % 10 << ' ';
		}
	}
	cout << "|" << endl;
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

void setTheGame()
{
	cout << "Please, choose difficulty level:" << endl;
	cout << "(1) Beginner" << endl;
	cout << "(2) Intermediate" << endl;
	cout << "(3) Expert" << endl;
	int difficultyLevel;

	while (true)
	{
		cout << "Difficulty level: ";
		cin >> difficultyLevel;

		if (difficultyLevel >= 1 && difficultyLevel <= 3)
		{
			setDifficultyLevel(difficultyLevel);
			break;
		}

		cout << "Invalid data!" << endl;
		cout << "Please, try again with a number between 1 and 3!" << endl << endl;
	}
}

void playAgain()
{
	cout << "Do you want to play again?" << endl;
	cout << "yes(y) / no(n): ";

	char playAgain;
	cin >> playAgain;

	if (playAgain == 'n')
	{
		return;
	}

	setTheGame();
	play();
}

void loseGame()
{
	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < cols; c++)
		{
			if (matrix[r][c] == -1)
			{
				revealed[r][c] = true;
			}
		}
	}

	printMatrix();
	cout << "BOOM! You hit a mine. Game over." << endl;

	playAgain();
}

void currentIndexes()
{
	curRow--, curCol--;
}

bool isInside(int row, int col)
{
	return row >= 0 && row < rows && col >= 0 && col < cols;
}

void reveal(int row, int col)
{
	if (!isInside(row, col) || revealed[row][col])
	{
		return;
	}

	revealed[row][col] = true;

	if (matrix[row][col] == -1)
	{
		loseGame();
	}
	else if (matrix[row][col] == 0)
	{
		for (int i = row - 1; i <= row + 1; i++)
		{
			for (int j = col - 1; j <= col + 1; j++)
			{
				reveal(i, j);
			}
		}
	}
}

void placeMines(int safeRow, int safeCol)
{
	random_device rd;                               // random seed from the system
	mt19937 gen(rd());                              // random number generator
	uniform_int_distribution<int> rowDist(0, rows - 1);
	uniform_int_distribution<int> colDist(0, cols - 1);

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

bool checkWin()
{
	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < cols; c++)
		{
			if (matrix[r][c] != -1 && !revealed[r][c])
			{
				return false;
			}
		}
	}
	return true;
}

int countFlagsAround()
{
	int count = 0;

	for (int r = curRow - 1; r <= curRow + 1; r++)
	{
		for (int c = curCol - 1; c <= curCol + 1; c++)
		{
			if (isInside(r, c) && flagged[r][c])
			{
				count++;
			}
		}
	}

	return count;
}

void openAround()
{
	for (int r = curRow - 1; r <= curRow + 1; r++)
	{
		for (int c = curCol - 1; c <= curCol + 1; c++)
		{
			if (isInside(r, c) && !flagged[r][c] && !revealed[r][c])
			{
				if (matrix[r][c] == -1)
				{
					loseGame();
				}
				else
				{
					reveal(r, c);
				}
			}
		}
	}
}

void doAnAction()
{
	if (action == 'o')
	{
		if (!isInside(curRow, curCol))
		{
			cout << "Invalid cell, try again." << endl;
		}
		else if (revealed[curRow][curCol])
		{
			if (countFlagsAround() == matrix[curRow][curCol])
			{
				openAround();
			}
			else
			{
				cout << "This cell is already open." << endl;
			}
		}
		else if (matrix[curRow][curCol] == -1)
		{
			loseGame();
			gameOver = true;
		}
		else
		{
			reveal(curRow, curCol);
		}
	}
	else if (action == 'f')
	{
		if (revealed[curRow][curCol])
		{
			cout << "The current cell is already revealed!" << endl;
			cout << "Please, try again!" << endl;
			return;
		}
		flagged[curRow][curCol] = !flagged[curRow][curCol];
	}
}

bool isValidAction()
{
	return action == 'o' || action == 'f';
}

void enterGameInput()
{
	cout << "Enter an action('o' for open or 'f' for flag) and cell coordinates" << endl;
	cout << "Action: ";
	cin >> action;
	cout << "Row No: ";
	cin >> curRow;
	cout << "Column No: ";
	cin >> curCol;
	cout << endl;
}

void play()
{
	while (true)
	{
		enterGameInput();
		currentIndexes();

		if (isInside(curRow, curCol))
		{
			break;
		}

		cout << "Invalid data!" << endl;
	}

	clearMatrix();
	placeMines(curRow, curCol);
	generateNumbers();
	reveal(curRow, curCol);
	printMatrix();


	while (!gameOver)
	{
		enterGameInput();
		currentIndexes();

		if (!isInside(curRow, curCol) || !isValidAction())
		{
			"Invalid data!";
		}

		doAnAction();

		printMatrix();

		if (checkWin())
		{
			cout << endl << endl;
			cout << "Congratulations! You Won!!!" << endl;;

			playAgain();
		}
		cout << endl;
	}
}

int main()
{
	setTheGame();
	play();
}