/*
 * mine_sweeper_tools.cpp
 */

#include <iostream>
#include "mine_sweeper.h"
#include "cmd_console_tools.h"

using namespace std;

int CountMines(Game* g, int r, int c)
{
    int count = 0;
    for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) {
                continue;
            }
            int ni = r + di;
            int nj = c + dj;
            if (ni >= 0 && ni < g->row && nj >= 0 && nj < g->col) {
                if (g->board[ni][nj] == -1) {
                    count++;
                }
            }
        }
    }
    return count;
}

void Expand(Game* g, int r, int c)
{
    if (r < 0 || r >= g->row || c < 0 || c >= g->col) {
        return;
    }
    
    if (g->mask[r][c] != 0) {
        return;
    }
    
    if (g->board[r][c] == -1) {
        return;
    }
    
    g->mask[r][c] = 1;
    
    if (g->board[r][c] > 0) {
        return;
    }
    
    for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) {
                continue;
            }
            Expand(g, r + di, c + dj);
        }
    }
}

void Click(Game* g, int r, int c)
{
    if (r < 0 || r >= g->row || c < 0 || c >= g->col) {
        return;
    }
    
    if (g->isFirstClick) {
        GenerateMinesSafe(g, r, c);
        g->isFirstClick = false;
    }
    
    if (g->mask[r][c] == 1 || g->mask[r][c] == 2) {
        return;
    }
    
    if (g->board[r][c] == -1) {
        g->state = LOSE;
        for (int i = 0; i < g->row; i++) {
            for (int j = 0; j < g->col; j++) {
                if (g->board[i][j] == -1) {
                    g->mask[i][j] = 1;
                }
            }
        }
        return;
    }
    
    Expand(g, r, c);
}

void ToggleFlag(Game* g, int r, int c)
{
    if (r < 0 || r >= g->row || c < 0 || c >= g->col) {
        return;
    }
    
    if (g->mask[r][c] == 1) {
        return;
    }
    
    if (g->mask[r][c] == 0) {
        g->mask[r][c] = 2;
        g->remainingMines--;
    } else if (g->mask[r][c] == 2) {
        g->mask[r][c] = 3;
        g->remainingMines++;
    } else if (g->mask[r][c] == 3) {
        g->mask[r][c] = 0;
    }
}

bool CheckWin(Game* g)
{
    int unopened = 0;
    for (int i = 0; i < g->row; i++) {
        for (int j = 0; j < g->col; j++) {
            if (g->mask[i][j] == 0 || g->mask[i][j] == 2) {
                unopened++;
            }
        }
    }
    return (unopened == g->mineNum);
}

void to_be_continued(const char* prompt)
{
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    if (prompt[0] != '\0') {
        cout << prompt << "，";
    }
    cout << "按回车键继续...";
    cin.ignore(10000, '\n');
    cin.get();
}
