#include <iostream>
#include "include/Array.h"
#include "include/StringUtils.h"
#include <sstream>

using namespace std;

string ptrToString(void* ptr) {
    ostringstream oss;
    oss << (long long)ptr;
    return oss.str();
}

long long stringToLongLong(const string& str) {
    long long result = 0;
    int sign = 1;
    size_t i = 0;
    
    if (str.empty()) return 0;
    
    if (str[0] == '-') {
        sign = -1;
        i = 1;
    }
    
    for (; i < str.length(); i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            result = result * 10 + (str[i] - '0');
        }
    }
    
    return result * sign;
}

struct HuffmanNode {
    char ch;
    int freq;
    HuffmanNode *left, *right;
    
    HuffmanNode(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

void countFrequencies(const string& text, DynamicArray& freqArray) {
    for (char ch : text) {
        bool found = false;
        for (int i = 0; i < freqArray.size; i++) {
            string entry = MGET(freqArray, i);
            if (entry[0] == ch) {
                size_t colonPos = entry.find(':');
                int freq = stringToInt(entry.substr(colonPos + 1)) + 1;
                MSET(freqArray, i, string(1, ch) + ":" + intToString(freq));
                found = true;
                break;
            }
        }
        if (!found) {
            MPUSH(freqArray, string(1, ch) + ":1");
        }
    }
}

void insertSorted(DynamicArray& nodes, HuffmanNode* newNode) {
    string newEntry = intToString(newNode->freq) + ":" + ptrToString(newNode);
    
    int insertPos = nodes.size;
    for (int i = 0; i < nodes.size; i++) {
        string entry = MGET(nodes, i);
        size_t colonPos = entry.find(':');
        int freq = stringToInt(entry.substr(0, colonPos));
        
        if (newNode->freq < freq) {
            insertPos = i;
            break;
        }
    }
    
    MINSERT(nodes, insertPos, newEntry);
}

HuffmanNode* extractMin(DynamicArray& nodes) {
    if (nodes.size == 0) return nullptr;
    
    string entry = MGET(nodes, 0);
    size_t colonPos = entry.find(':');
    long long addr = stringToLongLong(entry.substr(colonPos + 1));
    
    MDEL(nodes, 0);
    
    return (HuffmanNode*)addr;
}

void generateCodes(HuffmanNode* root, string code, DynamicArray& codes) {
    if (!root) return;
    
    if (!root->left && !root->right) {
        MPUSH(codes, string(1, root->ch) + ":" + code);
    }
    
    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

HuffmanNode* buildHuffmanTree(const string& text, DynamicArray& codes) {
    DynamicArray freqArray;
    MCREATE(freqArray);
    countFrequencies(text, freqArray);
    
    if (freqArray.size == 0) {
        MCLEAR(freqArray);
        return nullptr;
    }
    
    DynamicArray nodes;
    MCREATE(nodes);
    
    for (int i = 0; i < freqArray.size; i++) {
        string entry = MGET(freqArray, i);
        size_t colonPos = entry.find(':');
        char ch = entry[0];
        int freq = stringToInt(entry.substr(colonPos + 1));
        
        HuffmanNode* node = new HuffmanNode(ch, freq);
        insertSorted(nodes, node);
    }
    
    while (nodes.size > 1) {
        HuffmanNode* left = extractMin(nodes);
        HuffmanNode* right = extractMin(nodes);
        
        HuffmanNode* parent = new HuffmanNode('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        
        insertSorted(nodes, parent);
    }
    
    HuffmanNode* root = extractMin(nodes);
    
    if (root) {
        if (freqArray.size == 1) {
            generateCodes(root, "0", codes);
        } else {
            generateCodes(root, "", codes);
        }
    }
    
    MCLEAR(freqArray);
    MCLEAR(nodes);
    return root;
}

string encode(const string& text, DynamicArray& codes) {
    string encoded = "";
    
    for (char ch : text) {
        for (int i = 0; i < codes.size; i++) {
            string entry = MGET(codes, i);
            size_t colonPos = entry.find(':');
            char symbol = entry[0];
            string code = entry.substr(colonPos + 1);
            
            if (symbol == ch) {
                encoded += code;
                break;
            }
        }
    }
    
    return encoded;
}

string decode(const string& encoded, HuffmanNode* root) {
    if (!root) return "";
    
    string decoded = "";
    HuffmanNode* current = root;
    
    if (!root->left && !root->right) {
        for (size_t i = 0; i < encoded.length(); i++) {
            decoded += root->ch;
        }
        return decoded;
    }
    
    for (char bit : encoded) {
        if (bit == '0') {
            current = current->left;
        } else {
            current = current->right;
        }
        
        if (!current) {
            return "";
        }
        
        if (!current->left && !current->right) {
            decoded += current->ch;
            current = root;
        }
    }
    
    return decoded;
}

void deleteTree(HuffmanNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    cout << "Алгоритм Хаффмана" << endl;
    cout << "Введите текст для кодирования: ";
    
    string text;
    getline(cin, text);
    
    if (text.empty()) {
        cout << "Ошибка: текст не может быть пустым" << endl;
        return 1;
    }
    
    DynamicArray codes;
    MCREATE(codes);
    
    HuffmanNode* root = buildHuffmanTree(text, codes);
    
    if (!root) {
        cout << "Ошибка: не удалось построить дерево Хаффмана" << endl;
        MCLEAR(codes);
        return 1;
    }
    
    string encoded = encode(text, codes);
    
    cout << "\nТаблица кодирования:" << endl;
    for (int i = 0; i < codes.size; i++) {
        string entry = MGET(codes, i);
        size_t colonPos = entry.find(':');
        cout << "  '" << entry[0] << "' : " << entry.substr(colonPos + 1) << endl;
    }
    
    cout << "\nИсходный текст: " << text << endl;
    cout << "Длина (бит): " << text.length() * 8 << endl;
    
    cout << "\nЗакодированная строка: " << encoded << endl;
    cout << "Длина (бит): " << encoded.length() << endl;
    
    double compression = 100.0 * (1.0 - (double)encoded.length() / (text.length() * 8));
    cout << "Степень сжатия: " << compression << "%" << endl;
    
    string decodedText = decode(encoded, root);
    cout << "\nДекодированный текст: " << decodedText << endl;
    
    if (text == decodedText) {
        cout << "Проверка: текст декодирован правильно!" << endl;
    } else {
        cout << "Ошибка: текст декодирован неправильно!" << endl;
    }
    
    MCLEAR(codes);
    deleteTree(root);
    
    return 0;
}
