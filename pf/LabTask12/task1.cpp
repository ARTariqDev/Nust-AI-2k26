#include <iostream>

using namespace std;


void displayMarks(int marks[], int size);
double calculateAverage(int marks[], int size);
int findHighest(int marks[], int size);
int findLowest(int marks[], int size);
int countPassed(int marks[], int size);
int countFailed(int marks[], int size);

int main() {
    int size = 10;
    int marks[10] = {0,0,0,0,0,0,0,0,0,0};
    displayMarks(marks,size);
    cout << "Average: " << calculateAverage(marks,size) << endl;
    cout << "Highest: " << findHighest(marks,size) << endl;
    cout << "Lowest: " << findLowest(marks,size) << endl;
    cout << "Passed: " << countPassed(marks,size) << endl;
    cout << "Failed: " << countFailed(marks,size) << endl;
    return 0;
}


void displayMarks(int marks[], int size) {
    for(int i = 0; i < size; i++) cout << "Position: " << i+1 << " , Marks: " << marks[i] << endl;
}

double calculateAverage(int marks[], int size) {
    double sum = 0.0;
    for (int i= 0; i < size;i++) sum+= marks[i];
    return sum/size;
}

int findHighest(int marks[], int size) {
    int highest = marks[0];
    for (int i = 1; i < size; i++) highest = (marks[i] > highest ? marks[i] : highest);
    return highest;
}

int findLowest(int marks[], int size) {
    int lowest = marks[0];
    for (int i = 1; i < size; i++) lowest = (marks[i] < lowest ? marks[i] : lowest);
    return lowest;
}

int countPassed(int marks[], int size) {
    int count = 0;
    for (int i= 0; i < size;i++) count += (marks[i] >= 50 ? 1 : 0);
    return count;
}


int countFailed(int marks[], int size) {
    int count = 0;
    for (int i= 0; i < size;i++) count += (marks[i] < 50 ? 1 : 0);
    return count;
}






