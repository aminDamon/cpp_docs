#ifndef EQ_SOLVER_H
#define EQ_SOLVER_H

#include <iostream>
#include <string>
using namespace std;


string removeEQPrefix(const string& s) {
    if (s.find("EQ:") == 0) return s.substr(3);
    return s;
}


int toIntEq(const string& s) {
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





double solveEQ(const string& eq) {
    string s = removeEQPrefix(eq);
    
    string t = "";
    for (int i = 0; i < s.size(); i++) if (s[i] != ' ') t += s[i];
    s = t;
    
    int eqPos = s.find('=');
    string left = s.substr(0, eqPos);
    string right = s.substr(eqPos+1);
    
    int c = toIntEq(right);
    
    int a = 0, b = 0;
    int xPos = left.find('x');
    
    if (xPos == 0) {
        a = 1;
    } else if (xPos == 1 && left[0] == '-') {
        a = -1;
    } else {
        a = toIntEq(left.substr(0, xPos));
    }
    
    if (xPos+1 < left.size()) {
        char op = left[xPos+1];
        string bstr = left.substr(xPos+2);
        if (bstr.size() > 0) {
            b = toIntEq((op == '-') ? ("-"+bstr) : bstr);
        }
    }
    
    return double(c - b) / a;
}

#endif 
