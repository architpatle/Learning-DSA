#include <iostream>
#include <vector>
using namespace std;

bool isEven(int num)
{
    int digit = 0;

    while(num>0){
        digit++;
        num /=10;
    }

    return digit % 2 == 0 ? true : false;
}

int findNumbers(vector<int> &nums)
{
    int count = 0;

    for (int i = 0; i < nums.size(); i++)
    {
        if (isEven(nums[i]))
            count++;
    }

    return count;
}

int main()
{
    vector<int> nums = {12, 345, 2, 6, 7896};

    cout << "Total Even Nums: " << findNumbers(nums);
    return 0;
}