#include <iostream>

using namespace std;

void displayStock(int stock[], int size);
int calculateTotalStock(int stock[], int size);
int countLowStock(int stock[], int size, int threshold);
bool isStockAvailable(int stock[], int size, int productIndex);
void updateStock(int stock[], int size, int productIndex, int quantity);

int main() {
    int size = 8;
    int stock[8] = {15, 4, 28, 0, 9, 3, 17, 6};
    int threshold, productIndex, quantity;

    displayStock(stock, size);
    cout << "Total: " << calculateTotalStock(stock, size) << endl;

    cout << "Enter threshold: ";
    cin >> threshold;
    if (threshold < 0) {
        cout << "Invalid threshold" << endl;
        return 0;
    }
    cout << "Low stock: " << countLowStock(stock, size, threshold) << endl;

    cout << "Enter product index: ";
    cin >> productIndex;
    if (isStockAvailable(stock, size, productIndex)) cout << "Available" << endl;
    else cout << "Not available" << endl;

    cout << "Enter delivery quantity: ";
    cin >> quantity;
    if (quantity < 0) cout << "Rejected: negative quantity" << endl;
    else if (productIndex < 0 || productIndex >= size) cout << "Rejected: invalid index" << endl;
    else updateStock(stock, size, productIndex, quantity);

    displayStock(stock, size);
    cout << "Total: " << calculateTotalStock(stock, size) << endl;
    return 0;
}

void displayStock(int stock[], int size) {
    for (int i = 0; i < size; i++) cout << "Product: " << i << " , Stock: " << stock[i] << endl;
}

int calculateTotalStock(int stock[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) sum += stock[i];
    return sum;
}

int countLowStock(int stock[], int size, int threshold) {
    int count = 0;
    for (int i = 0; i < size; i++) count += (stock[i] < threshold ? 1 : 0);
    return count;
}

bool isStockAvailable(int stock[], int size, int productIndex) {
    if (productIndex < 0 || productIndex >= size) return false;
    return stock[productIndex] >= 1;
}

void updateStock(int stock[], int size, int productIndex, int quantity) {
    stock[productIndex] += quantity;
}