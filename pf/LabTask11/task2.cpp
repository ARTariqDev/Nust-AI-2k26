#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

int jumpSearch(int arr[], int size, int key, int &curr, int &end, bool &found);

int main() {
    const int size = 12;
    int a[size] = {5, 12, 18, 27, 33, 41, 49, 56, 64, 73, 81, 95};
    int curr = 0;
    int end = static_cast<int>(sqrt(size));
    bool found = false;
    cout << "Enter a value to search: ";
    int val;
    cin >> val;
    int search = jumpSearch(a, size, val, curr, end, found) ;
    if (search == -1) {
        cout <<  "Value Not found in Array"  << endl;
    } else {
        cout << "Value found at index : " << search << endl;
    }
    
    return 0;
}

int jumpSearch(int arr[], int size, int key, int &curr, int &end, bool &found) {
    if (!found && curr >= size) {
        return -1;
    }
    if (arr[end -1] < key && end < size) {
        curr = end;
        end = min(size, end + static_cast<int>(sqrt(size)));
        return jumpSearch(arr, size, key, curr, end, found);
    }
    for (int i = curr; i < end; i++) {
        if (arr[i] == key) {
            found = !found;
            return i;
        }
    }
    return -1;
}
