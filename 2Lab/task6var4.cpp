#include <iostream>
#include "Array.h"
#include "StringUtils.h"

using namespace std;

void initRomanArray(DynamicArray& arr) {
    MPUSH(arr, "1000:M");
    MPUSH(arr, "900:CM");
    MPUSH(arr, "500:D");
    MPUSH(arr, "400:CD");
    MPUSH(arr, "100:C");
    MPUSH(arr, "90:XC");
    MPUSH(arr, "50:L");
    MPUSH(arr, "40:XL");
    MPUSH(arr, "10:X");
    MPUSH(arr, "9:IX");
    MPUSH(arr, "5:V");
    MPUSH(arr, "4:IV");
    MPUSH(arr, "1:I");
}

string intToRoman(int num) {
    DynamicArray romanArr;
    MCREATE(romanArr, 16);
    initRomanArray(romanArr);
    
    string roman = "";
    
    for (int i = 0; i < romanArr.size; i++) {
        string entry = MGET(romanArr, i);
        size_t colonPos = entry.find(':');
        int value = stringToInt(entry.substr(0, colonPos));
        string symbol = entry.substr(colonPos + 1);
        
        while (num >= value) {
            roman += symbol;
            num -= value;
        }
    }
    
    MCLEAR(romanArr);
    return roman;
}

int main() {
    cout << "Преобразование в римские цифры" << endl;
    cout << "Введите число (1-3999): ";
    
    string input;
    getline(cin, input);
    int num = stringToInt(input);
    
    if (num <= 0 || num > 3999) {
        cout << "Ошибка: число должно быть в диапазоне 1-3999" << endl;
        return 1;
    }
    
    string roman = intToRoman(num);
    cout << "Арабское: " << num << endl;
    cout << "Римское: " << roman << endl;
    
    return 0;
}
