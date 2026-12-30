#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
#define ARR_SIZE 10

pair<int, int> compute(int a, int* b, int& c)
{
    a = 10;
    *b = *b * 10;
    c = c * 100;
    int d = *(b + 3);

    pair<int, int> r(d / a, d % a);
    return r;
}

void print(int* arr)
{
    for (auto m = 0; m < ARR_SIZE; m++)
    {
        std::cout << arr[m] << "-";
    }
    cout << "\n";
}
