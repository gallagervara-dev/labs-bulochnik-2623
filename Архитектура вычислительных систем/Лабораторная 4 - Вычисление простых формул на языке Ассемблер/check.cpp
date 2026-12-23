#include <iostream>
using namespace std;
int main() {
    int tests[3][3] = {{6,2,3},{1,4,2},{0,0,0}};
    for (auto& t : tests) {
        int A=t[0], B=t[1], C=t[2];
        cout << "A=" << A << " B=" << B << " C=" << C << " -> X=" << (5*(A-B)-2*C+5) << "\n";
    }
}
