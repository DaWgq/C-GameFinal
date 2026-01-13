/*
 * mine_sweeper_menu.cpp
 */

#include <iostream>
#include <ctime>
#include "mine_sweeper.h"
#include "cmd_console_tools.h"

using namespace std;

static bool ParseCoordinate(const char* input, int idx, int maxRow, int maxCol, int* outRow, int* outCol)
{
    char rowChar = input[idx];
    if (rowChar == '\0') {
        return false;
    }
    
    // 严格区分大小写，行号必须大写
    if (rowChar < 'A' || rowChar > 'Z') {
        return false;
    }
    
    int r = rowChar - 'A';
    if (r >= maxRow) {
        return false;
    }
    
    idx++;
    if (input[idx] == '\0') {
        return false;
    }
    
    int colNum = 0;
    // 列标：1-9 数字，或 a-u 小写字母
    if (input[idx] >= '1' && input[idx] <= '9') {
        colNum = input[idx] - '0';
        idx++;
    }
    else if (input[idx] >= 'a' && input[idx] <= 'u') {
        colNum = 10 + (input[idx] - 'a');
        idx++;
    }
    else {
        return false;
    }
    
    if (colNum == 0 || colNum > maxCol) {
        return false;
    }
    
    *outRow = r;
    *outCol = colNum - 1;
    return true;
}

static bool SelectDifficulty(Game* g)
{
    cct_cls();
    while (true) {
        cout << "请输入扫雷游戏的等级（数字），初级\\中级\\高级 (1\\2\\3) ";
        
        int mx, my, mAction, keycode1, keycode2;
        while (true) {
            int eventType = cct_read_keyboard_and_mouse(mx, my, mAction, keycode1, keycode2);
            if (eventType == CCT_KEYBOARD_EVENT && keycode1 != 0 && keycode1 != 0xE0) {
                break;
            }
        }
        cout << (char)keycode1 << endl;
        
        switch (keycode1) {
            case '1':
                InitGame(g, 9, 9, 10);
                return true;
            case '2':
                InitGame(g, 16, 16, 40);
                return true;
            case '3':
                InitGame(g, 16, 30, 99);
                return true;
            default:
                cct_cls();
                cout << "无效选择，请重新输入！" << endl;
                break;
        }
    }
}

// 基础版文本游戏（功能3）- 只有坐标输入和Q退出
static void PlayTextGameBasic(Game* g)
{
    InitGame(g, g->row, g->col, g->mineNum);
    
    while (g->state == PLAYING) {
        cout << endl;
        PrintBoard(g);
        
        cout << endl;
        cout << "输入坐标(如A1), Q退出: ";
        
        char input[16];
        cin >> input;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "输入无效！" << endl;
            continue;
        }
        
        if (input[0] == 'Q' || input[0] == 'q') {
            cout << "返回主菜单。" << endl;
            break;
        }
        
        int r, c;
        if (!ParseCoordinate(input, 0, g->row, g->col, &r, &c)) {
            cout << "坐标无效！格式如 A1, B5。" << endl;
            continue;
        }
        
        Click(g, r, c);
        
        if (g->state == LOSE) {
            cout << endl;
            cout << "游戏结束！你踩到雷了！" << endl;
            PrintBoard(g);
            break;
        }
        
        if (CheckWin(g)) {
            g->state = WIN;
            cout << endl;
            cout << "恭喜你！游戏胜利！" << endl;
            PrintBoard(g);
            break;
        }
    }
}

// 完整版文本游戏（功能4）- 包含标记、时间等功能
void PlayTextGame(Game* g)
{
    InitGame(g, g->row, g->col, g->mineNum);
    
    while (g->state == PLAYING) {
        cout << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << "剩余雷数: " << g->remainingMines;
        if (g->startTime > 0) {
            int elapsed = (int)time(NULL) - g->startTime;
            cout << "  用时: " << elapsed << "秒";
        }
        cout << endl;
        cout << "------------------------------------------------------------" << endl;
        PrintBoard(g);
        
        cout << endl;
        cout << "输入: 坐标(A1), @A1(标雷), #A1(取消), &(时间), Q(退出): ";
        
        char input[16];
        cin >> input;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "输入无效！" << endl;
            continue;
        }
        
        if (input[0] == 'Q' || input[0] == 'q') {
            cout << "返回主菜单。" << endl;
            break;
        }
        
        if (input[0] == '&') {
            if (g->startTime > 0) {
                int elapsed = (int)time(NULL) - g->startTime;
                cout << "已用时间: " << elapsed << " 秒" << endl;
            } else {
                cout << "游戏尚未开始。" << endl;
            }
            continue;
        }
        
        if (input[0] == '@') {
            int r, c;
            if (!ParseCoordinate(input, 1, g->row, g->col, &r, &c)) {
                cout << "坐标无效！" << endl;
                continue;
            }
            
            if (g->mask[r][c] == 1) {
                cout << "该格子已打开！" << endl;
                continue;
            }
            
            if (g->mask[r][c] == 2) {
                cout << "该格子已标记！" << endl;
                continue;
            }
            
            g->mask[r][c] = 2;
            g->remainingMines--;
            cout << "已标记 " << (char)('A' + r) << (c + 1) << endl;
            continue;
        }
        
        if (input[0] == '#') {
            int r, c;
            if (!ParseCoordinate(input, 1, g->row, g->col, &r, &c)) {
                cout << "坐标无效！" << endl;
                continue;
            }
            
            if (g->mask[r][c] == 1) {
                cout << "该格子已打开！" << endl;
                continue;
            }
            
            if (g->mask[r][c] == 0) {
                cout << "该格子未标记！" << endl;
                continue;
            }
            
            if (g->mask[r][c] == 2) {
                g->remainingMines++;
            }
            g->mask[r][c] = 0;
            cout << "已取消标记 " << (char)('A' + r) << (c + 1) << endl;
            continue;
        }
        
        int r, c;
        if (!ParseCoordinate(input, 0, g->row, g->col, &r, &c)) {
            cout << "坐标无效！格式如 A1, B5。" << endl;
            continue;
        }
        
        if (g->isFirstClick) {
            g->startTime = (int)time(NULL);
        }
        
        Click(g, r, c);
        
        if (g->state == LOSE) {
            cout << endl;
            cout << "============================================================" << endl;
            cout << "游戏结束！你踩到雷了！" << endl;
            cout << "============================================================" << endl;
            PrintBoard(g);
            if (g->startTime > 0) {
                int elapsed = (int)time(NULL) - g->startTime;
                cout << "用时: " << elapsed << " 秒" << endl;
            }
            break;
        }
        
        if (CheckWin(g)) {
            g->state = WIN;
            cout << endl;
            cout << "============================================================" << endl;
            cout << "恭喜你！游戏胜利！" << endl;
            cout << "============================================================" << endl;
            PrintBoard(g);
            if (g->startTime > 0) {
                int elapsed = (int)time(NULL) - g->startTime;
                cout << "用时: " << elapsed << " 秒" << endl;
            }
            break;
        }
    }
}

void MainMenu(Game* g)
{
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cct_cls();
    
    cout << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << "1. 选择难度并显示内部数组" << endl;
    cout << "2. 输入初始位置并显示被打开的初始区域" << endl;
    cout << "3. 内部数组基础版" << endl;
    cout << "4. 内部数组完整版（标记、运行时间）" << endl;
    cout << "5. 画出框架，显示内部数据" << endl;
    cout << "6. 检测鼠标位置和合法性，以及左键点击" << endl;
    cout << "7. 鼠标点击一次，显示打开区域" << endl;
    cout << "8. 允许连续游戏，支持右键标记，判断游戏结束" << endl;
    cout << "9. 完整游戏，标明雷数，空格、结束显示时间" << endl;
    cout << "0. 退出游戏" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << "[请选择]: ";
    
    int mx, my, mAction, keycode1, keycode2;
    while (true) {
        int eventType = cct_read_keyboard_and_mouse(mx, my, mAction, keycode1, keycode2);
        if (eventType == CCT_KEYBOARD_EVENT && keycode1 != 0 && keycode1 != 0xE0) {
            break;
        }
    }
    cout << (char)keycode1 << endl;
    
    switch (keycode1) {
        case '1': {
            if (SelectDifficulty(g)) {
                cct_cls();
                GenerateMinesSafe(g, 0, 0);
                g->isFirstClick = false;
                cout << "内部数组:" << endl;
                PrintBoardDebug(g);
                cout << endl;
                to_be_continued("");
                g->row = 0;
                g->col = 0;
            }
            break;
        }
        
        case '2': {
            if (g->row == 0 || g->col == 0) {
                if (!SelectDifficulty(g)) {
                    break;
                }
            }
            
            cct_cls();
            InitGame(g, g->row, g->col, g->mineNum);
            
            cout << "当前遮盖状态:" << endl;
            PrintBoard(g);
            cout << endl;
            
            char input[16];
            cout << "请输入初始位置 (如 A1, B5): ";
            cin >> input;
            
            int r, c;
            if (!ParseCoordinate(input, 0, g->row, g->col, &r, &c)) {
                cout << "坐标无效！" << endl;
                to_be_continued("");
                g->row = 0;
                g->col = 0;
                break;
            }
            
            Click(g, r, c);
            
            cct_cls();
            cout << "被打开的初始区域:" << endl;
            PrintBoard(g);
            cout << endl;
            cout << "内部数组:" << endl;
            PrintBoardDebug(g);
            cout << endl;
            to_be_continued("");
            g->row = 0;
            g->col = 0;
            break;
        }
        
        case '3': {
            if (g->row == 0 || g->col == 0) {
                if (!SelectDifficulty(g)) {
                    break;
                }
            }
            cct_cls();
            PlayTextGameBasic(g);
            to_be_continued("");
            g->row = 0;
            g->col = 0;
            break;
        }
        
        case '4': {
            if (g->row == 0 || g->col == 0) {
                if (!SelectDifficulty(g)) {
                    break;
                }
            }
            cct_cls();
            PlayTextGame(g);
            to_be_continued("");
            g->row = 0;
            g->col = 0;
            break;
        }
        
        case '5': {
            if (g->row == 0 || g->col == 0) {
                if (!SelectDifficulty(g)) {
                    break;
                }
            }
            InitGame(g, g->row, g->col, g->mineNum);
            GenerateMinesSafe(g, 0, 0);
            g->isFirstClick = false;
            DrawBoardDebug(g);
            cin.ignore();
            cin.get();
            cct_setcursor(CCT_CURSOR_VISIBLE_NORMAL);
            cct_setcolor(COLOR_BLACK, COLOR_WHITE);
            cct_cls();
            g->row = 0;
            g->col = 0;
            break;
        }
        
        case '6': {
            if (g->row == 0 || g->col == 0) {
                if (!SelectDifficulty(g)) {
                    break;
                }
            }
            TestMousePosition(g);
            g->row = 0;
            g->col = 0;
            break;
        }
        
        case '7': {
            if (g->row == 0 || g->col == 0) {
                if (!SelectDifficulty(g)) {
                    break;
                }
            }
            MouseSelectInitial(g);
            g->row = 0;
            g->col = 0;
            break;
        }
        
        case '8': {
            if (g->row == 0 || g->col == 0) {
                if (!SelectDifficulty(g)) {
                    break;
                }
            }
            GraphicGameLoop(g);
            g->row = 0;
            g->col = 0;
            break;
        }
        
        case '9': {
            if (g->row == 0 || g->col == 0) {
                if (!SelectDifficulty(g)) {
                    break;
                }
            }
            GraphicGameLoopFull(g);
            g->row = 0;
            g->col = 0;
            break;
        }
        
        case '0': {
            g->state = QUIT;
            cct_cls();
            cout << "感谢游玩，再见！" << endl;
            break;
        }
        
        default: {
            break;
        }
    }
}
