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
            cout << "No comma in correct answer!" << endl;
            return false;
        } else {
            string root1 = correctAnswer.substr(0, commaPos);
            string root2 = correctAnswer.substr(commaPos + 1);
            
            cout << "Root1: '" << root1 << "', Root2: '" << root2 << "'" << endl;
            
            size_t userComma = userAnswer.find(',');
            size_t userSpace = userAnswer.find(' ');
            size_t separator = (userComma != string::npos) ? userComma : userSpace;
            
            cout << "User comma pos: " << userComma << ", User space pos: " << userSpace << endl;
            
            if (separator == string::npos) {
                cout << "No separator found in user answer!" << endl;
                return false;
            }
            
            string userRoot1 = userAnswer.substr(0, separator);
            string userRoot2 = userAnswer.substr(separator + 1);
            
            cout << "User Root1: '" << userRoot1 << "', User Root2: '" << userRoot2 << "'" << endl;
            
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
    string userAnswer = "1 -1";
    string correctAnswer = "1,-1";
    
    bool result = compareAnswers(userAnswer, correctAnswer, Q2);
    cout << "Final result: " << (result ? "true" : "false") << endl;
    
    return 0;
} 