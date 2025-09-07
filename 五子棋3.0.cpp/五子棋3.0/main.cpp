#include <graphics.h>
#include "GameModel.h"
#include<iostream>
#include<fstream>
#include<string>
using namespace std;

string filename = "cudang.txt";

ChessData game;
int clickPosRow, clickPosCol;//存储点击的位置

IMAGE img1, img2, img3, img4;
IMAGE chessBlackImg;
IMAGE chessWhiteImg;

int x1 = 0, y = 0, x2 = x1 + 892, y2 = 0;

void initGame() {//初始化游戏模型
	initgraph(1200, 899);

	loadimage(&img1, "res/五子棋图片.jpg");
	loadimage(&img2, "res/主菜单.jpg");
	loadimage(&img3, "res/胜利.jpg");
	loadimage(&img4, "res/失败.jpg");
    loadimage(&chessBlackImg, "res/black.png", BLOCK_SIZE, BLOCK_SIZE, true);
	loadimage(&chessWhiteImg, "res/white.png", BLOCK_SIZE, BLOCK_SIZE, true);

    putimage(x1, y, &img1);
	putimage(x2, y2, &img2);

	initChessData(&game);
}

void chessDown(int row, int col, chess_kind_t kind) {
	int x = margin_x + col * BLOCK_SIZE - 0.5 * BLOCK_SIZE;
	int y = margin_y + row * BLOCK_SIZE - 0.5 * BLOCK_SIZE;

	if (kind == CHESS_WHITE) {
		drawPNG(&chessWhiteImg, x, y);
	}
	else {
		drawPNG(&chessBlackImg, x, y);
	}
}

void manGo() {
	chessDown(clickPosRow, clickPosCol, CHESS_BLACK);
	updateMap(&game, clickPosRow, clickPosCol);
}

void AI_GO() {
	point_t point = AIgo(&game);
	clickPosRow = point.row;
	clickPosCol = point.col;

	chessDown(clickPosRow, clickPosCol, CHESS_WHITE);
	updateMap(&game, clickPosRow, clickPosCol);
}

bool checkOver() {
	if (game.playerFlag == true)
	{
		if (checkWin(&game, clickPosRow, clickPosCol)) {
			putimage(x1, y, &img4);
			putimage(x2, y2, &img2);

			Sleep(1000);
			return true;
		}
	}
	else
	{
		if (check_liulian(&game, clickPosRow, clickPosCol))
		{
			putimage(x1, y, &img4);
			putimage(x2, y2, &img2);

			Sleep(1000);
			return true;
		}
		else if (checkWin(&game, clickPosRow, clickPosCol))
		{
			putimage(x1, y, &img3);
			putimage(x2, y2, &img2);

			Sleep(1000);
			return true;
		}
		else if (check_sansan(&game, clickPosRow, clickPosCol))
		{
			putimage(x1, y, &img4);
			putimage(x2, y2, &img2);

			Sleep(1000);
			return true;
		}
		else if (check_sisi(&game, clickPosRow, clickPosCol))
		{
			putimage(x1, y, &img4);
			putimage(x2, y2, &img2);

			Sleep(1000);
			return true;
		}
	}
	return false;
}

bool clickBoard(MOUSEMSG msg) {
	int x = msg.x;
	int y = msg.y;

	if (x > 892) return false;

	int col = (x - margin_x) / BLOCK_SIZE;
	int row = (y - margin_y) / BLOCK_SIZE;

	int leftTopPosX = margin_x + BLOCK_SIZE * col;
	int leftTopPosY = margin_y + BLOCK_SIZE * row;

	int len;
	int selectPos = false;

	do {
		//距离左上角的距离
		len = sqrt((x - leftTopPosX) * (x - leftTopPosX) + (y - leftTopPosY) * (y - leftTopPosY));
		if (len < OFFSET) {
			clickPosRow = row;
			clickPosCol = col;
			if (game.chessMap[clickPosRow][clickPosCol] == 0) {
				selectPos = true;
			}
			break;
		}

		//距离右上角的距离
		len = sqrt((x - leftTopPosX - BLOCK_SIZE) * (x - leftTopPosX - BLOCK_SIZE) + (y - leftTopPosY) * (y - leftTopPosY));
		if (len < OFFSET) {
			clickPosRow = row;
			clickPosCol = col + 1;
			if (game.chessMap[clickPosRow][clickPosCol] == 0) {
				selectPos = true;
			}
			break;
		}

		//距离左下角的距离
		len = sqrt((x - leftTopPosX) * (x - leftTopPosX) + (y - leftTopPosY - BLOCK_SIZE) * (y - leftTopPosY - BLOCK_SIZE));
		if (len < OFFSET) {
			clickPosRow = row + 1;
			clickPosCol = col;
			if (game.chessMap[clickPosRow][clickPosCol] == 0) {
				selectPos = true;
			}
			break;
		}

		//距离右下角的距离
		len = sqrt((x - leftTopPosX - BLOCK_SIZE) * (x - leftTopPosX - BLOCK_SIZE) + (y - leftTopPosY - BLOCK_SIZE) * (y - leftTopPosY - BLOCK_SIZE));
		if (len < OFFSET) {
			clickPosRow = row + 1;
			clickPosCol = col + 1;

			if (game.chessMap[clickPosRow][clickPosCol] == 0) {
				selectPos = true;
			}
			break;
		}
	} while (0);

	return selectPos;
}

void depositData() {
	ofstream outfile;
	outfile.open(filename, ios::out);
	if (!outfile) {
		cerr << "无法打开文件：" << filename << endl;
		return;
	}
	for (int row = 0; row < BOARD_SIZE; row++)
	{
		for (int col = 0; col < BOARD_SIZE; col++)
		{
			outfile << game.chessMap[row][col] << " ";
		}
		outfile << endl;
	}
	outfile.close();
}

void withdrawData() {
	ifstream infile(filename, ios::in);
	if (!infile) {
		cerr << "无法打开文件：" << filename << endl;
		return;
	}
	for (int i = 0; i < BOARD_SIZE; i++)
	{
		for (int j = 0; j < BOARD_SIZE; j++)
		{
			infile >> game.chessMap[i][j];
			chess_kind_t pre;
			if (game.chessMap[i][j] != 0)
			{
				if (game.chessMap[i][j] == 1)
				{
					pre = CHESS_BLACK;
					chessDown(i, j, pre);
				}
				else
				{
					pre = CHESS_WHITE;
					chessDown(i, j, pre);
				}
			}
		}
	}
	infile.close();
}

int main(void) {
	initGame();

	while (1) {
		MOUSEMSG msg = GetMouseMsg();
		if (msg.uMsg == WM_LBUTTONDOWN && clickBoard(msg)) {
			manGo();
			if (checkOver()) {
				initGame();
				continue;
			}

			AI_GO();
			if (checkOver()) {
				initGame();
				continue;
			}
		}
		else if (msg.uMsg == WM_LBUTTONDOWN && msg.x > 892) {
			int X = msg.x - 892;
			int Y = msg.y;

			if (69 < X && 109 < Y && X < 237 && Y < 153)
			{
				initGame();
				continue;
			}
			else if (71 < X && 345 < Y && X < 238 && Y < 389)
			{
				depositData();
				continue;
			}
			else if (71 < X && 581 < Y && X < 238 && Y < 626)
			{
				initGame();
				withdrawData();
				continue;
			}
			else if (240 < X && 863 < Y && X < 295 && Y < 887)
			{
				closegraph();
				return 0;
			}
		}
	}

	closegraph();
	return 0;
}