#ifndef MINE_SWEEPER_H
#define MINE_SWEEPER_H

const int MAX_ROW = 20;
const int MAX_COL = 40;
const int MAX_MINE_NUM = (MAX_ROW - 2) * (MAX_COL - 2);

enum Difficulty {
    EASY,
    NORMAL,
    HARD,
    CUSTOM
};

enum GameState {
    PLAYING,
    WIN,
    LOSE,
    QUIT
};

struct Game {
    int board[MAX_ROW][MAX_COL];
    int mask[MAX_ROW][MAX_COL];
    
    int row;
    int col;
    int mineNum;
    int remainingMines;
    int startTime;
    
    int cursorX;
    int cursorY;
    
    GameState state;
    bool isFirstClick;
};

// mine_sweeper_base.cpp
void InitGame(Game* g, int r, int c, int mines);
void GenerateMinesSafe(Game* g, int safeRow, int safeCol);
void PrintBoard(Game* g);
void PrintBoardDebug(Game* g);

// mine_sweeper_tools.cpp
int CountMines(Game* g, int r, int c);
void Expand(Game* g, int r, int c);
void Click(Game* g, int r, int c);
void ToggleFlag(Game* g, int r, int c);
bool CheckWin(Game* g);
void to_be_continued(const char* prompt);

// mine_sweeper_menu.cpp
void MainMenu(Game* g);
void PlayTextGame(Game* g);

// mine_sweeper_graph.cpp
void DrawBoard(Game* g);
void DrawBoardDebug(Game* g);
void DrawCell(Game* g, int r, int c);
void DrawCellHighlight(Game* g, int r, int c, bool highlight);
void DrawStatusBar(Game* g);
void OnKeyBoard(Game* g, int key);
bool GetBoardPos(Game* g, int screenX, int screenY, int* outRow, int* outCol);
void GraphicGameLoop(Game* g);
void GraphicGameLoopFull(Game* g);
void TestMousePosition(Game* g);
void MouseSelectInitial(Game* g);

#endif
