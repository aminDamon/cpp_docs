#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <climits>
#include <sstream>
#include <algorithm>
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
    
    // First, handle negative numbers by adding parentheses around them
    string processed = "";
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '-' && (i == 0 || s[i-1] == '+' || s[i-1] == '-' || s[i-1] == '*' || s[i-1] == '/' || s[i-1] == '^')) {
            // This is a negative number, not subtraction
            processed += "(-";
            i++; // Skip the minus sign
            while (i < s.size() && isDigit(s[i])) {
                processed += s[i];
                i++;
            }
            processed += ")";
            i--; // Go back one position since the loop will increment
        } else {
            processed += s[i];
        }
    }
    
    s = processed;
    
    string nums[100];
    char ops[100];
    int ncnt = 0, ocnt = 0;
    for (int i = 0; i < s.size();) {
        if (s[i] == '(') {
            // Handle parentheses
            int j = i + 1;
            string num = "";
            while (j < s.size() && s[j] != ')') {
                num += s[j];
                j++;
            }
            nums[ncnt++] = num;
            i = j + 1;
        } else if (isDigit(s[i])) {
            // Handle positive numbers
            int j = i;
            string num = "";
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
    
    // Process operators in order of precedence: ^, */, +-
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

struct MineManager {
    int mines[100][2];  
    int k;              
    bool gameOver;      
    int score;          
    
    MineManager() : k(0), gameOver(false), score(0) {}
};

void storeMines(MineManager& manager, int k) {
    manager.k = k;
    for (int i = 0; i < k; i++) {
        cin >> manager.mines[i][0] >> manager.mines[i][1];
        manager.mines[i][0]--;
        manager.mines[i][1]--;
    }
}

bool isMine(const MineManager& manager, int row, int col) {
    for (int i = 0; i < manager.k; i++) {
        if (manager.mines[i][0] == row && manager.mines[i][1] == col) {
            return true;
        }
    }
    return false;
}

int checkGameState(MineManager& manager, int row, int col, bool correctAnswer) {
    bool hitMine = isMine(manager, row, col);
    
    if (hitMine) {
        if (!correctAnswer) {
            manager.gameOver = true;
            return 1; 
        } else {
            return 2; 
        }
    } else {
        return 0; 
    }
}

QuestionType getQuestionType(const string& questionText) {
    if (questionText.find("OP:") == 0) return OP;
    if (questionText.find("EQ:") == 0) return EQ;
    if (questionText.find("Q2:") == 0) return Q2;
    if (questionText.find("f(") == 0) return FUNC;
    return UNKNOWN;
}

string calculateAnswer(const string& questionText, QuestionType type) {
    switch (type) {
        case OP: {
            double result = evalOP(questionText);
            return to_string((int)result);
        }
        case EQ: {
            double result = solveEQ(questionText);
            return to_string((int)result);
        }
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
        case FUNC: {
            double result = evalFunc(questionText);
            return to_string((long long)result);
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
            
            while (userRoot1.size() > 0 && userRoot1[0] == ' ') userRoot1 = userRoot1.substr(1);
            while (userRoot1.size() > 0 && userRoot1[userRoot1.size()-1] == ' ') userRoot1 = userRoot1.substr(0, userRoot1.size()-1);
            while (userRoot2.size() > 0 && userRoot2[0] == ' ') userRoot2 = userRoot2.substr(1);
            while (userRoot2.size() > 0 && userRoot2[userRoot2.size()-1] == ' ') userRoot2 = userRoot2.substr(0, userRoot2.size()-1);
            
            return (userRoot1 == root1 && userRoot2 == root2) || 
                   (userRoot1 == root2 && userRoot2 == root1);
        }
    } else {
        return userAnswer == correctAnswer;
    }
}

int m, n;                    
int t;                       
MathQuestion questions[100][100];  
MineManager mineManager;     
bool gameOver = false;       
int totalScore = 0;          

int processMove(int row, int col, const string& userAnswer) {
    if (row < 0 || row >= m || col < 0 || col >= n) {
        return 0; 
    }
    
    if (questions[row][col].visited) {
        cout << "DEBUG: Cell already visited, no score" << endl;
        return 0; 
    }
    
    questions[row][col].visited = true;
    
    QuestionType questionType = getQuestionType(questions[row][col].text);
    string correctAnswer = calculateAnswer(questions[row][col].text, questionType);
    
    bool isCorrect = compareAnswers(userAnswer, correctAnswer, questionType);
    
    int gameState = checkGameState(mineManager, row, col, isCorrect);
    
    if (isCorrect && gameState == 0) {
        totalScore++;
        cout << "DEBUG: Correct answer! Score now: " << totalScore << endl;
    } else {
        cout << "DEBUG: Wrong answer or mine. User: '" << userAnswer << "', Correct: '" << correctAnswer << "', GameState: " << gameState << endl;
    }
    
    return gameState;
}

void readInput() {
    cin >> m >> n;
    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            string questionText;
            cin >> questionText;
            storeQuestion(questions, i, j, questionText);
        }
    }
    
    int k;
    cin >> k;
    storeMines(mineManager, k);
    
    cin >> t;
}

void displayResults() {
    cout << "score:" << totalScore << endl;
    if (gameOver) {
        cout << "GameOver" << endl;
    }
}

int main() {
    // Test case 2 data
    string questions[5][2] = {
        {"f(10):3x+10", "Q2:x^2-1=0"},
        {"OP:-3^2+11-51/17*11", "f(10):-10x^4+14x"},
        {"EQ:11=11-x", "Q2:x^2-x-6=0"},
        {"f(12):x^4+16x^2-16", "EQ:x-12=12"},
        {"OP:12^3+2", "OP:11+3*70/35"}
    };
    
    int mines[5][2] = {{3,0}, {4,0}, {1,1}, {0,0}, {2,0}}; // 0-indexed
    int k = 5;
    
    // User moves and answers (all 10 moves)
    int moves[10][2] = {{4,1}, {4,1}, {1,1}, {0,0}, {2,0}, {1,1}, {2,0}, {1,1}, {1,1}, {2,1}}; // 1-indexed
    string answers[10] = {"10", "17", "5 -2", "-13", "-24", "17", "40", "1 1", "3 -2", "21"};
    
    cout << "Analyzing test case 2:" << endl;
    cout << "Mines: ";
    for (int i = 0; i < k; i++) {
        cout << "(" << mines[i][0]+1 << "," << mines[i][1]+1 << ") ";
    }
    cout << endl << endl;
    
    int score = 0;
    bool gameOver = false;
    
    for (int i = 0; i < 10; i++) {
        int row = moves[i][0] - 1; // Convert to 0-indexed
        int col = moves[i][1] - 1;
        string question = questions[row][col];
        string answer = answers[i];
        
        cout << "Move " << (i+1) << ": (" << moves[i][0] << "," << moves[i][1] << ")" << endl;
        cout << "Question: " << question << endl;
        cout << "Answer: " << answer << endl;
        
        // Check if it's a mine
        bool isMine = false;
        for (int j = 0; j < k; j++) {
            if (mines[j][0] == row && mines[j][1] == col) {
                isMine = true;
                break;
            }
        }
        cout << "Is mine: " << (isMine ? "YES" : "NO") << endl;
        cout << "Question type: " << getQuestionType(question) << endl;
        
        // For now, let's assume all answers are correct for debugging
        if (isMine) {
            cout << "Hit mine with correct answer - no score, continue" << endl;
        } else {
            cout << "Correct answer - +1 score" << endl;
            score++;
        }
        cout << "Current score: " << score << endl;
        cout << "---" << endl;
        
        // Check for game over condition (mine with wrong answer)
        if (isMine && answer != "correct") { // Assuming wrong answer for now
            cout << "GAME OVER - Hit mine with wrong answer!" << endl;
            gameOver = true;
            break;
        }
    }
    
    cout << "Final score: " << score << endl;
    cout << "Game over: " << (gameOver ? "YES" : "NO") << endl;
    
    return 0;
} 