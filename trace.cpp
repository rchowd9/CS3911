#include <iostream>
using namespace std;

void f(int &a, int b) {
    a = 3;
    b = 10;
}

void g(int *i) {
    *i = *i * 10;
}

void print(int* arr) {
    for (int i = 0; i < 5; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int *ptr = &arr[3];
    print(arr);
    cout << "\n";

    int a = 10;
    int b = 5;
    f(a, b);
    cout << a << " " << b << endl;

    g(arr);
    print(arr);
    
    g(arr + 1);
    print(arr);
    
    ptr[0] = 400;
    print(arr);

    return 0;
}
