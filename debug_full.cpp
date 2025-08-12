#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

enum QuestionType {
    OP,   
    EQ,   
    Q2,   
    FUNC, 
    UNKNOWN
};

string removeQ2Prefix(const string& s) {
    if (s.find("Q2:") == 0) return s.substr(3);
    return s;
}

int toIntQ2(const string& s) {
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

int calculateDelta(int a, int b, int c) {
    return b * b - 4 * a * c;
}

vector<int> calculateRoots(int a, int b, int c) {
    vector<int> roots;
    int delta = calculateDelta(a, b, c);
    
    if (delta >= 0) {
        int sqrtDelta = sqrt(delta);
        int x1 = (-b + sqrtDelta) / (2 * a);
        int x2 = (-b - sqrtDelta) / (2 * a);
        
        if (x1 >= x2) {
            roots.push_back(x1);
            roots.push_back(x2);
        } else {
            roots.push_back(x2);
            roots.push_back(x1);
        }
    }
    
    return roots;
}

vector<int> solveQ2(const string& eq) {
    string s = removeQ2Prefix(eq);
    
    string t = "";
    for (int i = 0; i < s.size(); i++) if (s[i] != ' ') t += s[i];
    s = t;
    
    int eqPos = s.find('=');
    string left = s.substr(0, eqPos);
    
    int a = 0, b = 0, c = 0;
    
    int x2Pos = left.find("x^2");
    if (x2Pos == 0) {
        a = 1;
    } else if (x2Pos == 1 && left[0] == '-') {
        a = -1;
    } else {
        a = toIntQ2(left.substr(0, x2Pos));
    }
    
    int xPos = left.find("x", x2Pos + 3);
    if (xPos != string::npos) {
        int startPos = x2Pos + 3;
        string bPart = left.substr(startPos, xPos - startPos);
        if (bPart == "+") {
            b = 1;
        } else if (bPart == "-") {
            b = -1;
        } else if (bPart.size() > 0) {
            b = toIntQ2(bPart);
        }
    }
    
    int constPos = left.find_last_of("+-");
    if (constPos != string::npos && constPos > xPos) {
        string cPart = left.substr(constPos);
        c = toIntQ2(cPart);
    }
    
    return calculateRoots(a, b, c);
}

string calculateAnswer(const string& questionText, QuestionType type) {
    switch (type) {
        case Q2: {
            vector<int> roots = solveQ2(questionText);
            if (roots.size() == 0) {
                return "no_roots";
            } else if (roots.size() == 1) {
                return to_string(roots[0]) + "," + to_string(roots[0]);
            } else {
                return to_string(roots[0]) + "," + to_string(roots[1]);
            }
        }
        default:
            return "unknown";
    }
}

bool compareAnswers(const string& userAnswer, const string& correctAnswer, QuestionType type) {
    if (type == Q2) {
        if (correctAnswer == "no_roots") {
            return userAnswer == "no_roots";
        }
        
        cout << "Comparing Q2 answers:" << endl;
        cout << "User answer: '" << userAnswer << "'" << endl;
        cout << "Correct answer: '" << correctAnswer << "'" << endl;
        
        size_t commaPos = correctAnswer.find(',');
        if (commaPos == string::npos) {
            return false;
        } else {
            string root1 = correctAnswer.substr(0, commaPos);
            string root2 = correctAnswer.substr(commaPos + 1);
            
            size_t userComma = userAnswer.find(',');
            size_t userSpace = userAnswer.find(' ');
            size_t separator = (userComma != string::npos) ? userComma : userSpace;
            
            if (separator == string::npos) return false;
            
            string userRoot1 = userAnswer.substr(0, separator);
            string userRoot2 = userAnswer.substr(separator + 1);
            
            bool result = (userRoot1 == root1 && userRoot2 == root2) || 
                         (userRoot1 == root2 && userRoot2 == root1);
            
            cout << "Result: " << (result ? "true" : "false") << endl;
            return result;
        }
    } else {
        return userAnswer == correctAnswer;
    }
}

int main() {
    string question = "Q2:x^2-x-2=0";
    string userAnswer = "2 -1";
    
    QuestionType type = Q2;
    string correctAnswer = calculateAnswer(question, type);
    
    cout << "Question: " << question << endl;
    cout << "Correct answer: " << correctAnswer << endl;
    cout << "User answer: " << userAnswer << endl;
    
    bool result = compareAnswers(userAnswer, correctAnswer, type);
    cout << "Final result: " << (result ? "true" : "false") << endl;
    
    return 0;
} 