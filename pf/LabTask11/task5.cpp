#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

void displayArray(int arr[], int size);
bool isSorted(int arr[], int size);
int linearSearch(int arr[], int size, int key);
void bubbleSort(int arr[], int size);
int binarySearch(int arr[], int size, int key);
int jumpSearch(int arr[], int size, int key, int &curr, int &end, bool &found);

int main() {
    const int size = 12;
    int ticketIds[12] = {412, 118, 305, 207, 514, 190, 325, 274, 241, 430, 153, 360};

    cout << "Original array: ";
    displayArray(ticketIds, size);
    cout << "Sorted: " << (isSorted(ticketIds, size) ? "Yes" : "No") << endl;

    int index = linearSearch(ticketIds, size, 241);
    if (index == -1) {
        cout << "Linear search 241: Not found" << endl;
    } else {
        cout << "Linear search 241: index " << index << endl;
    }

    bubbleSort(ticketIds, size);
    cout << "Sorted array: ";
    displayArray(ticketIds, size);
    cout << "Sorted: " << (isSorted(ticketIds, size) ? "Yes" : "No") << endl;

    index = binarySearch(ticketIds, size, 241);
    if (index == -1) {
        cout << "Binary search 241: Not found" << endl;
    } else {
        cout << "Binary search 241: index " << index << endl;
    }

    int curr = 0;
    int end = static_cast<int>(sqrt(size));
    bool found = false;
    index = jumpSearch(ticketIds, size, 241, curr, end, found);
    if (index == -1) {
        cout << "Jump search 241: Not found" << endl;
    } else {
        cout << "Jump search 241: index " << index << endl;
    }

    index = binarySearch(ticketIds, size, 999);
    if (index == -1) {
        cout << "Binary search 999: Not found" << endl;
    } else {
        cout << "Binary search 999: index " << index << endl;
    }

    curr = 0;
    end = static_cast<int>(sqrt(size));
    found = false;
    index = jumpSearch(ticketIds, size, 999, curr, end, found);
    if (index == -1) {
        cout << "Jump search 999: Not found" << endl;
    } else {
        cout << "Jump search 999: index " << index << endl;
    }

    return 0;
}

void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++) cout << arr[i] << " ";
    cout << endl;
}

bool isSorted(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}

int linearSearch(int arr[], int size, int key) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}

void bubbleSort(int arr[],int size) {
    for (int p = 0; p < size - 1; p++) {
        bool swapped = false;
        for (int i = 0; i < size - 1 - p; i++) {
            if (arr[i+1] < arr[i]) {
                int temp = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = temp;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

int binarySearch(int arr[], int size, int key) {
    int low = 0;
    int high = size-1;
    while (low <= high) {
        int mid = (low+high) / 2;
        if (arr[mid] == key) {
            return mid;
        } else if (arr[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}git aff