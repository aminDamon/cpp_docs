#ifndef GAME_DISPLAY_H
#define GAME_DISPLAY_H

#include <iostream>
#include <string>
using namespace std;


void displayScore(int score) {
    cout << "Score: " << score << endl;
}


void displayMove(int row, int col, const string& answer, bool isCorrect) {
    cout << "Move: (" << row << "," << col << ") - Answer: " 
         << (isCorrect ? "correct" : "incorrect") << endl;
}


void displayGameOver() {
    cout << "Game Over!" << endl;
}


void displayResult(int finalScore, bool gameWon) {
    cout << "Final Score: " << finalScore << endl;
    if (gameWon) {
        cout << "Game Won!" << endl;
    } else {
        cout << "Game Over!" << endl;
    }
}


void displayGameStatus(bool isPlaying) {
    cout << "Game Status: " << (isPlaying ? "Playing" : "Game Over") << endl;
}


void displayGameStatus(int score, bool gameOver, int lastRow = -1, int lastCol = -1, 
                      const string& lastAnswer = "", bool lastCorrect = false) {
    cout << "=== Game Status ===" << endl;
    
    
    displayScore(score);
    
    
    displayGameStatus(!gameOver);
    
    
    if (lastRow >= 0 && lastCol >= 0 && !lastAnswer.empty()) {
        displayMove(lastRow, lastCol, lastAnswer, lastCorrect);
    }
    
    
    if (gameOver) {
        displayGameOver();
    }
    
    cout << "==================" << endl;
}


void displaySuccess(const string& message) {
    cout << "SUCCESS: " << message << endl;
}


void displayError(const string& message) {
    cout << "ERROR: " << message << endl;
}


void displayWarning(const string& message) {
    cout << "WARNING: " << message << endl;
}


void displayInfo(const string& message) {
    cout << "INFO: " << message << endl;
}


void displaySeparator() {
    cout << "----------------------------------------" << endl;
}


void displaySection(const string& title) {
    cout << "=== " << title << " ===" << endl;
}


void displayGameSummary(int totalMoves, int correctAnswers, int score, bool gameWon) {
    displaySection("Game Summary");
    cout << "Total Moves: " << totalMoves << endl;
    cout << "Correct Answers: " << correctAnswers << endl;
    cout << "Accuracy: " << (totalMoves > 0 ? (correctAnswers * 100.0 / totalMoves) : 0) << "%" << endl;
    displayScore(score);
    displayResult(score, gameWon);
    displaySeparator();
}

#endif 