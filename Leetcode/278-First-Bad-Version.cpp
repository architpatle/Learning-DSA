#include <bits/stdc++.h>
using namespace std;

// Simulated LeetCode API
int badVersion;

bool isBadVersion(int version)
{
    return version >= badVersion;
}

class Solution
{
public:
    int firstBadVersion(int n)
    {
        int i = 1;

        while (i < n)
        {
            int mid = i + (n - i) / 2;

            if (isBadVersion(mid))
            {
                n = mid;
            }
            else
            {
                i = mid + 1;
            }
        }

        return i;
    }
};

void runTest(int testNo, int n, int bad, int expected)
{
    badVersion = bad;

    Solution sol;
    int result = sol.firstBadVersion(n);

    cout << "Test Case " << testNo << ":\n";
    cout << "Total Versions : " << n << "\n";
    cout << "Bad Version    : " << bad << "\n";
    cout << "Output         : " << result << "\n";
    cout << "Expected       : " << expected << "\n";
    cout << "-------------------------\n";
}

int main()
{

    runTest(1, 5, 4, 4);

    runTest(2, 5, 1, 1);

    runTest(3, 1, 1, 1);

    runTest(4, 10, 10, 10);

    runTest(5, 10, 1, 1);

    runTest(6, 100, 50, 50);

    runTest(7, 100, 51, 51);

    runTest(8, 1000, 500, 500);

    runTest(9, 1000, 999, 999);

    runTest(10, 100000, 1, 1);

    runTest(11, 100000, 100000, 100000);

    runTest(12, 1000000000, 500000000, 500000000);

    runTest(13, INT_MAX, INT_MAX, INT_MAX);

    return 0;
}