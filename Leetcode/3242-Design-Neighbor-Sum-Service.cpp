#include <bits/stdc++.h>
using namespace std;

class NeighborSum
{
public:
    unordered_map<int, pair<int, int>> m;
    vector<vector<int>> grid;

    NeighborSum(vector<vector<int>> &grid)
    {
        this->grid = grid;

        for (int i = 0; i < grid.size(); i++)
        {
            for (int j = 0; j < grid[0].size(); j++)
            {
                m[grid[i][j]] = {i, j};
            }
        }
    }

    int adjacentSum(int value)
    {
        int adjSum = 0;
        int i = m[value].first;
        int j = m[value].second;

        if (i - 1 >= 0)
            adjSum += grid[i - 1][j];

        if (j + 1 < grid.size())
            adjSum += grid[i][j + 1];

        if (i + 1 < grid.size())
            adjSum += grid[i + 1][j];

        if (j - 1 >= 0)
            adjSum += grid[i][j - 1];

        return adjSum;
    }

    int diagonalSum(int value)
    {
        int digSum = 0;
        int i = m[value].first;
        int j = m[value].second;

        if (i - 1 >= 0 && j - 1 >= 0)
            digSum += grid[i - 1][j - 1];

        if (i - 1 >= 0 && j + 1 < grid.size())
            digSum += grid[i - 1][j + 1];

        if (i + 1 < grid.size() && j + 1 < grid.size())
            digSum += grid[i + 1][j + 1];

        if (i + 1 < grid.size() && j - 1 >= 0)
            digSum += grid[i + 1][j - 1];

        return digSum;
    }
};

void runTest(
    int testNo,
    vector<vector<int>> grid,
    vector<pair<int, pair<int, int>>> queries)
{
    NeighborSum *obj = new NeighborSum(grid);

    cout << "Test " << testNo << ":" << endl;

    for (auto query : queries)
    {
        int value = query.first;
        int expectedAdjacent = query.second.first;
        int expectedDiagonal = query.second.second;

        int adjacent = obj->adjacentSum(value);
        int diagonal = obj->diagonalSum(value);

        cout << "Value: " << value
             << " | Adjacent Sum: " << adjacent
             << " (Expected: " << expectedAdjacent << ")"
             << " | Diagonal Sum: " << diagonal
             << " (Expected: " << expectedDiagonal << ")";

        cout << ((adjacent == expectedAdjacent &&
                  diagonal == expectedDiagonal)
                     ? " | PASS"
                     : " | FAIL")
             << endl;
    }

    delete obj;
    cout << endl;
}

int main()
{

    // Test 1: Example 1
    runTest(1,
            {{0, 1, 2},
             {3, 4, 5},
             {6, 7, 8}},
            {{4, {16, 16}},
             {0, {4, 4}},
             {8, {12, 4}},
             {2, {6, 4}}});

    // Test 2: Example 2
    runTest(2,
            {{1, 2, 0, 3},
             {4, 7, 15, 6},
             {8, 9, 10, 11},
             {12, 13, 14, 5}},
            {{15, {23, 17}},
             {9, {38, 24}},
             {1, {6, 7}},
             {5, {25, 10}}});

    // Test 3: Value at top-left corner
    runTest(3,
            {{8, 1, 2},
             {3, 4, 5},
             {6, 7, 0}},
            {{8, {4, 4}},
             {1, {14, 10}}});

    // Test 4: Value at top-right corner
    runTest(4,
            {{0, 1, 8},
             {3, 4, 5},
             {6, 7, 2}},
            {{8, {6, 4}},
             {5, {15, 10}}});

    // Test 5: Value at bottom-left corner
    runTest(5,
            {{0, 1, 2},
             {3, 4, 5},
             {8, 7, 6}},
            {{8, {10, 4}},
             {3, {12, 8}}});

    // Test 6: Value at bottom-right corner
    runTest(6,
            {{0, 1, 2},
             {3, 4, 5},
             {6, 7, 8}},
            {{8, {12, 4}},
             {5, {14, 10}}});

    // Test 7: 4x4 grid
    runTest(7,
            {{15, 0, 1, 2},
             {3, 4, 5, 6},
             {7, 8, 9, 10},
             {11, 12, 13, 14}},
            {{5, {15, 26}},
             {0, {19, 18}},
             {14, {25, 22}}});

    // Test 8: 5x5 grid
    runTest(8,
            {{0, 1, 2, 3, 4},
             {5, 6, 7, 8, 9},
             {10, 11, 12, 13, 14},
             {15, 16, 17, 18, 19},
             {20, 21, 22, 23, 24}},
            {{12, {48, 48}},
             {0, {6, 12}},
             {24, {38, 18}}});

    return 0;
}