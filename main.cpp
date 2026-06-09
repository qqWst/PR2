#include "include/modAndBinMod.h"
#include "include/egcd.h"
#include "include/modNegative.h"
#include "include/rsa.h"
#include "include/conFraction.h"
#include <fstream>

using namespace std;

enum class Command {
    MOD_AND_BINMOD = 1,
    EGCD,
    MOD_NEGATIVE,
    RSA,
    CONTINUED_FRACTION,
    UNKNOWN
};

Command getCommand(const int& command) {
    if (command == 1) return Command::MOD_AND_BINMOD;
    if (command == 2) return Command::EGCD;
    if (command == 3) return Command::MOD_NEGATIVE;
    if (command == 4) return Command::RSA;
    if (command == 5) return Command::CONTINUED_FRACTION;
    return Command::UNKNOWN;
}

void printList() {
    cout << "Введите номер задания:" << endl;
    cout << "1. Вовзедение в степень по модулю;" << endl;
    cout << "2. Расширенный алгоритм Евклида (c*d mod m = 1);" << endl;
    cout << "3. Возведение в отрицательную степень по модулю;" << endl;
    cout << "4. Преобразование текста RSA;" << endl;
    cout << "5. Цепная дробь." << endl;
    return;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    int commandNumber;
    printList();
    while (cin >> commandNumber) {
        Command command = getCommand(commandNumber);
        switch (command) {
            case Command::MOD_AND_BINMOD: {
                cout << "1. Вовзедение в степень по модулю" << endl;
                uint64_t base, power, modulo;
                cout << "Введите base: ";
                cin >> base;
                cout << "Введите power: ";
                cin >> power;
                cout << "Введите modulo: ";
                cin >> modulo;
                if (!isPrime(modulo)) {
                    cout << "ОШИБКА: modulo - не простое число!" << endl;
                    continue;
                }
                if (base < 1) {
                    cout << "ОШИБКА: base должен быть больше 1!" << endl;
                    continue;
                }
                cout << "Возведение в степень по модулю: " << mod(base, power, modulo) << endl;
                cout << "Бинарное возведение в степень по модулю: " << binMod(base, power, modulo) << endl;
                break;
            }
            case Command::EGCD: {
                uint64_t c, m;
                cout << "2. Расширенный алгоритм Евклида (c*d mod m = 1)" << endl;
                cout << "Введите c: ";
                cin >> c;
                cout << "Введите m: ";
                cin >> m;
                uint64_t d = extGCD(c, m);
                if (!d) continue;
                cout << "d = " << d << endl;
                cout << c << " * " << d << " = " << c*d << " = " << ((c*d)/m) * m << " + 1" <<" = 1 mod " << m << endl;
                break;
            }
            case Command::MOD_NEGATIVE: {
                uint64_t c, m;
                cout << "3. Возведение в отрицательную степень по модулю" << endl;
                cout << "Введите c: ";
                cin >> c;
                cout << "Введите m: ";
                cin >> m;
                uint64_t d = modNegative(c, m);
                if (!d) continue;
                cout << "d = " << d << endl;
                cout << c << "^(-1) mod " << m << " = " << d << endl;
                break;
            }
            case Command::RSA: {
                cout << "4. Преобразование текста RSA" << endl;
                uint64_t p, q;
                cout << "Введите p и q (простые числа): ";
                cin >> p >> q;
                uint64_t n = p * q;
                cout << "Nb = p * q = " << n << endl;
                uint64_t phi = (p - 1) * (q - 1);
                cout << "Функция Эйлера для Nb: phi(Nb) = (p - 1) * (q - 1) = " << phi << endl;
                cout << "Введите публичный ключ Db: ";
                uint64_t openKey;
                cin >> openKey;
                cin.ignore();
                if (gcd(openKey, phi) != 1) {
                    cout << "ОШИБКА: Db и phi - не взаимно простые!!!" << endl;
                    continue;
                }

                cout << "Вычисление закрытого ключа: Db^(-1) mod phi = Cb" << endl;
                uint64_t secretKey = modNegative(openKey, phi);
                cout << openKey << "^(-1) mod " << phi << " = " << secretKey << endl;

                cout << "\nОткрытый ключ (Db, Nb): (" << openKey << ", " << n << ")" << endl;
                cout << "Закрытый ключ (Cb, phi): (" << secretKey << ", " << phi << ")" << endl;

                int sourceChoice;
                cout << "\nВыберите способ ввода текста:\n";
                cout << "1 - ввод с консоли\n";
                cout << "2 - чтение из файла\n";
                cout << "Ваш выбор: ";
                cin >> sourceChoice;
                cin.ignore();

                string text;
                if (sourceChoice == 1) {
                    cout << "Введите текст: ";
                    getline(cin, text);
                } else if (sourceChoice == 2) {
                    string filename;
                    cout << "Введите имя файла: ";
                    getline(cin, filename);
                    ifstream file(filename);
                    if (!file.is_open()) {
                        cout << "Ошибка: не удалось открыть файл " << filename << endl;
                        continue;
                    }

                    text.assign((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
                    file.close();
                    if (text.empty()) {
                        cout << "Файл пуст." << endl;
                    } else {
                        cout << "Текст успешно загружен из файла. Длина: " << text.size() << " символов." << endl;
                    }
                } else {
                    cout << "Неверный выбор. Завершение программы." << endl;
                    continue;
                }

                std::vector<uint64_t> encrypted = encrypt(text, openKey, n);

                cout << "\nЗашифрованный текст:\n";
                for (const auto& ch : encrypted) {
                    cout << ch << " ";
                }

                string decrypted = decrypt(encrypted, secretKey, n);

                cout << "\nРасшифрованный текст:\n";
                cout << decrypted << endl;
                break;
            }
            case Command::CONTINUED_FRACTION: {
                cout << "5. Цепная дробь" << endl;
                // Вариант 4: 237a + 44b = 1
                uint64_t A = 237;
                uint64_t B = 44;
                uint64_t D = 1;

                cout << "Уравнение (Вариант 4): " << A << "a + " << B << "b = " << D << "\n\n";

                vector<uint64_t> fraction = getContinuedFraction(A, B);
                
                cout << "Цепная дробь числа " << A << "/" << B << ": [";
                for (size_t i = 0; i < fraction.size(); ++i) {
                    cout << fraction[i];
                    if (i == 0 && fraction.size() > 1) cout << "; ";
                    else if (i < fraction.size() - 1) cout << ", ";
                }
                cout << "]\n\n";

                int64_t a, b;
                bool hasSolution = solveDiophantine(A, B, D, a, b);

                if (hasSolution) {
                    cout << "Частное решение:\n";
                    cout << "a0 = " << a << "\n";
                    cout << "b0 = " << b << "\n\n";

                    cout << "Проверка: " << A << " * (" << a << ") + " << B << " * (" << b << ") = " 
                        << A * a << " - " << B * b * (-1) << " = "
                        << (A * a + B * b) << "\n\n";

                    uint64_t g = gcd(A, B);
                    cout << "Общее решение (k - любое целое число):\n";
                    cout << "a = " << a << " + " << (B / g) << "k\n";
                    cout << "b = " << b << " - " << (A / g) << "k\n";
                } else {
                    cout << "Уравнение не имеет решений в целых числах (НОД не делит D).\n";
                }
                break;
            }
            default: {
                cout << "Неверный номер задания!!!" << endl;
                break;
            }
            cout << "Введите номер задания" << endl;
        }
    }

    return 0;
}