#include <iostream>

using namespace std;

int main() {
    int occupied[10];

    for (int i = 0; i < 10; i++) {
        cout << "Enter: ";
        cin >> occupied[i];
        while (occupied[i] < 0 || occupied[i] > 40) {
            cout << "Again: ";
            cin >> occupied[i];
        }
    }

    for (int i = 0; i < 10; i++) cout << i << " --> " << occupied[i] << endl;

    int t;
    int found = 0;
    cout << "Target: ";
    cin >> t;
    for (int i = 0; i < 10; i++) {
        if (occupied[i] == t) {
            cout << "Found at " << i << endl;
            found = 1;
        }
    }
    if (found == 0) cout << "Not found" << endl;

    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (occupied[i] >= 30) count++;
    }
    cout << "Busy: " << count << endl;

    int full = -1;
    for (int i = 0; i < 10; i++) {
        if (occupied[i] == 40 && full == -1) full = i;
    }
    if (full == -1) cout << "Never full" << endl;
    else cout << "First full: " << full << endl;

    int index;
    int value;
    cout << "Index: ";
    cin >> index;
    while (index < 0 || index > 9) {
        cout << "Again: ";
        cin >> index;
    }
    cout << "New value: ";
    cin >> value;
    while (value < 0 || value > 40) {
        cout << "Again: ";
        cin >> value;
    }
    occupied[index] = value;

    for (int i = 0; i < 10; i++) cout << i << " --> " << occupied[i] << endl;

    return 0;
}