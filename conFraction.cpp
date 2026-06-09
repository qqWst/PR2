#include "include/conFraction.h"
#include "include/rsa.h"

using namespace std;

vector<uint64_t> getContinuedFraction(uint64_t A, uint64_t B) {
    vector<uint64_t> q;
    while (B != 0) {
        q.push_back(A / B);
        uint64_t rem = A % B;
        A = B;
        B = rem;
    }
    return q;
}

bool solveDiophantine(uint64_t A, uint64_t B, uint64_t D, int64_t& a, int64_t& b) {
    uint64_t g = gcd(A, B);
    
    // Если D не делится на НОД(A, B), уравнение не имеет решений в целых числах
    if (D % g != 0) return false;

    // Упрощаем коэффициенты
    A /= g;
    B /= g;
    
    vector<uint64_t> q = getContinuedFraction(A, B);

    cout << "Используем формулы:\n";
    cout << "Используем формулы:\n";
    cout << "  P_i = q_i * P_(i-1) + P_(i-2),   P_(-2)=0, P_(-1)=1\n";
    cout << "  Q_i = q_i * Q_(i-1) + Q_(i-2),   Q_(-2)=1, Q_(-1)=0\n\n";

    cout << "Вывод таблицы подходящих дробей:" << endl;

     cout << left << setw(6) << "i" << setw(8) << "q" 
         << setw(10) << "P" << setw(10) << "Q" << "\n";
    cout << "----------------------------------\n";
    cout << left << setw(6) << "-2" << setw(8) << "-" 
         << setw(10) << 0 << setw(10) << 1 << "\n";
    cout << left << setw(6) << "-1" << setw(8) << "-" 
         << setw(10) << 1 << setw(10) << 0 << "\n";

    // Начальные значения для рекурсии (индексы -2 и -1)
    uint64_t P_prev2 = 0, P_prev1 = 1;
    uint64_t Q_prev2 = 1, Q_prev1 = 0;
    
    uint64_t P = 1, Q = 0;
    uint64_t penult_P = 1, penult_Q = 0; // Для сохранения предпоследней дроби

    for (size_t i = 0; i < q.size(); ++i) {
        P = q[i] * P_prev1 + P_prev2;
        Q = q[i] * Q_prev1 + Q_prev2;

        cout << left << setw(6) << i << setw(8) << q[i]
             << setw(10) << P << setw(10) << Q << "\n";

        if (i == q.size() - 2) { // Запоминаем предпоследнюю подходящую дробь (P_{n-1} / Q_{n-1})
            penult_P = P;
            penult_Q = Q;
        }

        // Сдвигаем значения для следующей итерации
        P_prev2 = P_prev1;
        P_prev1 = P;
        Q_prev2 = Q_prev1;
        Q_prev1 = Q;
    }

    uint64_t n = q.size() - 1;

    cout << "\nПоследний индекс n = " << n << "\n";
    cout << "Полная подходящая дробь:        P_n / Q_n         = " 
         << P << " / " << Q << "\n";
    cout << "Предпоследняя подходящая дробь: P_(n-1) / Q_(n-1) = " 
         << penult_P << " / " << penult_Q << "\n\n";

      cout << "Применение тождества подходящих дробей\n";
    cout << "  P_n * Q_(n-1) - P_(n-1) * Q_n = (-1)^(n-1)\n";
    cout << "  " << P << " * " << penult_Q << " - " 
         << penult_P << " * " << Q << " = " 
         << (P * penult_Q - penult_P * Q) << "\n";

    // Используем тождество P_n * Q_{n-1} - P_{n-1} * Q_n = (-1)^{n-1}
    if (n % 2 != 0) { // Если n нечетное (n-1 четное -> знак "+")
        a = penult_Q;
        b = -penult_P;
    } else {          // Если n четное (n-1 нечетное -> знак "-")
        a = -penult_Q;
        b = penult_P;
    }

    // Масштабируем до требуемого D
    int64_t factor = D / g;

     cout << "Масштабирование решения до D = " << D << "\n";
    cout << "  Множитель = D / НОД = " << D << " / " << g << " = " << factor << "\n";
    cout << "  a = " << a << " * " << factor << " = " << (a * factor) << "\n";
    cout << "  b = " << b << " * " << factor << " = " << (b * factor) << "\n";

    a *= factor;
    b *= factor;

    return true;
}