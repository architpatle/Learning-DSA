#include <iostream>
#include <vector>
using namespace std;

bool isValidSudoku(vector<vector<char>> &board)
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {

            // checking row wise
            for (int k = 0; k < 9; k++)
            {
                if (i != k && board[k][j] != '.' && board[k][j] == board[i][j])
                    return false;
            }

            // checking col wise
            for (int k = 0; k < 9; k++)
            {
                if (j != k && board[i][k] != '.' && board[i][k] == board[i][j])
                    return false;
            }

            // checking matrix wise
            int sRow = (i / 3) * 3;
            int sCol = (j / 3) * 3;

            for (int y = sRow; y <= sRow + 2; y++)
            {
                for (int z = sCol; y <= sCol + 2; y++)
                {
                    if (board[y][z] != '.' && y != i && z != j && board[y][z] == board[i][j])
                    {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

int main()
{
    vector<vector<char>> board = {{'5', '3', '.', '.', '7', '.', '.', '.', '.'},
                                  {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
                                  {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
                                  {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
                                  {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
                                  {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
                                  {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
                                  {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
                                  {'.', '.', '.', '.', '8', '.', '.', '7', '9'}};

    cout << "Is Sudoku Valid" << isValidSudoku(board);

    return 0;
}