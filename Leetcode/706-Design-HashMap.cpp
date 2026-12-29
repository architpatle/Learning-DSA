#include <bits/stdc++.h>
using namespace std;

class MyHashMap
{
public:
    vector<pair<int, int>> map;

    MyHashMap() {}

    void put(int key, int value)
    {
        for (int i = 0; i < map.size(); i++)
        {
            if (map[i].first == key)
            {
                map[i].second = value;
                return;
            }
        }
        map.push_back({key, value});
    }

    int get(int key)
    {
        for (int i = 0; i < map.size(); i++)
        {
            if (map[i].first == key)
                return map[i].second;
        }

        return -1;
    }

    void remove(int key)
    {
        for (int i = 0; i < map.size(); i++)
        {
            if (map[i].first == key)
            {
                map.erase(map.begin() + i);
                return;
            }
        }
    }
};

void runTest(
    int testNo,
    vector<tuple<string, int, int>> operations,
    vector<int> expected)
{
    MyHashMap *obj = new MyHashMap();

    cout << "Test " << testNo << ":" << endl;

    int resultIndex = 0;

    for (auto operation : operations)
    {
        string op = get<0>(operation);
        int key = get<1>(operation);
        int value = get<2>(operation);

        if (op == "put")
        {
            obj->put(key, value);
            cout << "put(" << key << ", " << value << ")" << endl;
        }
        else if (op == "get")
        {
            int result = obj->get(key);
            int exp = expected[resultIndex++];

            cout << "get(" << key << ") = " << result
                 << " | Expected: " << exp
                 << (result == exp ? " | PASS" : " | FAIL")
                 << endl;
        }
        else if (op == "remove")
        {
            obj->remove(key);
            cout << "remove(" << key << ")" << endl;
        }
    }

    delete obj;
    cout << "--------------------------" << endl;
}

int main()
{

    // Test 1: Basic operations
    runTest(1,
            {{"put", 1, 1},
             {"put", 2, 2},
             {"get", 1, 0},
             {"get", 3, 0},
             {"put", 2, 1},
             {"get", 2, 0},
             {"remove", 2, 0},
             {"get", 2, 0}},
            {1, -1, 1, -1});

    // Test 2: Updating an existing key
    runTest(2,
            {{"put", 10, 100},
             {"put", 10, 200},
             {"get", 10, 0},
             {"put", 10, 300},
             {"get", 10, 0}},
            {200, 300});

    // Test 3: Removing a non-existing key
    runTest(3,
            {{"put", 5, 50},
             {"remove", 10, 0},
             {"get", 5, 0},
             {"get", 10, 0}},
            {50, -1});

    // Test 4: Key and value zero
    runTest(4,
            {{"put", 0, 0},
             {"get", 0, 0},
             {"put", 1, 0},
             {"get", 1, 0},
             {"remove", 0, 0},
             {"get", 0, 0}},
            {0, 0, -1});

    // Test 5: Large keys and values
    runTest(5,
            {{"put", 1000000, 999999},
             {"put", 999999, 1000000},
             {"get", 1000000, 0},
             {"get", 999999, 0},
             {"remove", 1000000, 0},
             {"get", 1000000, 0}},
            {999999, 1000000, -1});

    // Test 6: Reinsert after removal
    runTest(6,
            {{"put", 15, 150},
             {"remove", 15, 0},
             {"get", 15, 0},
             {"put", 15, 250},
             {"get", 15, 0}},
            {-1, 250});

    // Test 7: Multiple keys
    runTest(7,
            {{"put", 1, 10},
             {"put", 2, 20},
             {"put", 3, 30},
             {"put", 4, 40},
             {"get", 3, 0},
             {"remove", 2, 0},
             {"get", 2, 0},
             {"get", 4, 0}},
            {30, -1, 40});

    // Test 8: Empty map operations
    runTest(8,
            {{"get", 100, 0},
             {"remove", 100, 0},
             {"get", 100, 0},
             {"put", 100, 500},
             {"get", 100, 0}},
            {-1, -1, 500});

    // Test 9: Multiple updates and removals
    runTest(9,
            {{"put", 7, 70},
             {"put", 8, 80},
             {"put", 9, 90},
             {"put", 8, 800},
             {"remove", 7, 0},
             {"get", 7, 0},
             {"get", 8, 0},
             {"get", 9, 0}},
            {-1, 800, 90});

    return 0;
}