#include <iostream>
using namespace std;
int main() {
    int A=1, B=2, C=3, D=5;
    for (int X : {16, 4}) {
        int Y = (X >= 10) ? (A*X + 7*B) : (C*X - 4*D);
        cout << "X=" << X << " -> Y=" << Y << "\n";
    }
}
