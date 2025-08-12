#ifndef ERROR_MANAGER_H
#define ERROR_MANAGER_H

#include <iostream>
#include <string>
using namespace std;


enum ErrorType {
    INPUT_ERROR,
    CALCULATION_ERROR,
    MEMORY_ERROR,
    LOGIC_ERROR,
    VALIDATION_ERROR
};


struct ErrorInfo {
    ErrorType type;
    string message;
    string details;
    bool isCritical;
    
    ErrorInfo(ErrorType t, const string& msg, const string& det = "", bool critical = false)
        : type(t), message(msg), details(det), isCritical(critical) {}
};




bool validateDimensions(int m, int n, ErrorInfo& error) {
    if (m < 1 || m > 10) {
        error = ErrorInfo(VALIDATION_ERROR, "Invalid row dimension", 
                         "Row dimension must be between 1 and 10", true);
        return false;
    }
    if (n < 1 || n > 10) {
        error = ErrorInfo(VALIDATION_ERROR, "Invalid column dimension", 
                         "Column dimension must be between 1 and 10", true);
        return false;
    }
    return true;
}


bool validateCoordinates(int row, int col, int maxRows, int maxCols, ErrorInfo& error) {
    if (row < 0 || row >= maxRows) {
        error = ErrorInfo(VALIDATION_ERROR, "Invalid row coordinate", 
                         "Row must be between 0 and " + to_string(maxRows - 1), false);
        return false;
    }
    if (col < 0 || col >= maxCols) {
        error = ErrorInfo(VALIDATION_ERROR, "Invalid column coordinate", 
                         "Column must be between 0 and " + to_string(maxCols - 1), false);
        return false;
    }
    return true;
}


bool validateMineCount(int k, int totalCells, ErrorInfo& error) {
    if (k < 0) {
        error = ErrorInfo(VALIDATION_ERROR, "Invalid mine count", 
                         "Mine count cannot be negative", true);
        return false;
    }
    if (k > totalCells) {
        error = ErrorInfo(VALIDATION_ERROR, "Too many mines", 
                         "Mine count cannot exceed total cells (" + to_string(totalCells) + ")", true);
        return false;
    }
    return true;
}


bool validateMoveCount(int t, ErrorInfo& error) {
    if (t < 1) {
        error = ErrorInfo(VALIDATION_ERROR, "Invalid move count", 
                         "Move count must be at least 1", true);
        return false;
    }
    if (t > 100) {
        error = ErrorInfo(VALIDATION_ERROR, "Too many moves", 
                         "Move count cannot exceed 100", true);
        return false;
    }
    return true;
}


bool validateQuestion(const string& question, ErrorInfo& error) {
    if (question.empty()) {
        error = ErrorInfo(VALIDATION_ERROR, "Empty question", 
                         "Question cannot be empty", false);
        return false;
    }
    
    
    if (question.find("OP:") == 0) return true;
    if (question.find("EQ:") == 0) return true;
    if (question.find("Q2:") == 0) return true;
    if (question.find("f(") == 0) return true;
    
    error = ErrorInfo(VALIDATION_ERROR, "Invalid question format", 
                     "Question must start with OP:, EQ:, Q2:, or f(", false);
    return false;
}


bool validateAnswer(const string& answer, ErrorInfo& error) {
    if (answer.empty()) {
        error = ErrorInfo(VALIDATION_ERROR, "Empty answer", 
                         "Answer cannot be empty", false);
        return false;
    }
    
    
    if (answer == "no_roots") return true;
    
    
    bool hasDigit = false;
    bool hasInvalidChar = false;
    
    for (char c : answer) {
        if (isdigit(c)) {
            hasDigit = true;
        } else if (c != '-' && c != '.' && c != ',') {
            hasInvalidChar = true;
        }
    }
    
    if (!hasDigit) {
        error = ErrorInfo(VALIDATION_ERROR, "Invalid answer format", 
                         "Answer must contain at least one digit", false);
        return false;
    }
    
    if (hasInvalidChar) {
        error = ErrorInfo(VALIDATION_ERROR, "Invalid characters in answer", 
                         "Answer can only contain digits, minus sign, dot, and comma", false);
        return false;
    }
    
    return true;
}




void handleInputError(const ErrorInfo& error) {
    cout << "INPUT ERROR: " << error.message << endl;
    if (!error.details.empty()) {
        cout << "Details: " << error.details << endl;
    }
    if (error.isCritical) {
        cout << "Critical error - program will exit." << endl;
        exit(1);
    }
}


void handleCalculationError(const ErrorInfo& error) {
    cout << "CALCULATION ERROR: " << error.message << endl;
    if (!error.details.empty()) {
        cout << "Details: " << error.details << endl;
    }
    if (error.isCritical) {
        cout << "Critical error - program will exit." << endl;
        exit(1);
    }
}


void handleMemoryError(const ErrorInfo& error) {
    cout << "MEMORY ERROR: " << error.message << endl;
    if (!error.details.empty()) {
        cout << "Details: " << error.details << endl;
    }
    cout << "Critical error - program will exit." << endl;
    exit(1);
}


void handleLogicError(const ErrorInfo& error) {
    cout << "LOGIC ERROR: " << error.message << endl;
    if (!error.details.empty()) {
        cout << "Details: " << error.details << endl;
    }
    if (error.isCritical) {
        cout << "Critical error - program will exit." << endl;
        exit(1);
    }
}


void displayError(const ErrorInfo& error) {
    switch (error.type) {
        case INPUT_ERROR:
            handleInputError(error);
            break;
        case CALCULATION_ERROR:
            handleCalculationError(error);
            break;
        case MEMORY_ERROR:
            handleMemoryError(error);
            break;
        case LOGIC_ERROR:
            handleLogicError(error);
            break;
        case VALIDATION_ERROR:
            if (error.isCritical) {
                handleLogicError(error);
            } else {
                cout << "VALIDATION ERROR: " << error.message << endl;
                if (!error.details.empty()) {
                    cout << "Details: " << error.details << endl;
                }
            }
            break;
    }
}




bool checkDivisionByZero(double divisor, ErrorInfo& error) {
    if (divisor == 0.0) {
        error = ErrorInfo(CALCULATION_ERROR, "Division by zero", 
                         "Cannot divide by zero", true);
        return false;
    }
    return true;
}


bool checkOverflow(long long result, ErrorInfo& error) {
    if (result > INT_MAX || result < INT_MIN) {
        error = ErrorInfo(CALCULATION_ERROR, "Integer overflow", 
                         "Result exceeds integer limits", true);
        return false;
    }
    return true;
}


bool validateArrayAccess(int index, int size, ErrorInfo& error) {
    if (index < 0 || index >= size) {
        error = ErrorInfo(MEMORY_ERROR, "Array index out of bounds", 
                         "Index " + to_string(index) + " is out of range [0, " + to_string(size-1) + "]", true);
        return false;
    }
    return true;
}


bool validateGameInput(int m, int n, int k, int t, ErrorInfo& error) {
    
    if (!validateDimensions(m, n, error)) {
        return false;
    }
    
    
    if (!validateMineCount(k, m * n, error)) {
        return false;
    }
    
    
    if (!validateMoveCount(t, error)) {
        return false;
    }
    
    return true;
}

#endif 