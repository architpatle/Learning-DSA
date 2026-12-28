#include <iostream>
using namespace std;

string trafficSignal(int timer)
{
    if (timer == 0)
    {
        return "Green";
    }
    else if (timer == 30)
    {
        return "Orange";
    }
    else if (timer < 30 && timer <= 90)
    {
        return "Red";
    }
    else
    {
        return "Invalid";
    }

    return "Invalid";
}

int main()
{
    int timer = 60;

    cout << trafficSignal(timer);

    return 0;
}