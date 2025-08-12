#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <climits>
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

double stringToDouble(const string& s, bool& ok) {
    ok = true;
    
    if (s.empty()) {
        ok = false;
        return 0.0;
    }
    
    double num = 0;
    double sign = 1;
    int i = 0;
    
    if (s[0] == '-') {
        sign = -1;
        i = 1;
    } else if (s[0] == '+') {
        i = 1;
    }
    
    for (; i < s.size(); i++) {
        if (s[i] >= '0' && s[i] <= '9') {
            num = num * 10 + (s[i] - '0');
        } else {
            ok = false;
            return 0.0;
        }
    }
    
    return sign * num;
}

bool compareDoubles(double a, double b, double eps = 1e-6) {
    return fabs(a - b) < eps;
}

int parseRoots(const string& s, double roots[2]) {
    cout << "DEBUG: parseRoots called with '" << s << "'" << endl;
    
    size_t comma = s.find(',');
    size_t space = s.find(' ');
    size_t sep = (comma != string::npos) ? comma : space;
    
    cout << "DEBUG: comma=" << comma << ", space=" << space << ", sep=" << sep << endl;
    
    bool ok1 = true, ok2 = true;
    
    if (sep == string::npos) {
        cout << "DEBUG: No separator found" << endl;
        roots[0] = stringToDouble(s, ok1);
        if (!ok1) return 0;
        cout << "DEBUG: Single root: " << roots[0] << endl;
        return 1;
    } else {
        cout << "DEBUG: Separator found at " << sep << endl;
        string part1 = s.substr(0, sep);
        string part2 = s.substr(sep + 1);
        cout << "DEBUG: part1='" << part1 << "', part2='" << part2 << "'" << endl;
        
        roots[0] = stringToDouble(part1, ok1);
        cout << "DEBUG: After parsing part1" << endl;
        roots[1] = stringToDouble(part2, ok2);
        cout << "DEBUG: After parsing part2" << endl;
        
        cout << "DEBUG: Root1=" << roots[0] << " (ok=" << ok1 << "), Root2=" << roots[1] << " (ok=" << ok2 << ")" << endl;
        
        if (!ok1 || !ok2) return 0;
        
        if (roots[0] < roots[1]) {
            swap(roots[0], roots[1]);
            cout << "DEBUG: Swapped to " << roots[0] << ", " << roots[1] << endl;
        }
        return 2;
    }
}

bool compareRoots(const string& user, const string& correct) {
    cout << "DEBUG: compareRoots called with user='" << user << "', correct='" << correct << "'" << endl;
    
    double u[2], c[2];
    int nu = parseRoots(user, u);
    cout << "DEBUG: User roots parsed: " << nu << endl;
    int nc = parseRoots(correct, c);
    cout << "DEBUG: Correct roots parsed: " << nc << endl;
    
    if (nu != nc) {
        cout << "DEBUG: Different number of roots" << endl;
        return false;
    }
    
    for (int i = 0; i < nu; i++) {
        cout << "DEBUG: Comparing " << u[i] << " with " << c[i] << endl;
        if (!compareDoubles(u[i], c[i])) {
            cout << "DEBUG: Roots don't match" << endl;
            return false;
        }
    }
    
    cout << "DEBUG: Roots match!" << endl;
    return true;
}

bool checkAnswer(const string& user, const string& correct, QuestionType type) {
    cout << "DEBUG: checkAnswer called with user='" << user << "', correct='" << correct << "', type=" << type << endl;
    
    bool ok1 = true, ok2 = true;
    if (type == OP || type == EQ || type == FUNC) {
        double a = stringToDouble(user, ok1);
        double b = stringToDouble(correct, ok2);
        if (!ok1 || !ok2) return false;
        return compareDoubles(a, b);
    } else if (type == Q2) {
        return compareRoots(user, correct);
    }
    
    return false;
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
        case Q2: {
            vector<int> roots = solveQ2(questionText);
            cout << "DEBUG: solveQ2 returned " << roots.size() << " roots" << endl;
            if (roots.size() == 0) {
                return "no_roots";
            } else if (roots.size() == 1) {
                string result = to_string(roots[0]) + "," + to_string(roots[0]);
                cout << "DEBUG: Q2 result: " << result << endl;
                return result;
            } else {
                string result = to_string(roots[0]) + "," + to_string(roots[1]);
                cout << "DEBUG: Q2 result: " << result << endl;
                return result;
            }
        }
        default:
            return "unknown";
    }
}

int main() {
    cout << "DEBUG: Starting program" << endl;
    
    int m, n;
    cin >> m >> n;
    cout << "DEBUG: m=" << m << ", n=" << n << endl;
    
    MathQuestion questions[100][100];
    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            string questionText;
            cin >> questionText;
            cout << "DEBUG: Reading question: " << questionText << endl;
            storeQuestion(questions, i, j, questionText);
        }
    }
    
    int k;
    cin >> k;
    cout << "DEBUG: k=" << k << endl;
    
    for (int i = 0; i < k; i++) {
        int x, y;
        cin >> x >> y;
        cout << "DEBUG: Mine at " << x << ", " << y << endl;
    }
    
    int t;
    cin >> t;
    cout << "DEBUG: t=" << t << endl;
    
    int totalScore = 0;
    
    for (int move = 0; move < t; move++) {
        int row, col;
        string userAnswer;
        
        cin >> row >> col;
        cin >> userAnswer;
        
        cout << "DEBUG: Move " << move << ": row=" << row << ", col=" << col << ", answer='" << userAnswer << "'" << endl;
        
        row--; col--;
        
        if (row < 0 || row >= m || col < 0 || col >= n) {
            cout << "DEBUG: Invalid coordinates" << endl;
            continue;
        }
        
        if (questions[row][col].visited) {
            cout << "DEBUG: Already visited" << endl;
            continue;
        }
        
        questions[row][col].visited = true;
        
        QuestionType questionType = getQuestionType(questions[row][col].text);
        string correctAnswer = calculateAnswer(questions[row][col].text, questionType);
        
        cout << "DEBUG: Question type=" << questionType << ", correct answer='" << correctAnswer << "'" << endl;
        
        bool isCorrect = checkAnswer(userAnswer, correctAnswer, questionType);
        cout << "DEBUG: isCorrect=" << isCorrect << endl;
        
        if (isCorrect) {
            totalScore++;
            cout << "DEBUG: Score increased to " << totalScore << endl;
        }
    }
    
    cout << "score:" << totalScore << endl;
    
    return 0;
} 