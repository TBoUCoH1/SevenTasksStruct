#include <iostream>
#include "Stack.h"
#include "StringUtils.h"

using namespace std;

int RPN(const string& expression) {
    Stack stack;
    SCREATE(stack);
    
    string token = "";
    for (size_t i = 0; i <= expression.length(); i++) {
        char ch = (i < expression.length()) ? expression[i] : ' ';
        
        if (ch == ' ' || ch == '\t') {
            if (!token.empty()) {
                if (isNumber(token)) {
                    SPUSH(stack, token);
                } else if (token == "+" || token == "-" || token == "*" || token == "/") {
                    if (stack.size < 2) {
                        cout << "Ошибка: недостаточно операндов" << endl;
                        SCLEAR(stack);
                        return 0;
                    }
                    
                    string b_str = SPOP(stack);
                    string a_str = SPOP(stack);
                    
                    int a = stringToInt(a_str);
                    int b = stringToInt(b_str);
                    int result = 0;
                    
                    if (token == "+") result = a + b;
                    else if (token == "-") result = a - b;
                    else if (token == "*") result = a * b;
                    else if (token == "/") {
                        if (b == 0) {
                            cout << "Ошибка: деление на ноль" << endl;
                            SCLEAR(stack);
                            return 0;
                        }
                        result = a / b;
                    }
                    
                    SPUSH(stack, intToString(result));
                } else {
                    cout << "Ошибка: неизвестный токен '" << token << "'" << endl;
                    SCLEAR(stack);
                    return 0;
                }
                token = "";
            }
        } else {
            token += ch;
        }
    }
    
    if (stack.size != 1) {
        cout << "Ошибка: некорректное выражение" << endl;
        SCLEAR(stack);
        return 0;
    }
    
    int finalResult = stringToInt(SPOP(stack));
    SCLEAR(stack);
    return finalResult;
}

int main() {
    cout << "Обратная польская запись (RPN)" << endl;
    cout << "Введите выражение (например: 3 4 + 2 *): ";
    
    string expression;
    getline(cin, expression);
    
    int result = RPN(expression);
    cout << "Результат: " << result << endl;
    
    return 0;
}
