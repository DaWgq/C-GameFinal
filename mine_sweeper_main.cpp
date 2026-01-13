/*
 * mine_sweeper_main.cpp
 */

#include <iostream>
#include <ctime>
#include "cmd_console_tools.h"
#include "mine_sweeper.h"

using namespace std;

int main()
{
   
    cct_showstr(10, 2, "请输出雪花的大小", COLOR_BLACK, COLOR_WHITE, 2);
    cout << endl << endl;
    cct_showstr(10, 4, "╔═══汉诺塔═══╗", COLOR_BLACK, COLOR_WHITE, 1);
    cct_showstr(10, 5, "╔═══汉诺塔 ═══╗", COLOR_WHITE, COLOR_BLACK, 1);
    cct_showstr(10, 6, "╔═══H汉诺塔 ═══╗", COLOR_RED, COLOR_HYELLOW, 1);
    cct_showstr(10, 8,  "**╔═╦═╗中", COLOR_CYAN, COLOR_YELLOW, 1);
    cct_showstr(10, 9,  "中║测║试║**", COLOR_HBLUE, COLOR_HPINK, 1);
    cct_showstr(10, 10, "**╠═╬═╣**", COLOR_YELLOW, COLOR_HGREEN, 1);
    cct_showstr(10, 11, "中║ab║12║中", COLOR_HPINK, COLOR_HCYAN, 1);
    cct_showstr(10, 12, "**╚═╩═╝中", COLOR_GREEN, COLOR_HBLUE, 1);
    
    cct_gotoxy(0, 14);
    /* 本函数位于 mine_sweeper_tools.cpp 中 */
    to_be_continued("请确认上面的输出没有乱码/字符相互重叠现象，如果有，说明cmd_console_tools.cpp不对");
    
    cct_setcolor(COLOR_BLACK, COLOR_WHITE);
    cct_cls();
    
    srand((unsigned int)time(NULL));
    
    Game game;
    game.state = QUIT;
    game.row = 0;
    game.col = 0;
    game.mineNum = 0;
    game.remainingMines = 0;
    game.startTime = 0;
    game.cursorX = 0;
    game.cursorY = 0;
    game.isFirstClick = true;
    
    while (true) {
        MainMenu(&game);
        if (game.state == QUIT) {
            break;
        }
    }
    
    return 0;
}
