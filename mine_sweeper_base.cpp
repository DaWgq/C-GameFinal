/*
 * mine_sweeper_base.cpp
 */

#include <iostream>
#include <iomanip>
#include <ctime>
#include "mine_sweeper.h"
#include "cmd_console_tools.h"

using namespace std;

void InitGame(Game* g, int r, int c, int mines)
{
    g->row = r;
    g->col = c;
    g->mineNum = mines;
    g->remainingMines = mines;
    g->startTime = 0;
    g->cursorX = 0;
    g->cursorY = 0;
    g->state = PLAYING;
    g->isFirstClick = true;
    
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            g->board[i][j] = 0;
            g->mask[i][j] = 0;
        }
    }
}

void GenerateMinesSafe(Game* g, int safeRow, int safeCol)
{
    bool valid = false;
    
    while (!valid) {
        // Clear board
        for (int i = 0; i < g->row; i++) {
            for (int j = 0; j < g->col; j++) {
                g->board[i][j] = 0;
            }
        }
        
        // Place mines
        int placed = 0;
        while (placed < g->mineNum) {
            int randRow = rand() % g->row;
            int randCol = rand() % g->col;
            
            // Skip safe zone (3x3 around first click)
            int dr = randRow - safeRow;
            int dc = randCol - safeCol;
            if (dr >= -1 && dr <= 1 && dc >= -1 && dc <= 1) {
                continue;
            }
            
            if (g->board[randRow][randCol] != -1) {
                g->board[randRow][randCol] = -1;
                placed++;
            }
        }
        
        // Calculate numbers
        for (int i = 0; i < g->row; i++) {
            for (int j = 0; j < g->col; j++) {
                if (g->board[i][j] == -1) {
                    continue;
                }
                g->board[i][j] = CountMines(g, i, j);
            }
        }
        
        // Check if first click position is 0
        if (g->board[safeRow][safeCol] == 0) {
            valid = true;
        }
        // If board is too small, accept any non-mine
        int safeZoneSize = 9;
        int totalCells = g->row * g->col;
        if (totalCells - g->mineNum <= safeZoneSize) {
            if (g->board[safeRow][safeCol] != -1) {
                valid = true;
            }
        }
    }
}

static void PrintColLabel(int col)
{
    // 列标：1-9 数字 + a-u 小写字母
    if (col < 9) {
        cout << " " << (col + 1);
    }
    else {
        cout << " " << (char)('a' + col - 9);
    }
}

static int GetTextNumberColor(int num)
{
    switch (num) {
        case 1: return COLOR_HBLUE;
        case 2: return COLOR_HGREEN;
        case 3: return COLOR_HRED;
        case 4: return COLOR_HPINK;
        case 5: return COLOR_RED;
        case 6: return COLOR_HCYAN;
        case 7: return COLOR_BLACK;
        case 8: return COLOR_HBLACK;
        default: return COLOR_BLACK;
    }
}

void PrintBoard(Game* g)
{
    cout << "   ";
    for (int j = 0; j < g->col; j++) {
        PrintColLabel(j);
    }
    cout << endl;
    
    cout << "---+";
    for (int j = 0; j < g->col; j++) {
        cout << "--";
    }
    cout << endl;
    
    for (int i = 0; i < g->row; i++) {
        cout << (char)('A' + i) << "  |";
        
        for (int j = 0; j < g->col; j++) {
            if (g->mask[i][j] == 0) {
                cout << " X";
            } else if (g->mask[i][j] == 1) {
                // 黄色背景显示打开的区域
                cct_setcolor(COLOR_HYELLOW, COLOR_BLACK);
                if (g->board[i][j] == -1) {
                    cout << " *";
                } else if (g->board[i][j] == 0) {
                    cout << " 0";
                } else {
                    cct_setcolor(COLOR_HYELLOW, GetTextNumberColor(g->board[i][j]));
                    cout << " " << g->board[i][j];
                }
                cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            } else if (g->mask[i][j] == 2) {
                cout << " F";
            } else if (g->mask[i][j] == 3) {
                cout << " ?";
            }
        }
        cout << endl;
    }
}

void PrintBoardDebug(Game* g)
{
    cout << "   ";
    for (int j = 0; j < g->col; j++) {
        PrintColLabel(j);
    }
    cout << endl;
    
    cout << "---+";
    for (int j = 0; j < g->col; j++) {
        cout << "--";
    }
    cout << endl;
    
    for (int i = 0; i < g->row; i++) {
        cout << (char)('A' + i) << "  |";
        
        for (int j = 0; j < g->col; j++) {
            if (g->board[i][j] == -1) {
                cout << " *";
            } else {
                cout << " " << g->board[i][j];
            }
        }
        cout << endl;
    }
}
