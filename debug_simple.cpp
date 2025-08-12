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
    
    cout << "After cleaning: " << s << endl;
    
    int eqPos = s.find('=');
    string left = s.substr(0, eqPos);
    
    cout << "Left side: " << left << endl;
    
    int a = 0, b = 0, c = 0;
    
    int x2Pos = left.find("x^2");
    if (x2Pos == 0) {
        a = 1;
    } else if (x2Pos == 1 && left[0] == '-') {
        a = -1;
    } else {
        a = toIntQ2(left.substr(0, x2Pos));
    }
    
    cout << "a = " << a << endl;
    
    int xPos = left.find("x", x2Pos + 3);
    if (xPos != string::npos) {
        int startPos = x2Pos + 3;
        string bPart = left.substr(startPos, xPos - startPos);
        cout << "bPart: '" << bPart << "'" << endl;
        if (bPart == "+") {
            b = 1;
        } else if (bPart == "-") {
            b = -1;
        } else if (bPart.size() > 0) {
            b = toIntQ2(bPart);
        }
    }
    
    cout << "b = " << b << endl;
    
    int constPos = left.find_last_of("+-");
    if (constPos != string::npos && constPos > xPos) {
        string cPart = left.substr(constPos);
        c = toIntQ2(cPart);
    }
    
    cout << "c = " << c << endl;
    
    return calculateRoots(a, b, c);
}

string calculateAnswer(const string& questionText, QuestionType type) {
    switch (type) {
        case Q2: {
            vector<int> roots = solveQ2(questionText);
            cout << "Roots found: ";
            for (int root : roots) {
                cout << root << " ";
            }
            cout << endl;
            
            if (roots.size() == 0) {
                return "no_roots";
            } else if (roots.size() == 1) {
                string result = to_string(roots[0]) + "," + to_string(roots[0]);
                cout << "Result: " << result << endl;
                return result;
            } else {
                string result = to_string(roots[0]) + "," + to_string(roots[1]);
                cout << "Result: " << result << endl;
                return result;
            }
        }
        default:
            return "unknown";
    }
}

int main() {
    string question = "Q2:x^2-x-2=0";
    QuestionType type = Q2;
    
    cout << "Question: " << question << endl;
    string correctAnswer = calculateAnswer(question, type);
    cout << "Correct answer: " << correctAnswer << endl;
    
    return 0;
} 