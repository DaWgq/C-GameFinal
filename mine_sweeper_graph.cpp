/*
 * mine_sweeper_graph.cpp
 */

#include <iostream>
#include <ctime>
#include "mine_sweeper.h"
#include "cmd_console_tools.h"

using namespace std;

const int OFFSET_X = 2;
const int OFFSET_Y = 2;
const int CELL_WIDTH = 6;
const int CELL_HEIGHT = 3;

static int GetNumberColor(int num)
{
    switch (num) {
        case 1: return COLOR_HBLUE;
        case 2: return COLOR_HGREEN;
        case 3: return COLOR_HRED;
        case 4: return COLOR_BLUE;
        case 5: return COLOR_RED;
        case 6: return COLOR_HCYAN;
        case 7: return COLOR_BLACK;
        case 8: return COLOR_HBLACK;
        default: return COLOR_WHITE;
    }
}

// 绘制内部数组的格子内容（功能5用）
static void DrawCellDebug(Game* g, int r, int c)
{
    int screenX = OFFSET_X + 4 + c * CELL_WIDTH;
    int screenY = OFFSET_Y + 2 + r * CELL_HEIGHT;
    
    int bgColor = COLOR_HBLACK;  // 灰色背景
    int fgColor = COLOR_WHITE;
    char ch = ' ';
    
    if (g->board[r][c] == -1) {
        fgColor = COLOR_BLACK;
        ch = '*';
    }
    else if (g->board[r][c] == 0) {
        ch = ' ';  // 0不显示
    }
    else {
        fgColor = GetNumberColor(g->board[r][c]);
        ch = '0' + g->board[r][c];
    }
    
    for (int dy = 0; dy < 2; dy++) {
        cct_showstr(screenX, screenY + dy, "    ", bgColor, fgColor);
    }
    cct_showch(screenX + 2, screenY, ch, bgColor, fgColor);
}

// 绘制内部数组的框架（功能5用）
void DrawBoardDebug(Game* g)
{
    int consoleWidth = OFFSET_X + 6 + g->col * CELL_WIDTH + 10;
    int consoleHeight = OFFSET_Y + 4 + g->row * CELL_HEIGHT + 5;
    cct_setconsoleborder(consoleWidth, consoleHeight);
    
    cct_cls();
    cct_setcursor(CCT_CURSOR_INVISIBLE);
    
    int startX = OFFSET_X;
    int startY = OFFSET_Y;
    
    // 列标
    cct_gotoxy(startX + 4, startY);
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    for (int c = 0; c < g->col; c++) {
        char colLabel = 'a' + c;
        cout << colLabel << "     ";
    }
    
    int gridStartY = startY + 1;
    
    // 顶部边框
    cct_showstr(startX, gridStartY, "  ╔", COLOR_BLACK, COLOR_WHITE);
    for (int c = 0; c < g->col; c++) {
        cct_showstr(startX + 4 + c * CELL_WIDTH, gridStartY, "════", COLOR_BLACK, COLOR_WHITE);
        if (c < g->col - 1) {
            cct_showstr(startX + 4 + c * CELL_WIDTH + 4, gridStartY, "╦═", COLOR_BLACK, COLOR_WHITE);
        }
    }
    cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, gridStartY, "╗", COLOR_BLACK, COLOR_WHITE);
    
    // 行
    for (int r = 0; r < g->row; r++) {
        int cellY = gridStartY + 1 + r * CELL_HEIGHT;
        
        // 行标
        cct_showch(startX, cellY, 'A' + r, COLOR_BLACK, COLOR_WHITE);
        cct_showstr(startX + 2, cellY, "║", COLOR_BLACK, COLOR_WHITE);
        cct_showstr(startX + 2, cellY + 1, "║", COLOR_BLACK, COLOR_WHITE);
        
        // 格子内容
        for (int c = 0; c < g->col; c++) {
            DrawCellDebug(g, r, c);
            if (c < g->col - 1) {
                cct_showstr(startX + 4 + c * CELL_WIDTH + 4, cellY, "║", COLOR_BLACK, COLOR_WHITE);
                cct_showstr(startX + 4 + c * CELL_WIDTH + 4, cellY + 1, "║", COLOR_BLACK, COLOR_WHITE);
            }
        }
        
        cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, cellY, "║", COLOR_BLACK, COLOR_WHITE);
        cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, cellY + 1, "║", COLOR_BLACK, COLOR_WHITE);
        
        // 行间分隔线
        if (r < g->row - 1) {
            int lineY = cellY + 2;
            cct_showstr(startX + 2, lineY, "╠", COLOR_BLACK, COLOR_WHITE);
            for (int c = 0; c < g->col; c++) {
                cct_showstr(startX + 4 + c * CELL_WIDTH, lineY, "════", COLOR_BLACK, COLOR_WHITE);
                if (c < g->col - 1) {
                    cct_showstr(startX + 4 + c * CELL_WIDTH + 4, lineY, "╬═", COLOR_BLACK, COLOR_WHITE);
                }
            }
            cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, lineY, "╣", COLOR_BLACK, COLOR_WHITE);
        }
    }
    
    // 底部边框
    int bottomY = gridStartY + 1 + g->row * CELL_HEIGHT - 1;
    cct_showstr(startX + 2, bottomY, "╚", COLOR_BLACK, COLOR_WHITE);
    for (int c = 0; c < g->col; c++) {
        cct_showstr(startX + 4 + c * CELL_WIDTH, bottomY, "════", COLOR_BLACK, COLOR_WHITE);
        if (c < g->col - 1) {
            cct_showstr(startX + 4 + c * CELL_WIDTH + 4, bottomY, "╩═", COLOR_BLACK, COLOR_WHITE);
        }
    }
    cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, bottomY, "╝", COLOR_BLACK, COLOR_WHITE);
    
    // 提示信息
    int msgY = OFFSET_Y + 4 + g->row * CELL_HEIGHT;
    cct_showstr(OFFSET_X, msgY, "按回车键继续...", COLOR_BLACK, COLOR_WHITE);
}

static void DrawCellContent(Game* g, int r, int c, bool highlight)
{
    int screenX = OFFSET_X + 4 + c * CELL_WIDTH;
    int screenY = OFFSET_Y + 2 + r * CELL_HEIGHT;
    
    int bgColor = COLOR_BLACK;
    int fgColor = COLOR_WHITE;
    char ch = ' ';
    
    if (g->mask[r][c] == 0) {
        bgColor = highlight ? COLOR_HCYAN : COLOR_YELLOW;
        fgColor = COLOR_BLACK;
        ch = ' ';
    }
    else if (g->mask[r][c] == 1) {
        if (g->board[r][c] == -1) {
            bgColor = COLOR_RED;
            fgColor = COLOR_HWHITE;
            ch = '*';
        }
        else if (g->board[r][c] == 0) {
            bgColor = highlight ? COLOR_HBLACK : COLOR_BLACK;
            fgColor = COLOR_BLACK;
            ch = ' ';
        }
        else {
            bgColor = highlight ? COLOR_HBLACK : COLOR_BLACK;
            fgColor = GetNumberColor(g->board[r][c]);
            ch = '0' + g->board[r][c];
        }
    }
    else if (g->mask[r][c] == 2) {
        bgColor = highlight ? COLOR_HCYAN : COLOR_YELLOW;
        fgColor = COLOR_RED;
        ch = 'F';
    }
    else if (g->mask[r][c] == 3) {
        bgColor = highlight ? COLOR_HCYAN : COLOR_YELLOW;
        fgColor = COLOR_HBLUE;
        ch = '?';
    }
    
    for (int dy = 0; dy < 2; dy++) {
        cct_showstr(screenX, screenY + dy, "    ", bgColor, fgColor);
    }
    cct_showch(screenX + 2, screenY, ch, bgColor, fgColor);
}

void DrawCell(Game* g, int r, int c)
{
    DrawCellContent(g, r, c, false);
}

void DrawCellHighlight(Game* g, int r, int c, bool highlight)
{
    DrawCellContent(g, r, c, highlight);
}

void DrawStatusBar(Game* g)
{
    int elapsed = 0;
    if (g->startTime > 0) {
        elapsed = (int)time(NULL) - g->startTime;
    }
    
    cct_gotoxy(OFFSET_X, 0);
    cct_setcolor(COLOR_BLACK, COLOR_HYELLOW);
    cout << "当前时间: " << elapsed << "秒，ESC退出，空格显示时间";
    
    cct_gotoxy(OFFSET_X, 1);
    cct_setcolor(COLOR_BLACK, COLOR_HCYAN);
    cout << "剩余雷数: " << g->remainingMines << "  ";
    
    if (g->state == WIN) {
        cct_setcolor(COLOR_BLACK, COLOR_HGREEN);
        cout << "游戏胜利！";
    }
    else if (g->state == LOSE) {
        cct_setcolor(COLOR_BLACK, COLOR_HRED);
        cout << "游戏失败！";
    }
    
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
}

void DrawBoard(Game* g)
{
    int consoleWidth = OFFSET_X + 6 + g->col * CELL_WIDTH + 10;
    int consoleHeight = OFFSET_Y + 4 + g->row * CELL_HEIGHT + 5;
    cct_setconsoleborder(consoleWidth, consoleHeight);
    
    cct_cls();
    cct_setcursor(CCT_CURSOR_INVISIBLE);
    
    DrawStatusBar(g);
    
    int startX = OFFSET_X;
    int startY = OFFSET_Y;
    
    cct_gotoxy(startX + 4, startY);
    cct_setcolor(COLOR_BLACK, COLOR_HCYAN);
    for (int c = 0; c < g->col; c++) {
        char colLabel = 'a' + c;
        cout << colLabel << "     ";
    }
    
    int gridStartY = startY + 1;
    
    cct_gotoxy(startX, gridStartY);
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cct_showstr(startX, gridStartY, "  ╔", COLOR_BLACK, COLOR_WHITE);
    for (int c = 0; c < g->col; c++) {
        cct_showstr(startX + 4 + c * CELL_WIDTH, gridStartY, "════", COLOR_BLACK, COLOR_WHITE);
        if (c < g->col - 1) {
            cct_showstr(startX + 4 + c * CELL_WIDTH + 4, gridStartY, "╦═", COLOR_BLACK, COLOR_WHITE);
        }
    }
    cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, gridStartY, "╗", COLOR_BLACK, COLOR_WHITE);
    
    for (int r = 0; r < g->row; r++) {
        int cellY = gridStartY + 1 + r * CELL_HEIGHT;
        
        cct_showch(startX, cellY, 'A' + r, COLOR_BLACK, COLOR_HCYAN);
        cct_showstr(startX + 2, cellY, "║", COLOR_BLACK, COLOR_WHITE);
        cct_showstr(startX + 2, cellY + 1, "║", COLOR_BLACK, COLOR_WHITE);
        
        for (int c = 0; c < g->col; c++) {
            DrawCell(g, r, c);
            if (c < g->col - 1) {
                cct_showstr(startX + 4 + c * CELL_WIDTH + 4, cellY, "║", COLOR_BLACK, COLOR_WHITE);
                cct_showstr(startX + 4 + c * CELL_WIDTH + 4, cellY + 1, "║", COLOR_BLACK, COLOR_WHITE);
            }
        }
        
        cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, cellY, "║", COLOR_BLACK, COLOR_WHITE);
        cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, cellY + 1, "║", COLOR_BLACK, COLOR_WHITE);
        
        if (r < g->row - 1) {
            int lineY = cellY + 2;
            cct_showstr(startX + 2, lineY, "╠", COLOR_BLACK, COLOR_WHITE);
            for (int c = 0; c < g->col; c++) {
                cct_showstr(startX + 4 + c * CELL_WIDTH, lineY, "════", COLOR_BLACK, COLOR_WHITE);
                if (c < g->col - 1) {
                    cct_showstr(startX + 4 + c * CELL_WIDTH + 4, lineY, "╬═", COLOR_BLACK, COLOR_WHITE);
                }
            }
            cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, lineY, "╣", COLOR_BLACK, COLOR_WHITE);
        }
    }
    
    int bottomY = gridStartY + 1 + g->row * CELL_HEIGHT - 1;
    cct_showstr(startX + 2, bottomY, "╚", COLOR_BLACK, COLOR_WHITE);
    for (int c = 0; c < g->col; c++) {
        cct_showstr(startX + 4 + c * CELL_WIDTH, bottomY, "════", COLOR_BLACK, COLOR_WHITE);
        if (c < g->col - 1) {
            cct_showstr(startX + 4 + c * CELL_WIDTH + 4, bottomY, "╩═", COLOR_BLACK, COLOR_WHITE);
        }
    }
    cct_showstr(startX + 4 + g->col * CELL_WIDTH - 2, bottomY, "╝", COLOR_BLACK, COLOR_WHITE);
}

bool GetBoardPos(Game* g, int screenX, int screenY, int* outRow, int* outCol)
{
    int gridStartX = OFFSET_X + 4;
    int gridStartY = OFFSET_Y + 2;
    
    int relX = screenX - gridStartX;
    int relY = screenY - gridStartY;
    
    if (relX < 0 || relY < 0) {
        return false;
    }
    
    int col = relX / CELL_WIDTH;
    int row = relY / CELL_HEIGHT;
    
    if (row < 0 || row >= g->row || col < 0 || col >= g->col) {
        return false;
    }
    
    int cellOffsetX = relX % CELL_WIDTH;
    int cellOffsetY = relY % CELL_HEIGHT;
    
    if (cellOffsetX >= 4 || cellOffsetY >= 2) {
        return false;
    }
    
    *outRow = row;
    *outCol = col;
    return true;
}

void OnKeyBoard(Game* g, int key)
{
    switch (key) {
        case KB_ARROW_UP:
            if (g->cursorY > 0) g->cursorY--;
            break;
        case KB_ARROW_DOWN:
            if (g->cursorY < g->row - 1) g->cursorY++;
            break;
        case KB_ARROW_LEFT:
            if (g->cursorX > 0) g->cursorX--;
            break;
        case KB_ARROW_RIGHT:
            if (g->cursorX < g->col - 1) g->cursorX++;
            break;
    }
}


void GraphicGameLoop(Game* g)
{
    InitGame(g, g->row, g->col, g->mineNum);
    
    int consoleWidth = OFFSET_X + 6 + g->col * CELL_WIDTH + 10;
    int consoleHeight = OFFSET_Y + 4 + g->row * CELL_HEIGHT + 5;
    cct_setconsoleborder(consoleWidth, consoleHeight);
    
    cct_enable_mouse();
    cct_setcursor(CCT_CURSOR_INVISIBLE);
    
    DrawBoard(g);
    
    int mx, my, mAction;
    int keycode1, keycode2;
    int lastUpdateTime = 0;
    int lastHoverRow = -1;
    int lastHoverCol = -1;
    
    while (g->state == PLAYING) {
        int eventType = cct_read_keyboard_and_mouse(mx, my, mAction, keycode1, keycode2);
        
        if (eventType == CCT_KEYBOARD_EVENT) {
            if (keycode1 == 27) {
                break;
            }
            
            if (keycode1 == 0 || keycode1 == 0xE0) {
                int oldY = g->cursorY;
                int oldX = g->cursorX;
                OnKeyBoard(g, keycode2);
                
                if (oldY != g->cursorY || oldX != g->cursorX) {
                    DrawCellHighlight(g, oldY, oldX, false);
                    DrawCellHighlight(g, g->cursorY, g->cursorX, true);
                }
            }
            else if (keycode1 == ' ') {
                DrawStatusBar(g);
                int msgY = OFFSET_Y + 4 + g->row * CELL_HEIGHT;
                cct_showstr(OFFSET_X, msgY, "                                        ", COLOR_BLACK, COLOR_WHITE);
                if (g->startTime > 0) {
                    int elapsed = (int)time(NULL) - g->startTime;
                    cct_gotoxy(OFFSET_X, msgY);
                    cct_setcolor(COLOR_BLACK, COLOR_HCYAN);
                    cout << "当前用时: " << elapsed << " 秒";
                    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                }
                else {
                    cct_showstr(OFFSET_X, msgY, "游戏尚未开始", COLOR_BLACK, COLOR_HYELLOW);
                }
            }
            else if (keycode1 == 'f' || keycode1 == 'F') {
                ToggleFlag(g, g->cursorY, g->cursorX);
                DrawCellHighlight(g, g->cursorY, g->cursorX, true);
                DrawStatusBar(g);
            }
        }
        else if (eventType == CCT_MOUSE_EVENT) {
            int row, col;
            
            if (mAction == MOUSE_ONLY_MOVED) {
                if (GetBoardPos(g, mx, my, &row, &col)) {
                    if (row != lastHoverRow || col != lastHoverCol) {
                        if (lastHoverRow >= 0 && lastHoverCol >= 0) {
                            DrawCell(g, lastHoverRow, lastHoverCol);
                        }
                        DrawCellHighlight(g, row, col, true);
                        lastHoverRow = row;
                        lastHoverCol = col;
                    }
                }
                else {
                    if (lastHoverRow >= 0 && lastHoverCol >= 0) {
                        DrawCell(g, lastHoverRow, lastHoverCol);
                        lastHoverRow = -1;
                        lastHoverCol = -1;
                    }
                }
            }
            else if (mAction == MOUSE_LEFT_BUTTON_CLICK) {
                if (GetBoardPos(g, mx, my, &row, &col)) {
                    if (g->isFirstClick) {
                        g->startTime = (int)time(NULL);
                    }
                    
                    Click(g, row, col);
                    
                    for (int i = 0; i < g->row; i++) {
                        for (int j = 0; j < g->col; j++) {
                            DrawCell(g, i, j);
                        }
                    }
                    DrawCellHighlight(g, row, col, true);
                    lastHoverRow = row;
                    lastHoverCol = col;
                    DrawStatusBar(g);
                    
                    if (CheckWin(g)) {
                        g->state = WIN;
                        DrawStatusBar(g);
                    }
                }
            }
            else if (mAction == MOUSE_RIGHT_BUTTON_CLICK) {
                if (GetBoardPos(g, mx, my, &row, &col)) {
                    ToggleFlag(g, row, col);
                    DrawCellHighlight(g, row, col, true);
                    DrawStatusBar(g);
                }
            }
        }
        
        int currentTime = (int)time(NULL);
        if (g->startTime > 0 && currentTime != lastUpdateTime) {
            lastUpdateTime = currentTime;
            DrawStatusBar(g);
        }
    }
    
    if (g->state == WIN || g->state == LOSE) {
        if (g->state == LOSE) {
            for (int i = 0; i < g->row; i++) {
                for (int j = 0; j < g->col; j++) {
                    if (g->board[i][j] == -1) {
                        g->mask[i][j] = 1;
                        DrawCell(g, i, j);
                    }
                }
            }
        }
        DrawStatusBar(g);
        
        int msgY = OFFSET_Y + 4 + g->row * CELL_HEIGHT;
        cct_showstr(OFFSET_X, msgY, "按任意键继续...", COLOR_BLACK, COLOR_HYELLOW);
        
        while (true) {
            int eventType = cct_read_keyboard_and_mouse(mx, my, mAction, keycode1, keycode2);
            if (eventType == CCT_KEYBOARD_EVENT) {
                break;
            }
            if (eventType == CCT_MOUSE_EVENT && mAction == MOUSE_LEFT_BUTTON_CLICK) {
                break;
            }
        }
    }
    
    cct_disable_mouse();
    cct_setcursor(CCT_CURSOR_VISIBLE_NORMAL);
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cct_cls();
}


void GraphicGameLoopFull(Game* g)
{
    InitGame(g, g->row, g->col, g->mineNum);
    
    int consoleWidth = OFFSET_X + 6 + g->col * CELL_WIDTH + 10;
    int consoleHeight = OFFSET_Y + 4 + g->row * CELL_HEIGHT + 5;
    cct_setconsoleborder(consoleWidth, consoleHeight);
    
    cct_enable_mouse();
    cct_setcursor(CCT_CURSOR_INVISIBLE);
    
    DrawBoard(g);
    
    int mx, my, mAction;
    int keycode1, keycode2;
    int lastUpdateTime = 0;
    int lastHoverRow = -1;
    int lastHoverCol = -1;
    
    while (g->state == PLAYING) {
        int eventType = cct_read_keyboard_and_mouse(mx, my, mAction, keycode1, keycode2);
        
        if (eventType == CCT_KEYBOARD_EVENT) {
            if (keycode1 == 27) {
                break;
            }
            
            if (keycode1 == ' ') {
                DrawStatusBar(g);
                int msgY = OFFSET_Y + 4 + g->row * CELL_HEIGHT;
                cct_showstr(OFFSET_X, msgY, "                                        ", COLOR_BLACK, COLOR_WHITE);
                if (g->startTime > 0) {
                    int elapsed = (int)time(NULL) - g->startTime;
                    cct_gotoxy(OFFSET_X, msgY);
                    cct_setcolor(COLOR_BLACK, COLOR_HCYAN);
                    cout << "当前用时: " << elapsed << " 秒";
                    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
                }
                else {
                    cct_showstr(OFFSET_X, msgY, "游戏尚未开始", COLOR_BLACK, COLOR_HYELLOW);
                }
            }
            else if (keycode1 == 0 || keycode1 == 0xE0) {
                int oldY = g->cursorY;
                int oldX = g->cursorX;
                OnKeyBoard(g, keycode2);
                
                if (oldY != g->cursorY || oldX != g->cursorX) {
                    DrawCellHighlight(g, oldY, oldX, false);
                    DrawCellHighlight(g, g->cursorY, g->cursorX, true);
                }
            }
            else if (keycode1 == 'f' || keycode1 == 'F') {
                ToggleFlag(g, g->cursorY, g->cursorX);
                DrawCellHighlight(g, g->cursorY, g->cursorX, true);
                DrawStatusBar(g);
            }
        }
        else if (eventType == CCT_MOUSE_EVENT) {
            int row, col;
            
            if (mAction == MOUSE_ONLY_MOVED) {
                if (GetBoardPos(g, mx, my, &row, &col)) {
                    if (row != lastHoverRow || col != lastHoverCol) {
                        if (lastHoverRow >= 0 && lastHoverCol >= 0) {
                            DrawCell(g, lastHoverRow, lastHoverCol);
                        }
                        DrawCellHighlight(g, row, col, true);
                        lastHoverRow = row;
                        lastHoverCol = col;
                    }
                }
                else {
                    if (lastHoverRow >= 0 && lastHoverCol >= 0) {
                        DrawCell(g, lastHoverRow, lastHoverCol);
                        lastHoverRow = -1;
                        lastHoverCol = -1;
                    }
                }
            }
            else if (mAction == MOUSE_LEFT_BUTTON_CLICK) {
                if (GetBoardPos(g, mx, my, &row, &col)) {
                    if (g->isFirstClick) {
                        g->startTime = (int)time(NULL);
                    }
                    
                    Click(g, row, col);
                    
                    for (int i = 0; i < g->row; i++) {
                        for (int j = 0; j < g->col; j++) {
                            DrawCell(g, i, j);
                        }
                    }
                    DrawCellHighlight(g, row, col, true);
                    lastHoverRow = row;
                    lastHoverCol = col;
                    DrawStatusBar(g);
                    
                    if (CheckWin(g)) {
                        g->state = WIN;
                        DrawStatusBar(g);
                    }
                }
            }
            else if (mAction == MOUSE_RIGHT_BUTTON_CLICK) {
                if (GetBoardPos(g, mx, my, &row, &col)) {
                    ToggleFlag(g, row, col);
                    DrawCellHighlight(g, row, col, true);
                    DrawStatusBar(g);
                }
            }
        }
        
        int currentTime = (int)time(NULL);
        if (g->startTime > 0 && currentTime != lastUpdateTime) {
            lastUpdateTime = currentTime;
            DrawStatusBar(g);
        }
    }
    
    if (g->state == WIN || g->state == LOSE) {
        if (g->state == LOSE) {
            for (int i = 0; i < g->row; i++) {
                for (int j = 0; j < g->col; j++) {
                    if (g->board[i][j] == -1) {
                        g->mask[i][j] = 1;
                        DrawCell(g, i, j);
                    }
                }
            }
        }
        DrawStatusBar(g);
        
        int msgY = OFFSET_Y + 4 + g->row * CELL_HEIGHT;
        if (g->startTime > 0) {
            int elapsed = (int)time(NULL) - g->startTime;
            cct_gotoxy(OFFSET_X, msgY);
            cct_setcolor(COLOR_BLACK, COLOR_HCYAN);
            cout << "最终用时: " << elapsed << "秒";
        }
        
        int msgY2 = msgY + 1;
        cct_showstr(OFFSET_X, msgY2, "按任意键继续...", COLOR_BLACK, COLOR_HYELLOW);
        
        while (true) {
            int eventType = cct_read_keyboard_and_mouse(mx, my, mAction, keycode1, keycode2);
            if (eventType == CCT_KEYBOARD_EVENT) {
                break;
            }
            if (eventType == CCT_MOUSE_EVENT && mAction == MOUSE_LEFT_BUTTON_CLICK) {
                break;
            }
        }
    }
    
    cct_disable_mouse();
    cct_setcursor(CCT_CURSOR_VISIBLE_NORMAL);
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cct_cls();
}


void TestMousePosition(Game* g)
{
    InitGame(g, g->row, g->col, g->mineNum);
    GenerateMinesSafe(g, 0, 0);
    g->isFirstClick = false;
    
    for (int i = 0; i < g->row; i++) {
        for (int j = 0; j < g->col; j++) {
            g->mask[i][j] = 1;
        }
    }
    
    int consoleWidth = OFFSET_X + 6 + g->col * CELL_WIDTH + 10;
    int consoleHeight = OFFSET_Y + 4 + g->row * CELL_HEIGHT + 5;
    cct_setconsoleborder(consoleWidth, consoleHeight);
    
    cct_enable_mouse();
    cct_setcursor(CCT_CURSOR_INVISIBLE);
    
    DrawBoard(g);
    
    int infoY = OFFSET_Y + 4 + g->row * CELL_HEIGHT;
    cct_showstr(OFFSET_X, infoY, "移动鼠标，左键单击退出", COLOR_BLACK, COLOR_HYELLOW);
    
    int mx, my, mAction;
    int keycode1, keycode2;
    int lastRow = -1;
    int lastCol = -1;
    
    while (true) {
        int eventType = cct_read_keyboard_and_mouse(mx, my, mAction, keycode1, keycode2);
        
        if (eventType == CCT_MOUSE_EVENT) {
            if (mAction == MOUSE_LEFT_BUTTON_CLICK) {
                break;
            }
            
            if (mAction == MOUSE_ONLY_MOVED) {
                int row, col;
                int posY = infoY + 1;
                
                cct_showstr(OFFSET_X, posY, "                              ", COLOR_BLACK, COLOR_WHITE);
                
                if (GetBoardPos(g, mx, my, &row, &col)) {
                    if (lastRow >= 0 && lastCol >= 0) {
                        DrawCell(g, lastRow, lastCol);
                    }
                    DrawCellHighlight(g, row, col, true);
                    lastRow = row;
                    lastCol = col;
                    
                    cct_gotoxy(OFFSET_X, posY);
                    cct_setcolor(COLOR_BLACK, COLOR_HGREEN);
                    cout << "行: " << (char)('A' + row) << "  列: " << (char)('a' + col);
                }
                else {
                    if (lastRow >= 0 && lastCol >= 0) {
                        DrawCell(g, lastRow, lastCol);
                        lastRow = -1;
                        lastCol = -1;
                    }
                    cct_showstr(OFFSET_X, posY, "无效位置", COLOR_BLACK, COLOR_HRED);
                }
            }
        }
    }
    
    cct_disable_mouse();
    cct_setcursor(CCT_CURSOR_VISIBLE_NORMAL);
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cct_cls();
}

void MouseSelectInitial(Game* g)
{
    InitGame(g, g->row, g->col, g->mineNum);
    
    int consoleWidth = OFFSET_X + 6 + g->col * CELL_WIDTH + 10;
    int consoleHeight = OFFSET_Y + 4 + g->row * CELL_HEIGHT + 5;
    cct_setconsoleborder(consoleWidth, consoleHeight);
    
    cct_enable_mouse();
    cct_setcursor(CCT_CURSOR_INVISIBLE);
    
    DrawBoard(g);
    
    int infoY = OFFSET_Y + 4 + g->row * CELL_HEIGHT;
    cct_showstr(OFFSET_X, infoY, "点击选择初始位置", COLOR_BLACK, COLOR_HYELLOW);
    
    int mx, my, mAction;
    int keycode1, keycode2;
    int lastRow = -1;
    int lastCol = -1;
    bool selected = false;
    
    while (!selected) {
        int eventType = cct_read_keyboard_and_mouse(mx, my, mAction, keycode1, keycode2);
        
        if (eventType == CCT_KEYBOARD_EVENT) {
            if (keycode1 == 27) {
                break;
            }
        }
        else if (eventType == CCT_MOUSE_EVENT) {
            int row, col;
            
            if (mAction == MOUSE_ONLY_MOVED) {
                if (GetBoardPos(g, mx, my, &row, &col)) {
                    if (row != lastRow || col != lastCol) {
                        if (lastRow >= 0 && lastCol >= 0) {
                            DrawCell(g, lastRow, lastCol);
                        }
                        DrawCellHighlight(g, row, col, true);
                        lastRow = row;
                        lastCol = col;
                    }
                }
                else {
                    if (lastRow >= 0 && lastCol >= 0) {
                        DrawCell(g, lastRow, lastCol);
                        lastRow = -1;
                        lastCol = -1;
                    }
                }
            }
            else if (mAction == MOUSE_LEFT_BUTTON_CLICK) {
                if (GetBoardPos(g, mx, my, &row, &col)) {
                    Click(g, row, col);
                    selected = true;
                    
                    for (int i = 0; i < g->row; i++) {
                        for (int j = 0; j < g->col; j++) {
                            DrawCell(g, i, j);
                        }
                    }
                    DrawCellHighlight(g, row, col, true);
                    
                    cct_showstr(OFFSET_X, infoY, "初始区域已打开！按任意键继续...", COLOR_BLACK, COLOR_HGREEN);
                }
            }
        }
    }
    
    if (selected) {
        while (true) {
            int eventType = cct_read_keyboard_and_mouse(mx, my, mAction, keycode1, keycode2);
            if (eventType == CCT_KEYBOARD_EVENT) {
                break;
            }
            if (eventType == CCT_MOUSE_EVENT && mAction == MOUSE_LEFT_BUTTON_CLICK) {
                break;
            }
        }
    }
    
    cct_disable_mouse();
    cct_setcursor(CCT_CURSOR_VISIBLE_NORMAL);
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cct_cls();
}
