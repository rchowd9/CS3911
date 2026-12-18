#include <iostream>
using namespace std;

// Function to compute dot product of two vectors
int dotProduct(const int vectA[], const int vectB[], int n) {
    int product = 0;
    for (int i = 0; i < n; i++) {
        product += vectA[i] * vectB[i];
    }
    return product;
}

int main() {
    int vectA[] = {3, -5, 4};
    int vectB[] = {2, 6, 5};
    int n = sizeof(vectA) / sizeof(vectA[0]);

    cout << "Dot product: " << dotProduct(vectA, vectB, n) << endl;
    return 0;
}
