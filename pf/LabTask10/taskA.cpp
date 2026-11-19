#include <iostream>

using namespace std;

int main() {
    constexpr int SIZE = 8;
    int squares[SIZE];
    for (int i = 0; i < SIZE; i++) {
        squares[i] = i*i;
    }

    for (int i = 0; i < SIZE; i++) cout << i << " --> " << squares[i] << endl;
    cout << "First Element: " << squares[0] << endl << "Last Element: " << squares[SIZE -1] << endl;
    cout << "Number of Elements: " << sizeof(squares) / sizeof(squares[0]) << endl;
    
    return 0;
}