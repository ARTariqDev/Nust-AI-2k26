#include <iostream>

using namespace std;

void bubbleSort(int arr[], int size);
void displayArray(int arr[], int size);

int main() {
    int points[6] = {42, 15, 31, 50, 27, 38};
    bubbleSort(points, 6);

    cout << endl;

    int test2[5] = {9, 7, 5, 3, 1};
    bubbleSort(test2, 5);

    return 0;
}

void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void bubbleSort(int arr[], int size) {
    int swaps = 0;

    for (int p = 0; p < size - 1; p++) {
        bool swapped = false;
        for (int i = 0; i < size - 1 - p; i++) {
            if (arr[i+1] < arr[i]) {
                int temp = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = temp;
                swaps += 1;
                swapped = true;
            }
        }
        cout << "Pass " << p + 1 << ": ";
        displayArray(arr, size);
        if (!swapped) {
            break;
        }
    }

    cout << "Final array: ";
    displayArray(arr, size);
    cout << "Swaps: " << swaps << endl;

    int minVal = arr[0];
    int maxVal = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < minVal) {
            minVal = arr[i];
        }
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }

    if (arr[0] == minVal) {
        cout << "Min at index 0: " << arr[0] << endl;
    }
    if (arr[size - 1] == maxVal) {
        cout << "Max at index " << size - 1 << ": " << arr[size - 1] << endl;
    }
}