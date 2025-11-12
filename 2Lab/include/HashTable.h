#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "SinglyList.h"

const int HASH_TABLE_SIZE = 101;

struct HashTable {
    SinglyLinkedList* buckets;
    int size;
};

void HCREATE(HashTable& ht);
int hashFunction(const std::string& key);
void HINSERT(HashTable& ht, const std::string& key, const std::string& value);
std::string HGET(HashTable& ht, const std::string& key);
bool HCONTAINS(HashTable& ht, const std::string& key);
void HDEL(HashTable& ht, const std::string& key);
void HCLEAR(HashTable& ht);

#endif
