#include "include/rsa.h"
#include "include/modAndBinMod.h"
#include <iomanip>

using namespace std;

uint64_t gcd(uint64_t a, uint64_t b)
{
    while (b != 0)
    {
        uint64_t temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

vector<uint64_t> encrypt(string text, uint64_t openKey, uint64_t n) 
{
    vector<uint64_t> result;
    cout << "\nШифровка..." << endl;
    cout << "Символ\tНомер\tПосле шифрования" << endl;
    
    for (int i = 0; i < text.size(); i++) 
    {
        uint64_t number = (unsigned char)text[i];
        uint64_t encryptedChar = binMod(number, openKey, n); 
        
        cout << text[i] << "\t" << number << "\t" << encryptedChar << endl; 
        result.push_back(encryptedChar);
    }
    return result;
}

string decrypt(vector<uint64_t> text, uint64_t privateKey, uint64_t n) 
{
    string result;
    cout << "\n\nДешифровка..." << endl;
    cout << "Номер\tДешифровка\tСимвол" << endl;
    
    for (int i = 0; i < text.size(); i++) 
    {
        uint64_t decryptedNumber = binMod(text[i], privateKey, n);
        char decryptedChar = (char)(unsigned char)decryptedNumber;
        
        cout << text[i] << "\t" << decryptedNumber << "\t\t" << decryptedChar << endl;
        result.push_back(decryptedChar);
    }
    return result;
}