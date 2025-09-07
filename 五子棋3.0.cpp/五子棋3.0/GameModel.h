#pragma once
#include <graphics.h>
#include <vector>

void drawPNG(IMAGE* picture, int  picture_x, int picture_y);

typedef enum {
    CHESS_WHITE = -1,
    CHESS_BLACK = 1
} chess_kind_t;

const int margin_x = 34;//图片尺寸
const int margin_y = 35;

const int BOARD_SIZE = 15;//棋盘尺寸
const float BLOCK_SIZE = 59;//格子的大小
const int OFFSET = BLOCK_SIZE * 0.3;//20鼠标点击的模糊距离上限

struct  ChessData {
    int chessMap[BOARD_SIZE][BOARD_SIZE];
    int scoreMap[BOARD_SIZE][BOARD_SIZE];
    bool playerFlag;
};

typedef struct point {
    int row;
    int col;
}point_t;

void initChessData(ChessData*); // 开始游戏

void updateMap(ChessData* data, int row, int col);

bool check_liulian(ChessData* game, int row, int col);
bool checkWin(ChessData* game, int row, int col);
bool check_sansan(ChessData* game, int row, int col);
bool check_sisi(ChessData* game, int row, int col);

void calculateScore(ChessData* data);

point AIgo(ChessData* data); // 机器执行下棋
