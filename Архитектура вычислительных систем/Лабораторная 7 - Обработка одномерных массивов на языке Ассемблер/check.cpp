#include <iostream>
using namespace std;
int main() {
    short arr[10] = {1,2,3,4,5,6,7,8,9,10};
    for (int i = 0; i < 10; i += 2) {
        short t = arr[i]; arr[i] = arr[i+1]; arr[i+1] = t;
    }
    cout << "Swapped:";
    for (int i = 0; i < 10; i++) cout << " " << arr[i];
    cout << "\n";
}
