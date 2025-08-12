#include <iostream>
#include <string>
#include <cmath>
using namespace std;

double stringToDouble(const string& s, bool& ok) {
    cout << "stringToDouble called with: '" << s << "'" << endl;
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
            cout << "Invalid character: " << s[i] << endl;
            return 0.0;
        }
    }
    
    cout << "Result: " << (sign * num) << endl;
    return sign * num;
}

int parseRoots(const string& s, double roots[2]) {
    cout << "Parsing: '" << s << "'" << endl;
    
    size_t comma = s.find(',');
    size_t space = s.find(' ');
    size_t sep = (comma != string::npos) ? comma : space;
    
    cout << "Comma pos: " << comma << ", Space pos: " << space << ", Sep: " << sep << endl;
    
    bool ok1 = true, ok2 = true;
    
    if (sep == string::npos) {
        cout << "No separator found" << endl;
        roots[0] = stringToDouble(s, ok1);
        if (!ok1) return 0;
        cout << "Single root: " << roots[0] << endl;
        return 1;
    } else {
        cout << "Separator found at position " << sep << endl;
        string part1 = s.substr(0, sep);
        string part2 = s.substr(sep + 1);
        cout << "Part1: '" << part1 << "', Part2: '" << part2 << "'" << endl;
        
        roots[0] = stringToDouble(part1, ok1);
        cout << "After parsing part1" << endl;
        roots[1] = stringToDouble(part2, ok2);
        cout << "After parsing part2" << endl;
        
        cout << "Root1: " << roots[0] << " (ok=" << ok1 << "), Root2: " << roots[1] << " (ok=" << ok2 << ")" << endl;
        
        if (!ok1 || !ok2) return 0;
        
        if (roots[0] < roots[1]) {
            swap(roots[0], roots[1]);
            cout << "Swapped: " << roots[0] << ", " << roots[1] << endl;
        }
        return 2;
    }
}

int main() {
    double roots[2];
    
    cout << "=== Testing '1,-1' ===" << endl;
    int n1 = parseRoots("1,-1", roots);
    cout << "Result: " << n1 << " roots" << endl;
    cout << "About to enter for loop" << endl;
    for (int i = 0; i < n1; i++) {
        cout << "Loop iteration " << i << endl;
        cout << "Root " << i << ": " << roots[i] << endl;
    }
    cout << "After for loop" << endl;
    
    cout << "\n=== Testing '1 -1' ===" << endl;
    int n2 = parseRoots("1 -1", roots);
    cout << "Result: " << n2 << " roots" << endl;
    for (int i = 0; i < n2; i++) {
        cout << "Root " << i << ": " << roots[i] << endl;
    }
    
    return 0;
}