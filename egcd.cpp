#include "include/egcd.h"

using namespace std;

uint64_t extGCD(uint64_t base, uint64_t modulo) {
    uint64_t startModulo = modulo;
    int u1 = 0, u2 = 1, u3;
    int v1 = 1, v2 = 0, v3;
    uint64_t quanity = base / modulo;
    uint64_t remain = base % modulo;
    uint64_t preRemain;
    cout << "Расширенный алгоритм Евклида" << endl;
    cout << setw(6) << "Остаток" << setw(6) << "u" << setw(6) << "v" << setw(6) << "quanity" << endl;
    cout << setw(6) << base << setw(6) << u1 << setw(6) << v1 << setw(6) << "-" << endl;
    cout << setw(6) << modulo << setw(6) << u2 << setw(6) << v2 << setw(6) << "-" << endl;
    while (remain > 0) {
        preRemain = remain;  //сохраняем предыдущий остаток, чтобы получить gcd
        u3 = u1 - u2 * quanity;
        v3 = v1 - v2 * quanity;
        cout << setw(6) << remain << setw(6) << u3 << setw(6) << v3 << setw(6) << quanity << endl;
        base = modulo; modulo = remain;
        u1 = u2; u2 = u3;
        v1 = v2; v2 = v3;
        quanity = base / modulo;
        remain = base % modulo;
    } 

    if (preRemain != 1) {
        cout << "base и modulo - не являются взаимно простыми!!!" << endl;
        return 0;
    }

    uint64_t result = (v3 > 0)? v3: v3 + startModulo; 

    return result;

}