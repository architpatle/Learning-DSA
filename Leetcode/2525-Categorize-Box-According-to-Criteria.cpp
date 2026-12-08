#include <iostream>
using namespace std;

string categorizeBox(int length, int width, int height, int mass)
{
    bool isBulky = false, isHeavy = false;

    if (length >= 10000 || width >= 10000 || height >= 10000)
        isBulky = true;

    if ((long long)length * width * height >= 1000000000)
        isBulky = true;

    if (mass >= 100)
        isHeavy = true;

    if (isBulky && isHeavy)
    {
        return "Both";
    }
    else if (isBulky)
    {
        return "Bulky";
    }
    else if (isHeavy)
    {
        return "Heavy";
    }
    else
    {
        return "Neither";
    }

    return "Neither";
}

int main()
{
    int length = 1000;
    int width = 35;
    int height = 700;
    int mass = 300;

    cout << "Category: " << categorizeBox(length, width, height, mass);

    return 0;
}