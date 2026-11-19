#include <iostream>

using namespace std;

int main() {
    double temperatures[7];
    double total;
    total = 0;
    for (int i = 0; i < 7; i++) {
        cout << "Enter a Temperature: " ;
        cin >> temperatures[i];
        total += temperatures[i];
    }
    double avg = total / 7.0;
    for(int i = 0; i < 7 ; i++) cout << "Day " << i << "temperature: " << temperatures[i] << " celsius" << endl;
    cout << "Total Temp: " << total << endl << "Average Temp: " << avg << endl;

    double min = temperatures[0];
    double max = temperatures[0];
    int count = 0;

    for(int i = 0; i < 7; i++) {
        min = (temperatures[i] < min ? temperatures[i] : min);
        max = (temperatures[i] > max ? temperatures[i] : max);
        count += (temperatures[i] > avg ? 1: 0);

    }
    cout << "Min Temp: " << min << endl;
    cout << "Max Temp: " << max << endl;
    cout << "Number of Temps greater then average: " << count << endl;


    return 0;
}