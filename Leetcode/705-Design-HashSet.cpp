#include <bits/stdc++.h>
using namespace std;

class MyHashSet
{
public:
    vector<int> set;

    MyHashSet() {}

    void add(int key)
    {
        for (int val : set)
        {
            if (val == key)
                return;
        }

        set.push_back(key);
    }

    void remove(int key)
    {
        for (int i = 0; i < set.size(); i++)
        {
            if (set[i] == key)
            {
                set.erase(set.begin() + i);
                break;
            }
        }
    }

    bool contains(int key)
    {
        for (int val : set)
        {
            if (val == key)
                return true;
        }

        return false;
    }
};

void runTest(int testNo, vector<pair<string, int>> operations,
             vector<string> expected)
{
    MyHashSet *obj = new MyHashSet();

    cout << "Test " << testNo << ":" << endl;

    for (int i = 0; i < operations.size(); i++)
    {
        string operation = operations[i].first;
        int key = operations[i].second;

        if (operation == "add")
        {
            obj->add(key);
            cout << "add(" << key << ")";
        }
        else if (operation == "remove")
        {
            obj->remove(key);
            cout << "remove(" << key << ")";
        }
        else if (operation == "contains")
        {
            bool result = obj->contains(key);
            string actual = result ? "true" : "false";

            cout << "contains(" << key << ") = " << actual
                 << " | Expected: " << expected[i]
                 << (actual == expected[i] ? " | PASS" : " | FAIL");
        }

        cout << endl;
    }

    delete obj;
    cout << "--------------------------" << endl;
}

int main()
{

    // Test 1: Basic operations
    runTest(1,
            {{"add", 1},
             {"add", 2},
             {"contains", 1},
             {"contains", 3},
             {"add", 2},
             {"contains", 2},
             {"remove", 2},
             {"contains", 2}},
            {"", "", "true", "false",
             "", "true", "", "false"});

    // Test 2: Duplicate insertion
    runTest(2,
            {{"add", 5},
             {"add", 5},
             {"add", 5},
             {"contains", 5},
             {"remove", 5},
             {"contains", 5}},
            {"", "", "", "true", "", "false"});

    // Test 3: Removing a non-existing key
    runTest(3,
            {{"add", 10},
             {"remove", 20},
             {"contains", 10},
             {"contains", 20}},
            {"", "", "true", "false"});

    // Test 4: Key zero
    runTest(4,
            {{"add", 0},
             {"contains", 0},
             {"remove", 0},
             {"contains", 0}},
            {"", "true", "", "false"});

    // Test 5: Large keys
    runTest(5,
            {{"add", 1000000},
             {"add", 999999},
             {"contains", 1000000},
             {"contains", 999999},
             {"remove", 1000000},
             {"contains", 1000000}},
            {"", "", "true", "true", "", "false"});

    // Test 6: Reinsert after removal
    runTest(6,
            {{"add", 15},
             {"remove", 15},
             {"contains", 15},
             {"add", 15},
             {"contains", 15}},
            {"", "", "false", "", "true"});

    // Test 7: Multiple keys
    runTest(7,
            {{"add", 1},
             {"add", 3},
             {"add", 5},
             {"add", 7},
             {"contains", 3},
             {"remove", 5},
             {"contains", 5},
             {"contains", 7}},
            {"", "", "", "", "true", "", "false", "true"});

    // Test 8: Empty set operations
    runTest(8,
            {{"contains", 100},
             {"remove", 100},
             {"contains", 100},
             {"add", 100},
             {"contains", 100}},
            {"false", "", "false", "", "true"});

    return 0;
}