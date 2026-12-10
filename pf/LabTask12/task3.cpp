#include <iostream>

using namespace std;

void displayConsumption(int consumption[], int size);
int calculateTotal(int consumption[], int size);
double calculateAverage(int consumption[], int size);
int findMaximum(int consumption[], int size);
int findMinimum(int consumption[], int size);
int countHighConsumption(int consumption[], int size, int limit);
void displayReport(int consumption[], int size, int limit);

int main() {
    int size = 7;
    int consumption[7] = {420, 610, 385, 720, 540, 295, 660};
    int limit;

    cout << "Enter limit: ";
    cin >> limit;
    if (limit < 0) {
        cout << "Invalid limit" << endl;
        return 0;
    }

    displayReport(consumption, size, limit);
    return 0;
}

void displayConsumption(int consumption[], int size) {
    for (int i = 0; i < size; i++) cout << "Building: " << i+1 << " , Consumption: " << consumption[i] << " kWh" << endl;
}

int calculateTotal(int consumption[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) sum += consumption[i];
    return sum;
}

double calculateAverage(int consumption[], int size) {
    double total = calculateTotal(consumption, size);
    return total/size;
}

int findMaximum(int consumption[], int size) {
    int highest = consumption[0];
    for (int i = 1; i < size; i++) highest = (consumption[i] > highest ? consumption[i] : highest);
    return highest;
}

int findMinimum(int consumption[], int size) {
    int lowest = consumption[0];
    for (int i = 1; i < size; i++) lowest = (consumption[i] < lowest ? consumption[i] : lowest);
    return lowest;
}

int countHighConsumption(int consumption[], int size, int limit) {
    int count = 0;
    for (int i = 0; i < size; i++) count += (consumption[i] > limit ? 1 : 0);
    return count;
}

void displayReport(int consumption[], int size, int limit) {
    displayConsumption(consumption, size);
    cout << "Total: " << calculateTotal(consumption, size) << " kWh" << endl;
    cout << "Average: " << calculateAverage(consumption, size) << " kWh" << endl;
    cout << "Highest: " << findMaximum(consumption, size) << " kWh" << endl;
    cout << "Lowest: " << findMinimum(consumption, size) << " kWh" << endl;
    cout << "Above limit: " << countHighConsumption(consumption, size, limit) << endl;
}