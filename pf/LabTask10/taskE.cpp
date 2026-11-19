#include <iostream>

using namespace std;

void inputScores(int scores[], int size);
void displayScores(int scores[], int size);
double calculateAverage(int scores[], int size);
int findHighest(int scores[], int size);
int findLowest(int scores[], int size);
int countAtOrAbove(int scores[], int size, int threshold);
int findFirst(int scores[], int size, int target);

int main() {
    constexpr int SIZE = 8;
    int scores[SIZE];

    inputScores(scores, SIZE);

    int threshold;
    cout << "Threshold: ";
    cin >> threshold;

    int target;
    cout << "Find: ";
    cin >> target;

    displayScores(scores, SIZE);
    cout << "Average: " << calculateAverage(scores, SIZE) << endl;
    cout << "Highest: " << findHighest(scores, SIZE) << endl;
    cout << "Lowest: " << findLowest(scores, SIZE) << endl;
    cout << "Threshold: " << threshold << endl;
    cout << "At or above: " << countAtOrAbove(scores, SIZE, threshold) << endl;

    int first = findFirst(scores, SIZE, target);
    if (first == -1) cout << "Not found" << endl;
    else cout << "First at: " << first << endl;

    return 0;
}

void inputScores(int scores[], int size) {
    for (int i = 0; i < size; i++) {
        cout << "Enter: ";
        cin >> scores[i];
        while (scores[i] < 0 || scores[i] > 100) {
            cout << "Again: ";
            cin >> scores[i];
        }
    }
}

void displayScores(int scores[], int size) {
    for (int i = 0; i < size; i++) cout << i << " --> " << scores[i] << endl;
}

double calculateAverage(int scores[], int size) {
    double total = 0;
    for (int i = 0; i < size; i++) total += scores[i];
    return total / size;
}

int findHighest(int scores[], int size) {
    int max = scores[0];
    for (int i = 0; i < size; i++) {
        if (scores[i] > max) max = scores[i];
    }
    return max;
}

int findLowest(int scores[], int size) {
    int min = scores[0];
    for (int i = 0; i < size; i++) {
        if (scores[i] < min) min = scores[i];
    }
    return min;
}

int countAtOrAbove(int scores[], int size, int threshold) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (scores[i] >= threshold) count++;
    }
    return count;
}

int findFirst(int scores[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (scores[i] == target) return i;
    }
    return -1;
}