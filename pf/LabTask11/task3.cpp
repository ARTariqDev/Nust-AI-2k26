#include <iostream>

using namespace std;

void bubblePass(int arr[], int size);
void displayArray(int arr[], int size);

int main() {
    int data[5] = {5, 2, 8, 1, 4};
    cout << "Conetnts of Array before Swaps: " << endl;
    displayArray(data,5);
    bubblePass(data, 5);
    return 0;
}

void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << "Index: " << i << " --> Value: " << arr[i] << endl;
    }
}

void bubblePass(int arr[], int size) {
    int comparisons = 0;
    int swaps = 0;
    for (int i = 0; i < size - 1; i++) {
        cout << "i: " << arr[i] << ", i+1: " << arr[i+1] << endl;
        if (arr[i+1] < arr[i]) {
            int temp = arr[i];
            arr[i] = arr[i+1];
            arr[i+1] = temp; 
            swaps += 1;
        }
        comparisons += 1;
    }
    cout << "Contents of Array After One Swap: " << endl;
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    cout << "Swaps: " << swaps << endl << "comparisons: " << comparisons << endl;
}
