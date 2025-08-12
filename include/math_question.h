#ifndef MATH_QUESTION_H
#define MATH_QUESTION_H

#include <iostream>
#include <string>
using namespace std;


enum QuestionType {
    OP,   
    EQ,   
    Q2,   
    FUNC, 
    UNKNOWN
};


struct MathQuestion {
    QuestionType type;   
    string text;         
    string answer;       
    bool visited;        
    MathQuestion() : type(UNKNOWN), text(""), answer(""), visited(false) {}
};


QuestionType detectType(const string& s) {
    if (s.find("OP:") == 0) return OP;
    if (s.find("EQ:") == 0) return EQ;
    if (s.find("Q2:") == 0) return Q2;
    if (s.find("f(") == 0) return FUNC;
    return UNKNOWN;
}


void storeQuestion(MathQuestion arr[][100], int i, int j, const string& s) {
    arr[i][j].type = detectType(s);
    arr[i][j].text = s;
    arr[i][j].answer = ""; 
    arr[i][j].visited = false;
}

#endif 