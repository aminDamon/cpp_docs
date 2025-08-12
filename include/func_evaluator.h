#ifndef FUNC_EVALUATOR_H
#define FUNC_EVALUATOR_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;


string removeFuncPrefix(const string& s) {
    int colonPos = s.find(':');
    if (colonPos != string::npos) {
        return s.substr(colonPos + 1);
    }
    return s;
}


long long extractXValue(const string& s) {
    int startPos = s.find('(') + 1;
    int endPos = s.find(')');
    string xStr = s.substr(startPos, endPos - startPos);
    return stoll(xStr);
}


long long power(long long base, int exp) {
    long long result = 1;
    for (int i = 0; i < exp; i++) {
        result *= base;
    }
    return result;
}


long long toIntFunc(const string& s) {
    if (s.empty()) return 0;
    long long num = 0;
    long long sign = 1;
    int i = 0;
    if (s[0] == '-') {
        sign = -1;
        i = 1;
    } else if (s[0] == '+') {
        i = 1;
    }
    for (; i < s.size(); i++) {
        num = num * 10 + (s[i] - '0');
    }
    return num * sign;
}


vector<string> parseTerms(const string& poly) {
    vector<string> terms;
    string current = "";
    
    for (int i = 0; i < poly.size(); i++) {
        char c = poly[i];
        if (c == '+' || c == '-') {
            if (!current.empty()) {
                terms.push_back(current);
            }
            current = c;
        } else {
            current += c;
        }
    }
    if (!current.empty()) {
        terms.push_back(current);
    }
    
    return terms;
}


long long evaluateTerm(const string& term, long long x) {
    if (term.empty()) return 0;
    
    
    if (term.find('x') == string::npos) {
        return toIntFunc(term);
    }
    
    
    if (term.find("x^") != string::npos) {
        int xPos = term.find('x');
        int powerPos = term.find('^');
        int powerVal = term[powerPos + 1] - '0';
        
        if (xPos == 0) {
            
            return power(x, powerVal);
        } else if (xPos == 1 && (term[0] == '+' || term[0] == '-')) {
            
            long long sign = (term[0] == '-') ? -1 : 1;
            return sign * power(x, powerVal);
        } else {
            
            string coeffStr = term.substr(0, xPos);
            long long coeff = toIntFunc(coeffStr);
            return coeff * power(x, powerVal);
        }
    }
    
    
    int xPos = term.find('x');
    if (xPos == 0) {
        
        return x;
    } else if (xPos == 1 && (term[0] == '+' || term[0] == '-')) {
        
        long long sign = (term[0] == '-') ? -1 : 1;
        return sign * x;
    } else {
        
        string coeffStr = term.substr(0, xPos);
        long long coeff = toIntFunc(coeffStr);
        return coeff * x;
    }
}




double evalFunc(const string& func) {
    
    long long x = extractXValue(func);
    
    
    string polynomial = removeFuncPrefix(func);
    
    
    string cleanPoly = "";
    for (int i = 0; i < polynomial.size(); i++) {
        if (polynomial[i] != ' ') cleanPoly += polynomial[i];
    }
    
    
    if (!cleanPoly.empty() && cleanPoly[0] != '+' && cleanPoly[0] != '-') {
        cleanPoly = "+" + cleanPoly;
    }
    
    
    vector<string> terms = parseTerms(cleanPoly);
    
    
    long long result = 0;
    for (const string& term : terms) {
        result += evaluateTerm(term, x);
    }
    
    return (double)result;
}

#endif 