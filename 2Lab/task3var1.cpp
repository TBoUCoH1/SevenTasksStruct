#include <iostream>
#include "Array.h"
#include "StringUtils.h"

using namespace std;

void sortArray(DynamicArray& arr) {
    for (int i = 0; i < arr.size - 1; i++) {
        for (int j = 0; j < arr.size - i - 1; j++) {
            if (stringToInt(MGET(arr, j)) < stringToInt(MGET(arr, j + 1))) {
                string temp = MGET(arr, j);
                MSET(arr, j, MGET(arr, j + 1));
                MSET(arr, j + 1, temp);
            }
        }
    }
}

bool tryPartition(DynamicArray& nums, DynamicArray& used, int targetSum, DynamicArray& current) {
    int currentSum = 0;
    for (int i = 0; i < current.size; i++) {
        currentSum += stringToInt(MGET(current, i));
    }
    
    if (currentSum == targetSum) {
        return true;
    }
    
    for (int i = 0; i < nums.size; i++) {
        if (stringToInt(MGET(used, i)) == 0) {
            int num = stringToInt(MGET(nums, i));
            if (currentSum + num <= targetSum) {
                MSET(used, i, "1");
                MPUSH(current, MGET(nums, i));
                
                if (tryPartition(nums, used, targetSum, current)) {
                    return true;
                }
                
                MSET(used, i, "0");
                MDEL(current, current.size - 1);
            }
        }
    }
    
    return false;
}

void partitionSet(DynamicArray& nums, int targetSum) {
    int totalSum = 0;
    for (int i = 0; i < nums.size; i++) {
        totalSum += stringToInt(MGET(nums, i));
    }
    
    if (totalSum % targetSum != 0) {
        cout << "Ошибка: невозможно разбить множество на подмножества с суммой " << targetSum << endl;
        return;
    }
    
    int numSubsets = totalSum / targetSum;
    sortArray(nums);
    
    DynamicArray used;
    MCREATE(used);
    for (int i = 0; i < nums.size; i++) {
        MPUSH(used, "0");
    }
    
    cout << "\nРазбиение на " << numSubsets << " подмножества с суммой " << targetSum << ":" << endl;
    
    for (int s = 0; s < numSubsets; s++) {
        DynamicArray subset;
        MCREATE(subset);
        
        if (tryPartition(nums, used, targetSum, subset)) {
            cout << "Подмножество " << (s + 1) << ": { ";
            int sum = 0;
            for (int i = 0; i < subset.size; i++) {
                string val = MGET(subset, i);
                cout << val << " ";
                sum += stringToInt(val);
            }
            cout << "} Сумма: " << sum << endl;
        } else {
            cout << "Не удалось найти подмножество " << (s + 1) << endl;
        }
        
        MCLEAR(subset);
    }
    
    MCLEAR(used);
}

int main() {
    DynamicArray nums;
    MCREATE(nums);
    
    MPUSH(nums, "4");
    MPUSH(nums, "10");
    MPUSH(nums, "5");
    MPUSH(nums, "1");
    MPUSH(nums, "3");
    MPUSH(nums, "7");
    
    cout << "Разбиение множества" << endl;
    cout << "Множество: { ";
    for (int i = 0; i < nums.size; i++) {
        cout << MGET(nums, i) << " ";
    }
    cout << "}" << endl;
    
    cout << "Введите целевую сумму для каждого подмножества: ";
    string input;
    getline(cin, input);
    int targetSum = stringToInt(input);
    
    partitionSet(nums, targetSum);
    
    MCLEAR(nums);
    return 0;
}
