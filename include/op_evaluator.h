#ifndef OP_EVALUATOR_H
#define OP_EVALUATOR_H

#include <iostream>
#include <string>
using namespace std;


bool isDigit(char c) {
    return c >= '0' && c <= '9';
}


bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}


int power(int base, int exp) {
    int result = 1;
    for (int i = 0; i < exp; i++)
        result *= base;
    return result;
}


int toInt(const string& s) {
    int num = 0;
    int sign = 1;
    int i = 0;
    if (s[0] == '-') {
        sign = -1;
        i = 1;
    }
    for (; i < s.size(); i++) {
        num = num * 10 + (s[i] - '0');
    }
    return num * sign;
}






double evalOP(const string& expr) {
    string s = expr;
    if (s.find("OP:") == 0) s = s.substr(3);
    
    string t = "";
    for (int i = 0; i < s.size(); i++) if (s[i] != ' ') t += s[i];
    s = t;
    
    string nums[100];
    char ops[100];
    int ncnt = 0, ocnt = 0;
    for (int i = 0; i < s.size();) {
        if (s[i] == '(') {
            
            int j = i + 1;
            string num = "";
            while (j < s.size() && s[j] != ')') {
                num += s[j];
                j++;
            }
            nums[ncnt++] = num;
            i = j + 1;
        } else if (isDigit(s[i]) || (s[i] == '-' && (i == 0 || isOperator(s[i-1])))) {
            
            int j = i;
            string num = "";
            if (s[j] == '-') {
                num += '-';
                j++;
            }
            while (j < s.size() && isDigit(s[j])) {
                num += s[j];
                j++;
            }
            nums[ncnt++] = num;
            i = j;
        } else if (isOperator(s[i])) {
            ops[ocnt++] = s[i];
            i++;
        } else {
            i++;
        }
    }
    
    for (int i = 0; i < ocnt; i++) {
        if (ops[i] == '^') {
            int a = toInt(nums[i]);
            int b = toInt(nums[i+1]);
            int res = power(a, b);
            nums[i] = to_string(res);
            
            for (int j = i+1; j < ncnt-1; j++) nums[j] = nums[j+1];
            for (int j = i; j < ocnt-1; j++) ops[j] = ops[j+1];
            ncnt--;
            ocnt--;
            i--;
        }
    }
    
    for (int i = 0; i < ocnt; i++) {
        if (ops[i] == '*' || ops[i] == '/') {
            int a = toInt(nums[i]);
            int b = toInt(nums[i+1]);
            int res = (ops[i] == '*') ? a * b : a / b;
            nums[i] = to_string(res);
            for (int j = i+1; j < ncnt-1; j++) nums[j] = nums[j+1];
            for (int j = i; j < ocnt-1; j++) ops[j] = ops[j+1];
            ncnt--;
            ocnt--;
            i--;
        }
    }
    
    for (int i = 0; i < ocnt; i++) {
        if (ops[i] == '+' || ops[i] == '-') {
            int a = toInt(nums[i]);
            int b = toInt(nums[i+1]);
            int res = (ops[i] == '+') ? a + b : a - b;
            nums[i] = to_string(res);
            for (int j = i+1; j < ncnt-1; j++) nums[j] = nums[j+1];
            for (int j = i; j < ocnt-1; j++) ops[j] = ops[j+1];
            ncnt--;
            ocnt--;
            i--;
        }
    }
    return toInt(nums[0]);
}

#endif 