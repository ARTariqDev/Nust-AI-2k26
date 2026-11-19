#include <iostream>

using namespace std;

void inputPressures(double pressures[], int size);
void displayPressures(double pressures[], int size);
bool allPressuresSafe(double pressures[], int size, double minimum, double maximum);
int countUnsafe(double pressures[], int size, double minimum, double maximum);

int main() {
    const int SIZE = 4;
    const double MIN_SAFE = 30.0;
    const double MAX_SAFE = 35.0;
    double pressures[SIZE];

    inputPressures(pressures, SIZE);
    displayPressures(pressures, SIZE);

    int unsafeCount = countUnsafe(pressures, SIZE, MIN_SAFE, MAX_SAFE);

    if (allPressuresSafe(pressures, SIZE, MIN_SAFE, MAX_SAFE)) {
        cout << "SAFE FOR TRAVEL" << endl;
    } else {
        cout << "CHECK TIRES" << endl;
    }
    cout << "Unsafe count: " << unsafeCount << endl;

    return 0;
}

void inputPressures(double pressures[], int size) {
    for (int i = 0; i < size; i++) {
        cout << "Enter pressure for tire " << i + 1 << ": ";
        cin >> pressures[i];
    }
}

void displayPressures(double pressures[], int size) {
    for (int i = 0; i < size; i++) {
        cout << "Tire " << i + 1 << ": " << pressures[i] << endl;
    }
}

bool allPressuresSafe(double pressures[], int size, double minimum, double maximum) {
    for (int i = 0; i < size; i++) {
        if (pressures[i] < minimum || pressures[i] > maximum) {
            return false;
        }
    }
    return true;
}

int countUnsafe(double pressures[], int size, double minimum, double maximum) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (pressures[i] < minimum || pressures[i] > maximum) {
            count++;
        }
    }
    return count;
}
