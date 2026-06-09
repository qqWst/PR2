#include "include/modNegative.h"

using namespace std;

uint64_t modNegative(uint64_t base, uint64_t modulo) {
    base = base % modulo;
    uint64_t m0 = modulo;
    int64_t u1 = 0, u2 = 1, u3;
    uint64_t q = modulo / base;
    uint64_t r = modulo % base;
    uint64_t r0;
    cout << "Расширенный алгоритм Евклида" << endl;
    cout << setw(6) << "Остаток" << setw(6) << "u" << setw(6) << "q" << endl;
    cout << setw(6) << modulo << setw(6) << u1 << setw(6) << "-" << endl;
    cout << setw(6) << base << setw(6) << u2 << setw(6) << "-" << endl;
    while (r > 0) {
        r0 = r;  //сохраняем предыдущий остаток, чтобы получить gcd
        u3 = u1 - u2 * q;
        cout << setw(6) << r << setw(6) << u3 << setw(6) << q << endl;
        modulo = base; base = r;
        u1 = u2; u2 = u3;
        q = modulo / base;
        r = modulo % base;
    } 

    if (r0 != 1) {
        cout << "base и modulo - не являются взаимно простыми!!!" << endl;
        return 0;
    }

    uint64_t result = (u3 > 0)? u3 : u3 + m0;

    return result;

}