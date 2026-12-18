#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> flipAndInvertImage(vector<vector<int>> &image)
{
    for (int i = 0; i < image.size(); i++)
    {
        reverse(image[i].begin(), image[i].end());
    }

    for (int i = 0; i < image.size(); i++)
    {
        for (int j = 0; j < image[0].size(); j++)
        {
            if (image[i][j] == 0)
            {
                image[i][j] = 1;
            }
            else
            {
                image[i][j] = 0;
            }
        }
    }

    return image;
}

int main()
{

    vector<vector<int>> image = {{1, 1, 0}, {1, 0, 1}, {0, 0, 0}};

    vector<vector<int>> flipedImage = flipAndInvertImage(image);
    for (int i = 0; i < flipedImage.size(); i++)
    {
        for (int j = 0; j < flipedImage[0].size(); j++)
        {
            cout << flipedImage[i][j] << " ";
        }

        cout << endl;
    }
    return 0;
}