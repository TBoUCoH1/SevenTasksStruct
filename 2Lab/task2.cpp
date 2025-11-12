#include <iostream>
#include <string>
#include "include/HashTable.h"
#include "include/SinglyList.h"

using namespace std;

void printSet(HashTable& ht) {
    cout << "Множество: { ";
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        FNode* current = ht.buckets[i].head;
        while (current != nullptr) {
            size_t colonPos = current->key.find(':');
            if (colonPos != string::npos) {
                cout << current->key.substr(0, colonPos) << " ";
            }
            current = current->next;
        }
    }
    cout << "}" << endl;
}

int main() {
    HashTable mySet;
    HCREATE(mySet);
    
    cout << "АТД Множество" << endl;
    cout << "Команды:" << endl;
    cout << "  SETADD <элемент> - добавить элемент" << endl;
    cout << "  SETDEL <элемент> - удалить элемент" << endl;
    cout << "  SET_AT <элемент> - проверить наличие" << endl;
    cout << "  PRINT - вывести множество" << endl;
    cout << "  EXIT - выход" << endl << endl;
    
    while (true) {
        cout << "> ";
        string line;
        getline(cin, line);
        
        if (line == "EXIT" || line == "exit") break;
        if (line == "PRINT" || line == "print") {
            printSet(mySet);
            continue;
        }
        
        size_t spacePos = line.find(' ');
        if (spacePos == string::npos) continue;
        
        string command = line.substr(0, spacePos);
        string element = line.substr(spacePos + 1);
        
        // Убираем лишние пробелы
        while (!element.empty() && (element[0] == ' ' || element[0] == '\t')) {
            element = element.substr(1);
        }
        
        if (command == "SETADD") {
            HINSERT(mySet, element, "1");
            cout << "Добавлен элемент: " << element << endl;
        } else if (command == "SETDEL") {
            if (HCONTAINS(mySet, element)) {
                HDEL(mySet, element);
                cout << "Удален элемент: " << element << endl;
            } else {
                cout << "Элемент не найден: " << element << endl;
            }
        } else if (command == "SET_AT") {
            bool exists = HCONTAINS(mySet, element);
            cout << "Элемент " << element << (exists ? " есть" : " нет") << " в множестве" << endl;
        }
    }
    
    HCLEAR(mySet);
    return 0;
}
