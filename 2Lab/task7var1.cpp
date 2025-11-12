#include <iostream>
#include "include/DoublyList.h"
#include "include/HashTable.h"
#include "include/StringUtils.h"

using namespace std;

class LRUCache {
private:
    int capacity;
    DoublyList list;
    HashTable cache;
    
public:
    LRUCache(int cap) : capacity(cap) {
        LCREATE(list);
        HCREATE(cache);
    }
    
    ~LRUCache() {
        LCLEAR(list);
        HCLEAR(cache);
    }
    
    void SET(const string& key, const string& value) {
        if (HCONTAINS(cache, key)) {
            LDEL_BY_VALUE(list, key);
        }
        
        if (list.size >= capacity) {
            if (list.tail) {
                string lruKey = list.tail->data;
                HDEL(cache, lruKey);
                LDEL_TAIL(list);
            }
        }
        
        LADD_HEAD(list, key);
        HINSERT(cache, key, value);
        
        cout << "SET " << key << " = " << value << endl;
    }
    
    string GET(const string& key) {
        if (!HCONTAINS(cache, key)) {
            cout << "GET " << key << " : -1 (не найдено)" << endl;
            return "-1";
        }
        
        string value = HGET(cache, key);
        
        LDEL_BY_VALUE(list, key);
        LADD_HEAD(list, key);
        
        cout << "GET " << key << " : " << value << endl;
        return value;
    }
    
    void print() {
        cout << "\nСостояние кэша (MRU -> LRU): ";
        LPRINT(list);
        cout << "Размер: " << list.size << "/" << capacity << endl;
    }
};

int main() {
    cout << "LRU Cache" << endl;
    cout << "Введите емкость кэша: ";
    
    string input;
    getline(cin, input);
    int capacity = stringToInt(input);
    
    if (capacity <= 0) {
        cout << "Ошибка: емкость должна быть больше 0" << endl;
        return 1;
    }
    
    LRUCache cache(capacity);
    
    cout << "\nТестовые операции:" << endl;
    cache.SET("1", "one");
    cache.GET("1");
    cache.SET("2", "two");
    cache.SET("1", "ONE");
    cache.SET("4", "four");
    cache.SET("6", "six");
    cache.GET("4");
    cache.SET("1", "единица");
    cache.GET("3");
    
    cache.print();
    
    cout << "\nИнтерактивный режим (команды: SET key value, GET key, PRINT, EXIT):" << endl;
    
    while (true) {
        cout << "> ";
        string line;
        getline(cin, line);
        
        if (line == "EXIT" || line == "exit") break;
        if (line == "PRINT" || line == "print") {
            cache.print();
            continue;
        }
        
        size_t firstSpace = line.find(' ');
        if (firstSpace == string::npos) continue;
        
        string command = line.substr(0, firstSpace);
        string rest = line.substr(firstSpace + 1);
        
        while (!rest.empty() && (rest[0] == ' ' || rest[0] == '\t')) {
            rest = rest.substr(1);
        }
        
        if (command == "SET") {
            size_t secondSpace = rest.find(' ');
            if (secondSpace == string::npos) continue;
            
            string key = rest.substr(0, secondSpace);
            string value = rest.substr(secondSpace + 1);
            
            while (!value.empty() && (value[0] == ' ' || value[0] == '\t')) {
                value = value.substr(1);
            }
            
            cache.SET(key, value);
        } else if (command == "GET") {
            cache.GET(rest);
        }
    }
    
    return 0;
}
