#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

vector<vector<int>> findDifference(vector<int> &nums1, vector<int> &nums2)
{
    vector<vector<int>> ans;
    unordered_set<int> s1;
    unordered_set<int> s2;

    for (int i = 0; i < nums1.size(); i++)
    {
        s1.insert(nums1[i]);
    }

    for (int i = 0; i < nums2.size(); i++)
    {
        s2.insert(nums2[i]);
    }

    vector<int> subAns1;
    for (int i = 0; i < nums1.size(); i++)
    {
        if (s2.find(nums1[i]) == s2.end())
            subAns1.push_back(nums1[i]);
        s2.insert(nums1[i]);
    }

    ans.push_back(subAns1);

    vector<int> subAns2;
    for (int i = 0; i < nums1.size(); i++)
    {
        if (s1.find(nums2[i]) == s1.end())
            subAns2.push_back(nums2[i]);
        s1.insert(nums2[i]);
    }

    ans.push_back(subAns2);

    return ans;
}

int main()
{
    vector<int> nums1 = {1, 2, 3};
    vector<int> nums2 = {2, 4, 6};

    vector<vector<int>> answer = findDifference(nums1, nums2);

    for (int i = 0; i < answer.size(); i++)
    {
        for (int j = 0; j < answer[0].size(); j++)
        {
            cout << answer[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}