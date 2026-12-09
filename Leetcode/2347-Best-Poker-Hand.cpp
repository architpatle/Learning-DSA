#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

string bestHand(vector<int> &ranks, vector<char> &suits)
{
    // checking all cards' suit same
    bool isAllSuitsSame = true;
    for (int i = 1; i < suits.size(); i++)
    {
        if (suits[i] != suits[i - 1])
        {
            isAllSuitsSame = false;
            break;
        }
    }

    if (isAllSuitsSame)
        return "Flush";

    // checking if "Three of a kind" or "Pair"
    unordered_map<int, int> m;

    for (int i = 0; i < ranks.size(); i++)
    {
        m[ranks[i]]++;
    }

    for (int i = 0; i < ranks.size(); i++)
    {
        if (m[ranks[i]] >= 3)
            return "Three of a Kind";
    }

    for (int i = 0; i < ranks.size(); i++)
    {
        if (m[ranks[i]] >= 2)
            return "Pair";
    }

    return "High Card";
}

int main()
{
    vector<int> ranks = {13, 2, 3, 1, 9};
    vector<char> suits = {'a', 'a', 'a', 'a', 'a'};

    cout << "Poker hand: " << bestHand(ranks, suits);

    return 0;
}