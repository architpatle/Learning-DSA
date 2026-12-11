#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

vector<int> arrayChange(vector<int> &nums, vector<vector<int>> &operations)
{
    unordered_map<int, int> m;

    for (int i = 0; i < nums.size(); i++)
    {
        m[nums[i]] = i;
    }

    for (int i = 0; i < operations.size(); i++)
    {
        int val = operations[i][0];

        if (m.find(val) != m.end())
        {
            nums[m[val]] = operations[i][1];
            m[operations[i][1]] = m[val];
            m.erase(val);
        }
    }

    return nums;
}

int main()
{
    vector<int> nums = {1, 2, 4, 6};
    vector<vector<int>> operations = {{1, 3}, {4, 7}, {6, 1}};

    arrayChange(nums, operations);

    for (int val : nums)
    {
        cout << val << " ";
    }

    return 0;
}