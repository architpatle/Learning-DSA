#include <iostream>
#include <vector>
using namespace std;

int minLights(vector<int> &lights)
{
    vector<int> diff(lights.size() + 1, 0);

    for (int i = 0; i < lights.size(); i++)
    {
        if (lights[i] == 0)
            continue;

        int st = max(0, i - lights[i]);
        int en = min(lights[i] - 1, i + lights[i]);

        diff[st]++;
        diff[en + 1]--;
    }

    int coverage = 0;
    vector<bool> workingBulbs(lights.size(), false);

    for (int i = 0; i < workingBulbs.size(); i++)
    {
        coverage += diff[i];
        workingBulbs[i] = coverage > 0;
    }

    int addBulbs = 0;
    for (int i = 0; i < workingBulbs.size(); i++)
    {
        if (workingBulbs[i] == false)
        {
            if (i + 1 < workingBulbs.size() && workingBulbs[i + 1] == false)
            {
                workingBulbs[i + 1] = true;
                if (i + 2 < workingBulbs.size())
                {
                    workingBulbs[i + 2] = true;
                }
            }
            workingBulbs[i] = true;

            if (i - 1 >= 0)
            {
                workingBulbs[i - 1] = true;
            }
            addBulbs++;
        }
    }

    return addBulbs;
}

int main()
{

    vector<int> lights = {0, 0, 0, 0};
    cout << minLights(lights);

    return 0;
}