#include <iostream>
using namespace std;
int main() {
    unsigned char v = 0b11001000;
    int x0=(v>>0)&1, x1=(v>>1)&1, x2=(v>>2)&1, x3=(v>>3)&1,
        x4=(v>>4)&1, x6=(v>>6)&1, x7=(v>>7)&1;
    int f = (x7 & x6 & x3) | (x6 & x4 & x2 & x1) | (x7 & x6 & x2 & x0);
    cout << "f = " << f << "\n";
}
