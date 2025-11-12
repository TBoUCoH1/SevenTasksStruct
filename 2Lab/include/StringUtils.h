#ifndef STRINGUTILS_H
#define STRINGUTILS_H

#include <string>

int stringToInt(const std::string& str) {
    int result = 0;
    int sign = 1;
    size_t i = 0;
    
    if (str.empty()) return 0;
    
    if (str[0] == '-') {
        sign = -1;
        i = 1;
    } else if (str[0] == '+') {
        i = 1;
    }
    
    for (; i < str.length(); i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            result = result * 10 + (str[i] - '0');
        }
    }
    
    return result * sign;
}

std::string intToString(int num) {
    if (num == 0) return "0";
    
    bool negative = num < 0;
    if (negative) num = -num;
    
    std::string result = "";
    while (num > 0) {
        result = char('0' + num % 10) + result;
        num /= 10;
    }
    
    if (negative) result = "-" + result;
    return result;
}

bool isNumber(const std::string& str) {
    if (str.empty()) return false;
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') {
        if (str.length() == 1) return false;
        start = 1;
    }
    for (size_t i = start; i < str.length(); i++) {
        if (str[i] < '0' || str[i] > '9') return false;
    }
    return true;
}

#endif
