#include "HashTable.h"
#include <iostream>

using namespace std;

void HCREATE(HashTable& ht) {
    ht.buckets = new SinglyLinkedList[HASH_TABLE_SIZE];
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        ht.buckets[i].head = nullptr;
        ht.buckets[i].size = 0;
    }
    ht.size = 0;
}

int hashFunction(const string& key) {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 31 + c) % HASH_TABLE_SIZE;
    }
    return hash < 0 ? hash + HASH_TABLE_SIZE : hash;
}

void HINSERT(HashTable& ht, const string& key, const string& value) {
    int index = hashFunction(key);
    
    FNode* current = ht.buckets[index].head;
    while (current != nullptr) {
        size_t colonPos = current->key.find(':');
        if (colonPos != string::npos) {
            string existingKey = current->key.substr(0, colonPos);
            if (existingKey == key) {
                current->key = key + ":" + value;
                return;
            }
        }
        current = current->next;
    }
    
    FPUSH_HEAD(ht.buckets[index], key + ":" + value);
    ht.size++;
}

string HGET(HashTable& ht, const string& key) {
    int index = hashFunction(key);
    FNode* current = ht.buckets[index].head;
    
    while (current != nullptr) {
        size_t colonPos = current->key.find(':');
        if (colonPos != string::npos) {
            string existingKey = current->key.substr(0, colonPos);
            if (existingKey == key) {
                return current->key.substr(colonPos + 1);
            }
        }
        current = current->next;
    }
    
    return "";
}

bool HCONTAINS(HashTable& ht, const string& key) {
    int index = hashFunction(key);
    FNode* current = ht.buckets[index].head;
    
    while (current != nullptr) {
        size_t colonPos = current->key.find(':');
        if (colonPos != string::npos) {
            string existingKey = current->key.substr(0, colonPos);
            if (existingKey == key) {
                return true;
            }
        }
        current = current->next;
    }
    
    return false;
}

void HDEL(HashTable& ht, const string& key) {
    int index = hashFunction(key);
    FNode* current = ht.buckets[index].head;
    FNode* prev = nullptr;
    
    while (current != nullptr) {
        size_t colonPos = current->key.find(':');
        if (colonPos != string::npos) {
            string existingKey = current->key.substr(0, colonPos);
            if (existingKey == key) {
                if (prev == nullptr) {
                    FDEL_HEAD(ht.buckets[index]);
                } else {
                    prev->next = current->next;
                    delete current;
                    ht.buckets[index].size--;
                }
                ht.size--;
                return;
            }
        }
        prev = current;
        current = current->next;
    }
}

void HCLEAR(HashTable& ht) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        while (ht.buckets[i].head != nullptr) {
            FDEL_HEAD(ht.buckets[i]);
        }
    }
    delete[] ht.buckets;
    ht.size = 0;
}
