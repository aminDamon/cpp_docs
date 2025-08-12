#ifndef MINE_MANAGER_H
#define MINE_MANAGER_H

#include <iostream>
#include <string>
using namespace std;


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
        
        if (correctAnswer) {
            manager.score++;
        }
        return 0; 
    }
}


void getFinalStatus(const MineManager& manager) {
    cout << manager.score << endl;
    if (manager.gameOver) {
        cout << "Game Over!" << endl;
    } else {
        cout << "Game Won!" << endl;
    }
}


void printMines(const MineManager& manager) {
    cout << "Number of mines: " << manager.k << endl;
    cout << "Mine positions:" << endl;
    for (int i = 0; i < manager.k; i++) {
        cout << "Mine " << i+1 << ": (" << manager.mines[i][0] << ", " << manager.mines[i][1] << ")" << endl;
    }
}

#endif 