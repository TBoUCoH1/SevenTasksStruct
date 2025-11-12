#include <iostream>
#include "Array.h"

using namespace std;

void generateSubsets(DynamicArray& arr) {
    int n = arr.size;
    int totalSubsets = 1 << n;
    
    cout << "\nВсе подмассивы (" << totalSubsets << " штук):" << endl;
    
    for (int mask = 0; mask < totalSubsets; mask++) {
        cout << "{ ";
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                cout << MGET(arr, i) << " ";
            }
        }
        cout << "}" << endl;
    }
}

int main() {
    DynamicArray arr;
    MCREATE(arr);
    
    cout << "Генерация всех подмассивов" << endl;
    cout << "Введите количество элементов: ";
    
    string countStr;
    getline(cin, countStr);
    int count = 0;
    for (char c : countStr) {
        if (c >= '0' && c <= '9') {
            count = count * 10 + (c - '0');
        }
    }
    
    if (count <= 0) {
        cout << "Ошибка: количество элементов должно быть больше 0" << endl;
        MCLEAR(arr);
        return 1;
    }
    
    cout << "Введите " << count << " элементов (через Enter):" << endl;
    for (int i = 0; i < count; i++) {
        string element;
        cout << "Элемент " << (i + 1) << ": ";
        getline(cin, element);
        MPUSH(arr, element);
    }
    
    cout << "\nИсходный массив: { ";
    for (int i = 0; i < arr.size; i++) {
        cout << MGET(arr, i) << " ";
    }
    cout << "}" << endl;
    
    generateSubsets(arr);
    
    MCLEAR(arr);
    return 0;
}
