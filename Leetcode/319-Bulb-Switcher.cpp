#include <iostream>
#include <math.h>
using namespace std;

int bulbSwitch(int n)
{
    return (int)sqrt(n);
}

int main()
{
    int n = 3;

    cout << bulbSwitch(n);

    return 0;
}