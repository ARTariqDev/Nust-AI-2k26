#include <iostream>

using namespace std;

bool isSorted(int arr[], int size);
void displayArray(int arr[], int size);

int main() {
    const int size = 6;
    int A[size] = {42, 15, 31, 50, 27, 38};
    int B[size] = {15, 27, 31, 38, 42, 50};

    cout << "Array A: " << (isSorted(A, size) ? "Sorted: binary/jump search may be used" : "Unsorted: use linear search or sort first") << endl;
    displayArray(A, size);

    cout << "Array B: " << (isSorted(B, size) ? "Sorted: binary/jump search may be used" : "Unsorted: use linear search or sort first") << endl;
    displayArray(B, size);

    return 0;
}

void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << "Index: " << i << " --> Value: " << arr[i] << endl;
    }
}

bool isSorted(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}
