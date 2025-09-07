#include "GameModel.h"
#include <time.h>
#include <stdlib.h>

void drawPNG(IMAGE* picture, int  picture_x, int picture_y) //x为载入图片的X坐标，y为Y坐标
{

    // 变量初始化
    DWORD* dst = GetImageBuffer();    // GetImageBuffer()函数，用于获取绘图设备的显存指针，EASYX自带
    DWORD* draw = GetImageBuffer();
    DWORD* src = GetImageBuffer(picture); //获取picture的显存指针
    int picture_width = picture->getwidth(); //获取picture的宽度，EASYX自带
    int picture_height = picture->getheight(); //获取picture的高度，EASYX自带
    int graphWidth = getwidth();       //获取绘图区的宽度，EASYX自带
    int graphHeight = getheight();     //获取绘图区的高度，EASYX自带
    int dstX = 0;    //在显存里像素的角标

    // 实现透明贴图 公式： Cp=αp*FP+(1-αp)*BP ， 贝叶斯定理来进行点颜色的概率计算
    for (int iy = 0; iy < picture_height; iy++)
    {
        for (int ix = 0; ix < picture_width; ix++)
        {
            int srcX = ix + iy * picture_width; //在显存里像素的角标
            int sa = ((src[srcX] & 0xff000000) >> 24); //0xAArrggbb;AA是透明度
            int sr = ((src[srcX] & 0xff0000) >> 16); //获取RGB里的R
            int sg = ((src[srcX] & 0xff00) >> 8);   //G
            int sb = src[srcX] & 0xff;              //B
            if (ix >= 0 && ix <= graphWidth && iy >= 0 && iy <= graphHeight && dstX <= graphWidth * graphHeight)
            {
                dstX = (ix + picture_x) + (iy + picture_y) * graphWidth; //在显存里像素的角标
                int dr = ((dst[dstX] & 0xff0000) >> 16);
                int dg = ((dst[dstX] & 0xff00) >> 8);
                int db = dst[dstX] & 0xff;
                draw[dstX] = ((sr * sa / 255 + dr * (255 - sa) / 255) << 16)  //公式： Cp=αp*FP+(1-αp)*BP  ； αp=sa/255 , FP=sr , BP=dr
                    | ((sg * sa / 255 + dg * (255 - sa) / 255) << 8)         //αp=sa/255 , FP=sg , BP=dg
                    | (sb * sa / 255 + db * (255 - sa) / 255);              //αp=sa/255 , FP=sb , BP=db
            }
        }
    }
}

void initChessData(ChessData* data)
{
    if (data == NULL) return;
    memset(data->chessMap, 0, sizeof(data->chessMap));//落子棋盘
    memset(data->scoreMap, 0, sizeof(data->scoreMap));//价值棋盘（计算价值）
    data->playerFlag = CHESS_BLACK;//黑棋先手
}

void updateMap(ChessData* data, int row, int col)
{
    if (data == NULL) return;
    if (data->playerFlag)
        data->chessMap[row][col] = CHESS_BLACK;
    else
        data->chessMap[row][col] = CHESS_WHITE;

    data->playerFlag = !data->playerFlag;//换手
}

point AIgo(ChessData* data)
{
    calculateScore(data);

    int maxScore = 0;

    point maxPoints[BOARD_SIZE * BOARD_SIZE] = { 0 };
    int sum = 0;

    for (int row = 0; row < BOARD_SIZE; row++)
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            if (data->chessMap[row][col] == 0)//下在空格里
            {
                if (data->scoreMap[row][col] > maxScore)
                {
                    memset(maxPoints, 0, sizeof(maxPoints));
                    sum = 0;
                    maxScore = data->scoreMap[row][col];
                    maxPoints[sum].row = row;
                    maxPoints[sum].col = col;
                    sum++;
                }
                else if (data->scoreMap[row][col] == maxScore)
                {
                    maxPoints[sum].row = row;
                    maxPoints[sum].col = col;
                    sum++;
                }
            }
        }

    //随机落子，如果有多个点的话
    srand((unsigned)time(0));
    int index = rand() % sum;
    return maxPoints[index];
}

//计算评分函数
void calculateScore(ChessData* data)
{
    if (!data) return;

    int personNum = 0;
    int botNum = 0;
    int emptyNum = 0;

    memset(data->scoreMap, 0, sizeof(data->scoreMap));
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            if (data->chessMap[row][col] == 0)
            {
                int directs[4][2] = {
                    1,0,
                    1,1,
                    0,1,
                    -1,1 };
                for (int k = 0; k < 4; k++) {//四个方向
                    int x = directs[k][0];
                    int y = directs[k][1];

                    personNum = 0;
                    botNum = 0;
                    emptyNum = 0;

                    //黑棋
                    //正向
                    for (int i = 1; i <= 4; i++)
                    {
                        if (row + i * y >= 0 && row + i * y < BOARD_SIZE &&
                            col + i * x >= 0 && col + i * x < BOARD_SIZE &&
                            data->chessMap[row + i * y][col + i * x] == 1)
                        {
                            personNum++;
                        }
                        else if (row + i * y >= 0 && row + i * y < BOARD_SIZE &&
                            col + i * x >= 0 && col + i * x < BOARD_SIZE &&
                            data->chessMap[row + i * y][col + i * x] == 0)
                        {
                            emptyNum++;
                            break;
                        }
                        else break;
                    }

                    //反向
                    for (int i = 1; i <= 4; i++)
                    {
                        if (row - i * y >= 0 && row - i * y < BOARD_SIZE &&
                            col - i * x >= 0 && col - i * x < BOARD_SIZE &&
                            data->chessMap[row - i * y][col - i * x] == 1)
                        {
                            personNum++;
                        }
                        else if (row - i * y >= 0 && row - i * y < BOARD_SIZE &&
                            col - i * x >= 0 && col - i * x < BOARD_SIZE &&
                            data->chessMap[row - i * y][col - i * x] == 0)
                        {
                            emptyNum++;
                            break;
                        }
                        else break;
                    }

                    if (personNum == 1)
                        data->scoreMap[row][col] += 10;
                    else if (personNum == 2)
                    {
                        if (emptyNum == 1)
                            data->scoreMap[row][col] += 30;
                        else if (emptyNum == 2)
                            data->scoreMap[row][col] += 40;
                    }
                    else if (personNum == 3)
                    {
                        if (emptyNum == 1)
                            data->scoreMap[row][col] += 60;
                        else if (emptyNum == 2)
                            data->scoreMap[row][col] += 200;
                    }
                    else if (personNum == 4)
                        data->scoreMap[row][col] += 20000;

                    emptyNum = 0;

                    //白棋
                    for (int i = 1; i <= 4; i++)
                    {
                        if (row + i * y > 0 && row + i * y < BOARD_SIZE &&
                            col + i * x > 0 && col + i * x < BOARD_SIZE &&
                            data->chessMap[row + i * y][col + i * x] == -1)
                        {
                            botNum++;
                        }
                        else if (row + i * y > 0 && row + i * y < BOARD_SIZE &&
                            col + i * x > 0 && col + i * x < BOARD_SIZE &&
                            data->chessMap[row + i * y][col + i * x] == 0)
                        {
                            emptyNum++;
                            break;
                        }
                        else break;
                    }

                    for (int i = 1; i <= 4; i++)
                    {
                        if (row - i * y > 0 && row - i * y < BOARD_SIZE &&
                            col - i * x > 0 && col - i * x < BOARD_SIZE &&
                            data->chessMap[row - i * y][col - i * x] == -1)
                        {
                            botNum++;
                        }
                        else if (row - i * y > 0 && row - i * y < BOARD_SIZE &&
                            col - i * x > 0 && col - i * x < BOARD_SIZE &&
                            data->chessMap[row - i * y][col - i * x] == 0)
                        {
                            emptyNum++;
                            break;
                        }
                        else break;
                    }

                    if (botNum == 0)
                        data->scoreMap[row][col] += 5;
                    else if (botNum == 1)
                        data->scoreMap[row][col] += 10;
                    else if (botNum == 2)
                    {
                        if (emptyNum == 1)
                            data->scoreMap[row][col] += 25;
                        else if (emptyNum == 2)
                            data->scoreMap[row][col] += 50;
                    }
                    else if (botNum == 3)
                    {
                        if (emptyNum == 1)
                            data->scoreMap[row][col] += 55;
                        else if (emptyNum == 2)
                            data->scoreMap[row][col] += 300;
                    }
                    else if (botNum >= 4)
                        data->scoreMap[row][col] += 30000;
                }
            }
        }
    }
}



//六连禁手
bool check_liulian(ChessData* game, int row, int col)
{
    //水平方向
    for (int i = 0; i < 6; i++)
    {
        if (col - i >= 0 &&
            col - i + 5 < BOARD_SIZE &&
            game->chessMap[row][col - i] == game->chessMap[row][col - i + 1] &&
            game->chessMap[row][col - i] == game->chessMap[row][col - i + 2] &&
            game->chessMap[row][col - i] == game->chessMap[row][col - i + 3] &&
            game->chessMap[row][col - i] == game->chessMap[row][col - i + 4] &&
            game->chessMap[row][col - i] == game->chessMap[row][col - i + 5])
            return true;
    }

    //竖直方向
    for (int i = 0; i < 6; i++)
    {
        if (row - i >= 0 && row - i + 5 < BOARD_SIZE &&
            game->chessMap[row - i][col] == game->chessMap[row - i + 1][col] &&
            game->chessMap[row - i][col] == game->chessMap[row - i + 2][col] &&
            game->chessMap[row - i][col] == game->chessMap[row - i + 3][col] &&
            game->chessMap[row - i][col] == game->chessMap[row - i + 4][col] &&
            game->chessMap[row - i][col] == game->chessMap[row - i + 5][col])
            return true;
    }

    // "/" 方向
    for (int i = 0; i < 6; i++)
    {
        if (row + i < BOARD_SIZE && row + i - 5 >= 0 &&
            col - i >= 0 && col - i + 5 < BOARD_SIZE &&
            game->chessMap[row + i][col - i] == game->chessMap[row + i - 1][col - i + 1] &&
            game->chessMap[row + i][col - i] == game->chessMap[row + i - 2][col - i + 2] &&
            game->chessMap[row + i][col - i] == game->chessMap[row + i - 3][col - i + 3] &&
            game->chessMap[row + i][col - i] == game->chessMap[row + i - 4][col - i + 4] &&
            game->chessMap[row + i][col - i] == game->chessMap[row + i - 5][col - i + 5])
            return true;
    }

    // "\" 方向
    for (int i = 0; i < 6; i++)
    {
        if (row - i >= 0 && row - i + 5 < BOARD_SIZE &&
            col - i >= 0 && col - i + 5 < BOARD_SIZE &&
            game->chessMap[row - i][col - i] == game->chessMap[row - i + 1][col - i + 1] &&
            game->chessMap[row - i][col - i] == game->chessMap[row - i + 2][col - i + 2] &&
            game->chessMap[row - i][col - i] == game->chessMap[row - i + 3][col - i + 3] &&
            game->chessMap[row - i][col - i] == game->chessMap[row - i + 4][col - i + 4] &&
            game->chessMap[row - i][col - i] == game->chessMap[row - i + 5][col - i + 5])
            return true;
    }
    return false;
}
//五连判断
bool checkWin(ChessData* game, int row, int col)
{
    //水平方向
    for (int i = 0; i < 5; i++)
    {
        if (col - i >= 0 &&
            col - i + 4 < BOARD_SIZE &&
            game->chessMap[row][col - i] == game->chessMap[row][col - i + 1] &&
            game->chessMap[row][col - i] == game->chessMap[row][col - i + 2] &&
            game->chessMap[row][col - i] == game->chessMap[row][col - i + 3] &&
            game->chessMap[row][col - i] == game->chessMap[row][col - i + 4])
            return true;
    }

    //竖直方向
    for (int i = 0; i < 5; i++)
    {
        if (row - i >= 0 && row - i + 4 < BOARD_SIZE &&
            game->chessMap[row - i][col] == game->chessMap[row - i + 1][col] &&
            game->chessMap[row - i][col] == game->chessMap[row - i + 2][col] &&
            game->chessMap[row - i][col] == game->chessMap[row - i + 3][col] &&
            game->chessMap[row - i][col] == game->chessMap[row - i + 4][col])
            return true;
    }

    // "/" 方向
    for (int i = 0; i < 5; i++)
    {
        if (row + i < BOARD_SIZE && row + i - 4 >= 0 &&
            col - i >= 0 && col - i + 4 < BOARD_SIZE &&
            game->chessMap[row + i][col - i] == game->chessMap[row + i - 1][col - i + 1] &&
            game->chessMap[row + i][col - i] == game->chessMap[row + i - 2][col - i + 2] &&
            game->chessMap[row + i][col - i] == game->chessMap[row + i - 3][col - i + 3] &&
            game->chessMap[row + i][col - i] == game->chessMap[row + i - 4][col - i + 4])
            return true;
    }

    // "\" 方向
    for (int i = 0; i < 5; i++)
    {
        if (row - i >= 0 && row - i + 4 < BOARD_SIZE &&
            col - i >= 0 && col - i + 4 < BOARD_SIZE &&
            game->chessMap[row - i][col - i] == game->chessMap[row - i + 1][col - i + 1] &&
            game->chessMap[row - i][col - i] == game->chessMap[row - i + 2][col - i + 2] &&
            game->chessMap[row - i][col - i] == game->chessMap[row - i + 3][col - i + 3] &&
            game->chessMap[row - i][col - i] == game->chessMap[row - i + 4][col - i + 4])
            return true;
    }

    return false;
}
//三三禁手
bool check_sansan(ChessData* game, int row, int col)
{
    int dr[8] = { -1,-1,-1,0,1,1,1,0 };
    int dc[8] = { -1,0,1,1,1,0,-1,-1 };
    for (int i = 0; i < 8; i++)
    {
        //由于判断时，只有三个黑棋在判断范围内，我们就一个一个来，做两个循环
        //第一个活三
        //位于两边
        if (row - dr[i] >= 0 && row + dr[i] * 4 < BOARD_SIZE &&
            col - dc[i] >= 0 && col + dc[i] * 4 < BOARD_SIZE &&
            row - dr[i] < BOARD_SIZE && row + dr[i] * 4 >= 0 &&
            col - dc[i] < BOARD_SIZE && col + dc[i] * 4 >= 0)
        {
            //圈3和圈4
            if ((game->chessMap[row - dr[i]][col - dc[i]] == 0 &&
                game->chessMap[row + dr[i]][col + dc[i]] == 0 &&
                game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 1 &&
                game->chessMap[row + dr[i] * 4][col + dc[i] * 4] == 0)
                ||
                (game->chessMap[row - dr[i]][col - dc[i]] == 0 &&
                    game->chessMap[row + dr[i]][col + dc[i]] == 1 &&
                    game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 0 &&
                    game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 1 &&
                    game->chessMap[row + dr[i] * 4][col + dc[i] * 4] == 0))
            {
                //圈3和圈4对应的第二个活三
                for (int j = 0; j < 8; j++)
                {
                    //同一个方向跳过
                    if (j == i) continue;

                    //位于两边
                    if (row - dr[j] >= 0 && row + dr[j] * 4 < BOARD_SIZE &&
                        col - dc[j] >= 0 && col + dc[j] * 4 < BOARD_SIZE &&
                        row - dr[j] < BOARD_SIZE && row + dr[j] * 4 >= 0 &&
                        col - dc[j] < BOARD_SIZE && col + dc[j] * 4 >= 0)
                    {
                        if ((game->chessMap[row - dr[j]][col - dc[j]] == 0 &&
                            game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                            game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                            game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                            game->chessMap[row + dr[j] * 4][col + dc[j] * 4] == 0)
                            ||
                            (game->chessMap[row - dr[j]][col - dc[j]] == 0 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 0 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                                game->chessMap[row + dr[j] * 4][col + dc[j] * 4] == 0)
                            ||
                            (game->chessMap[row - dr[j]][col - dc[j]] == 0 &&
                                row - dr[j] * 2 >= 0 && col - dc[j] * 2 >= 0 && game->chessMap[row - dr[j] * 2][col - dc[j] * 2] != 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0 &&
                                game->chessMap[row + dr[j] * 4][col + dc[j] * 4] == 0))
                        {
                            return true;
                        }
                    }
                    //位于中间
                    else if (row - dr[j] * 2 >= 0 && row + dr[j] * 3 < BOARD_SIZE &&
                        col - dc[j] * 2 >= 0 && col + dc[j] * 3 < BOARD_SIZE &&
                        row - dr[j] * 2 < BOARD_SIZE && row + dr[j] * 3 >= 0 &&
                        col - dc[j] * 2 < BOARD_SIZE && col + dc[j] * 3 >= 0)
                    {
                        if ((game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 0 &&
                            game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                            game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                            game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                            game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0)
                            ||
                            (game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 0 &&
                                row - dr[j] * 3 >= 0 && col - dc[j] * 3 >= 0 && game->chessMap[row - dr[j] * 3][col - dc[j] * 3] != 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 0 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0))
                        {
                            return true;
                        }
                    }
                }
            }
            //圈5和圈6
            else if ((game->chessMap[row - dr[i]][col - dc[i]] == 0 &&
                row - dr[i] * 2 >= 0 && col - dc[i] * 2 >= 0 && game->chessMap[row - dr[i] * 2][col - dc[i] * 2] != 1 &&
                game->chessMap[row + dr[i]][col + dc[i]] == 1 &&
                game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 0 &&
                game->chessMap[row + dr[i] * 4][col + dc[i] * 4] == 0))
            {
                //圈5和圈6对应的第二个活三
                for (int j = 0; j < 8; j++)
                {
                    //同一个方向或反向跳过
                    if (j == i || (j + 4) % 8 == i) continue;

                    //位于两边
                    if (row - dr[j] >= 0 && row + dr[j] * 4 < BOARD_SIZE &&
                        col - dc[j] >= 0 && col + dc[j] * 4 < BOARD_SIZE &&
                        row - dr[j] < BOARD_SIZE && row - dr[j] * 4 >= 0 &&
                        col - dc[j] < BOARD_SIZE && col - dc[j] * 4 >= 0)
                    {
                        if ((game->chessMap[row - dr[i]][col - dc[i]] == 0 &&
                            game->chessMap[row + dr[i]][col + dc[i]] == 0 &&
                            game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                            game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 1 &&
                            game->chessMap[row + dr[i] * 4][col + dc[i] * 4] == 0)
                            ||
                            (game->chessMap[row - dr[i]][col - dc[i]] == 0 &&
                                game->chessMap[row + dr[i]][col + dc[i]] == 1 &&
                                game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 0 &&
                                game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 1 &&
                                game->chessMap[row + dr[i] * 4][col + dc[i] * 4] == 0)
                            ||
                            (game->chessMap[row - dr[j]][col - dc[j]] == 0 &&
                                row - dr[j] * 2 >= 0 && col - dc[j] * 2 >= 0 && game->chessMap[row - dr[j] * 2][col - dc[j] * 2] != 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0 &&
                                game->chessMap[row + dr[j] * 4][col + dc[j] * 4] == 0))
                        {
                            return true;
                        }
                    }
                    //位于中间
                    else if (row - dr[j] * 2 >= 0 && row + dr[j] * 3 < BOARD_SIZE &&
                        col - dc[j] * 2 >= 0 && col + dc[j] * 3 < BOARD_SIZE &&
                        row - dr[j] * 2 < BOARD_SIZE && row + dr[j] * 3 >= 0 &&
                        col - dc[j] * 2 < BOARD_SIZE && col + dc[j] * 3 >= 0)
                    {
                        if ((game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 0 &&
                            game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                            game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                            game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                            game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0)
                            ||
                            (game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 0 &&
                                row - dr[j] * 3 >= 0 && col - dc[j] * 3 >= 0 && game->chessMap[row - dr[j] * 3][col - dc[j] * 3] != 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 0 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0))
                        {
                            return true;
                        }
                    }
                }
            }
        }
        //第一个活三
        //位于中间
        if (row - dr[i] * 2 >= 0 && row + dr[i] * 3 < BOARD_SIZE &&
            col - dc[i] * 2 >= 0 && col + dc[i] * 3 < BOARD_SIZE &&
            row - dr[i] * 2 < BOARD_SIZE && row + dr[i] * 3 >= 0 &&
            col - dc[i] * 2 < BOARD_SIZE && col + dc[i] * 3 >= 0)
        {
            //4个圈一起了吧
            if ((game->chessMap[row - dr[i] * 2][col - dc[i] * 2] == 0 &&
                game->chessMap[row - dr[i]][col - dc[i]] == 1 &&
                game->chessMap[row + dr[i]][col + dc[i]] == 0 &&
                game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 0)
                ||
                (game->chessMap[row - dr[i]][col - dc[i]] == 1 &&
                    game->chessMap[row - dr[i] * 2][col - dc[i] * 2] == 0 &&
                    row - dr[i] * 3 >= 0 && col - dc[i] * 3 >= 0 && game->chessMap[row - dr[i] * 3][col - dc[i] * 3] != 1 &&
                    game->chessMap[row + dr[i]][col + dc[i]] == 1 &&
                    game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 0 &&
                    game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 0))
            {
                for (int j = 0; j < 8; j++)
                {
                    //同一个方向或反向跳过
                    if (j == i || (j + 4) % 8 == i) continue;

                    //位于中间
                    if (row - dr[j] * 2 >= 0 && row + dr[j] * 3 < BOARD_SIZE &&
                        col - dc[j] * 2 >= 0 && col + dc[j] * 3 < BOARD_SIZE &&
                        row - dr[j] * 2 < BOARD_SIZE && row + dr[j] * 3 >= 0 &&
                        col - dc[j] * 2 < BOARD_SIZE && col + dc[j] * 3 >= 0)
                    {
                        if ((game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 0 &&
                            game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                            game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                            game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                            game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0)
                            ||
                            (game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 0 &&
                                row - dr[j] * 3 >= 0 && col - dc[j] * 3 >= 0 && game->chessMap[row - dr[j] * 3][col - dc[j] * 3] != 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 0 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0))
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}
//四四禁手
bool check_sisi(ChessData* game, int row, int col)
{
    int dr[8] = { -1,-1,-1,0,1,1,1,0 };
    int dc[8] = { -1,0,1,1,1,0,-1,-1 };
    for (int i = 0; i < 8; i++)
    {
        //第一个四连
        //先是在两边的
        if (row + dr[i] * 4 >= 0 && row + dr[i] * 4 < BOARD_SIZE &&
            col + dc[i] * 4 >= 0 && col + dc[i] * 4 < BOARD_SIZE)
        {
            if (
                (//圈2
                    (row - dr[i] < 0 || row - dr[i] >= BOARD_SIZE || col - dc[i] < 0 || col - dc[i] >= BOARD_SIZE || game->chessMap[row - dr[i]][col - dc[i]] != 1) &&
                    game->chessMap[row + dr[i]][col + dc[i]] == 0 &&
                    game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                    game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 1 &&
                    game->chessMap[row + dr[i] * 4][col + dc[i] * 4] == 1 &&
                    (row + dr[i] * 5 < 0 || row + dr[i] * 5 >= BOARD_SIZE || col + dc[i] * 5 < 0 || col + dc[i] * 5 >= BOARD_SIZE || game->chessMap[row + dr[i] * 5][col + dc[i] * 5] != 1)
                    )
                ||
                (//圈3
                    (row - dr[i] < 0 || row - dr[i] >= BOARD_SIZE || col - dc[i] < 0 || col - dc[i] >= BOARD_SIZE || game->chessMap[row - dr[i]][col - dc[i]] != 1) &&
                    game->chessMap[row + dr[i]][col + dc[i]] == 1 &&
                    game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                    game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 0 &&
                    game->chessMap[row + dr[i] * 4][col + dc[i] * 4] == 1 &&
                    (row + dr[i] * 5 < 0 || row + dr[i] * 5 >= BOARD_SIZE || col + dc[i] * 5 < 0 || col + dc[i] * 5 >= BOARD_SIZE || game->chessMap[row + dr[i] * 5][col + dc[i] * 5] != 1)
                    )
                ||
                (//圈4
                    (row - dr[i] < 0 || row - dr[i] >= BOARD_SIZE || col - dc[i] < 0 || col - dc[i] >= BOARD_SIZE || game->chessMap[row - dr[i]][col - dc[i]] != 1) &&
                    game->chessMap[row + dr[i]][col + dc[i]] == 1 &&
                    game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 0 &&
                    game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 1 &&
                    game->chessMap[row + dr[i] * 4][col + dc[i] * 4] == 1 &&
                    (row + dr[i] * 5 < 0 || row + dr[i] * 5 >= BOARD_SIZE || col + dc[i] * 5 < 0 || col + dc[i] * 5 >= BOARD_SIZE || game->chessMap[row + dr[i] * 5][col + dc[i] * 5] != 1)
                    )
                ||
                (//圈5 和 圈6
                    row - dr[i] >= 0 && row - dr[i] < BOARD_SIZE && col - dc[i] >= 0 && col - dc[i] < BOARD_SIZE && game->chessMap[row - dr[i]][col - dc[i]] == 0 &&
                    game->chessMap[row + dr[i]][col + dc[i]] == 1 &&
                    game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                    game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 1 &&
                    game->chessMap[row + dr[i] * 4][col + dc[i] * 4] == 0 &&
                    (row + dr[i] * 5 < 0 || row + dr[i] * 5 >= BOARD_SIZE || col + dc[i] * 5 < 0 || col + dc[i] * 5 >= BOARD_SIZE || game->chessMap[row + dr[i] * 5][col + dc[i] * 5] != 1)
                    )
                )
            {   //第二个四连
                for (int j = 0; j < 8; j++)
                {
                    if (j == i) continue;
                    //反向的只用考虑这一个
                    if ((j + 4) % 8 == i)
                    {
                        if (row + dr[j] * 4 >= 0 && row + dr[j] * 4 < BOARD_SIZE &&
                            col + dc[j] * 4 >= 0 && col + dc[j] * 4 < BOARD_SIZE)
                        {
                            if (game->chessMap[row - dr[j]][col - dc[j]] == 0 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                                game->chessMap[row + dr[j] * 4][col + dc[j] * 4] == 1 &&
                                (row + dr[j] * 5 < 0 || row + dr[j] * 5 >= BOARD_SIZE || col + dc[j] * 5 < 0 || col + dc[j] * 5 >= BOARD_SIZE || game->chessMap[row + dr[j] * 5][col + dc[j] * 5] != 1))
                            {
                                return true;
                            }
                        }
                    }
                    else
                    {
                        //先是在两边的
                        if (row + dr[j] * 4 >= 0 && row + dr[j] * 4 < BOARD_SIZE &&
                            col + dc[j] * 4 >= 0 && col + dc[j] * 4 < BOARD_SIZE)
                        {
                            if ((//圈2
                                (row - dr[j] < 0 || row - dr[j] >= BOARD_SIZE || col - dc[j] < 0 || col - dc[j] >= BOARD_SIZE || game->chessMap[row - dr[j]][col - dc[j]] != 1) &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                                game->chessMap[row + dr[j] * 4][col + dc[j] * 4] == 1 &&
                                (row + dr[j] * 5 < 0 || row + dr[j] * 5 >= BOARD_SIZE || col + dc[j] * 5 < 0 || col + dc[j] * 5 >= BOARD_SIZE || game->chessMap[row + dr[j] * 5][col + dc[j] * 5] != 1)
                                )
                                ||
                                (//圈3
                                    (row - dr[j] < 0 || row - dr[j] >= BOARD_SIZE || col - dc[j] < 0 || col - dc[j] >= BOARD_SIZE || game->chessMap[row - dr[j]][col - dc[j]] != 1) &&
                                    game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                    game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                    game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0 &&
                                    game->chessMap[row + dr[j] * 4][col + dc[j] * 4] == 1 &&
                                    (row + dr[j] * 5 < 0 || row + dr[j] * 5 >= BOARD_SIZE || col + dc[j] * 5 < 0 || col + dc[j] * 5 >= BOARD_SIZE || game->chessMap[row + dr[j] * 5][col + dc[j] * 5] != 1)
                                    )
                                ||
                                (//圈4
                                    (row - dr[j] < 0 || row - dr[j] >= BOARD_SIZE || col - dc[j] < 0 || col - dc[j] >= BOARD_SIZE || game->chessMap[row - dr[j]][col - dc[j]] != 1) &&
                                    game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                    game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 0 &&
                                    game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                                    game->chessMap[row + dr[j] * 4][col + dc[j] * 4] == 1 &&
                                    (row + dr[j] * 5 < 0 || row + dr[j] * 5 >= BOARD_SIZE || col + dc[j] * 5 < 0 || col + dc[j] * 5 >= BOARD_SIZE || game->chessMap[row + dr[j] * 5][col + dc[j] * 5] != 1)
                                    )
                                ||
                                (//圈5 和 圈6
                                    row - dr[j] >= 0 && row - dr[j] < BOARD_SIZE && col - dc[j] >= 0 && col - dc[j] < BOARD_SIZE && game->chessMap[row - dr[j]][col - dc[j]] == 0 &&
                                    game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                    game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                    game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                                    game->chessMap[row + dr[j] * 4][col + dc[j] * 4] == 0 &&
                                    (row + dr[j] * 5 < 0 || row + dr[j] * 5 >= BOARD_SIZE || col + dc[j] * 5 < 0 || col + dc[j] * 5 >= BOARD_SIZE || game->chessMap[row + dr[j] * 5][col + dc[j] * 5] != 1)
                                    )
                                )
                            {
                                return true;
                            }
                        }
                        //然后是位于边2的，有三种情况
                        else if (row - dr[j] >= 0 && row - dr[j] < BOARD_SIZE && col - dc[j] >= 0 && col - dc[j] < BOARD_SIZE &&
                            row + dr[j] * 3 >= 0 && row + dr[j] * 3 < BOARD_SIZE && col + dc[j] * 3 >= 0 && col + dc[j] * 3 < BOARD_SIZE)
                        {
                            if ((//圈2
                                (row - dr[j] * 2 < 0 || row - dr[j] * 2 >= BOARD_SIZE || col - dc[j] * 2 < 0 || col - dc[j] * 2 >= BOARD_SIZE || game->chessMap[row - dr[j] * 2][col - dc[j] * 2] != 1) &&
                                game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 0 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                                (row + dr[j] * 4 < 0 || row + dr[j] * 4 >= BOARD_SIZE || col + dc[j] * 4 < 0 || col + dc[j] * 4 >= BOARD_SIZE || game->chessMap[row + dr[j] * 4][col + dc[j] * 4] != 1)
                                )
                                ||
                                (//圈4
                                    (row - dr[j] * 2 < 0 || row - dr[j] * 2 >= BOARD_SIZE || col - dc[j] * 2 < 0 || col - dc[j] * 2 >= BOARD_SIZE || game->chessMap[row - dr[j] * 2][col - dc[j] * 2] != 1) &&
                                    game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                    game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                                    game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                    game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                                    (row + dr[j] * 4 < 0 || row + dr[j] * 4 >= BOARD_SIZE || col + dc[j] * 4 < 0 || col + dc[j] * 4 >= BOARD_SIZE || game->chessMap[row + dr[j] * 4][col + dc[j] * 4] != 1)
                                    )
                                ||
                                (//圈5 和 圈6
                                    row - dr[j] * 2 >= 0 && row - dr[j] * 2 < BOARD_SIZE && col - dc[j] * 2 >= 0 && col - dc[j] * 2 < BOARD_SIZE && game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 0 &&
                                    game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                    game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                    game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                    game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0 &&
                                    (row + dr[j] * 4 < 0 || row + dr[j] * 4 >= BOARD_SIZE || col + dc[j] * 4 < 0 || col + dc[j] * 4 >= BOARD_SIZE || game->chessMap[row + dr[j] * 4][col + dc[j] * 4] != 1)
                                    )
                                )
                            {
                                return true;
                            }
                        }
                        //接下来是在中间的位置，只用考虑一种情况 圈2
                        else if (row - dr[j] * 2 >= 0 && row - dr[j] * 2 < BOARD_SIZE && col - dc[j] * 2 >= 0 && col - dc[j] * 2 < BOARD_SIZE &&
                            row + dr[j] * 2 >= 0 && row + dr[j] * 2 < BOARD_SIZE && col + dc[j] * 2 >= 0 && col + dc[j] * 2 < BOARD_SIZE)
                        {
                            if ((row - dr[j] * 3 < 0 || row - dr[j] * 3 >= BOARD_SIZE || col - dc[j] * 3 < 0 || col - dc[j] * 3 >= BOARD_SIZE || game->chessMap[row - dr[j] * 3][col - dc[j] * 3] != 1) &&
                                game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 1 &&
                                game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                (row + dr[j] * 3 < 0 || row + dr[j] * 3 >= BOARD_SIZE || col + dc[j] * 3 < 0 || col + dc[j] * 3 >= BOARD_SIZE || game->chessMap[row + dr[j] * 3][col + dc[j] * 3] != 1))
                            {
                                return true;
                            }
                        }
                    }
                }
            }
        }

        //接下来是在边2的位置，有三种情况
        else if (row - dr[i] >= 0 && row - dr[i] < BOARD_SIZE && col - dc[i] >= 0 && col - dc[i] < BOARD_SIZE &&
            row + dr[i] * 3 >= 0 && row + dr[i] * 3 < BOARD_SIZE && col + dc[i] * 3 >= 0 && col + dc[i] * 3 < BOARD_SIZE)
        {
            if ((//圈2
                (row - dr[i] * 2 < 0 || row - dr[i] * 2 >= BOARD_SIZE || col - dc[i] * 2 < 0 || col - dc[i] * 2 >= BOARD_SIZE || game->chessMap[row - dr[i] * 2][col - dc[i] * 2] != 1) &&
                game->chessMap[row - dr[i]][col - dc[i]] == 1 &&
                game->chessMap[row + dr[i]][col + dc[i]] == 1 &&
                game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 0 &&
                game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 1 &&
                (row + dr[i] * 4 < 0 || row + dr[i] * 4 >= BOARD_SIZE || col + dc[i] * 4 < 0 || col + dc[i] * 4 >= BOARD_SIZE || game->chessMap[row + dr[i] * 4][col + dc[i] * 4] != 1)
                )
                ||
                (//圈4
                    (row - dr[i] * 2 < 0 || row - dr[i] * 2 >= BOARD_SIZE || col - dc[i] * 2 < 0 || col - dc[i] * 2 >= BOARD_SIZE || game->chessMap[row - dr[i] * 2][col - dc[i] * 2] != 1) &&
                    game->chessMap[row - dr[i]][col - dc[i]] == 1 &&
                    game->chessMap[row + dr[i]][col + dc[i]] == 0 &&
                    game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                    game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 1 &&
                    (row + dr[i] * 4 < 0 || row + dr[i] * 4 >= BOARD_SIZE || col + dc[i] * 4 < 0 || col + dc[i] * 4 >= BOARD_SIZE || game->chessMap[row + dr[i] * 4][col + dc[i] * 4] != 1)
                    )
                ||
                (//圈5 和 圈6
                    row - dr[i] * 2 >= 0 && row - dr[i] * 2 < BOARD_SIZE && col - dc[i] * 2 >= 0 && col - dc[i] * 2 < BOARD_SIZE && game->chessMap[row - dr[i] * 2][col - dc[i] * 2] == 0 &&
                    game->chessMap[row - dr[i]][col - dc[i]] == 1 &&
                    game->chessMap[row + dr[i]][col + dc[i]] == 1 &&
                    game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                    game->chessMap[row + dr[i] * 3][col + dc[i] * 3] == 0 &&
                    (row + dr[i] * 4 < 0 || row + dr[i] * 4 >= BOARD_SIZE || col + dc[i] * 4 < 0 || col + dc[i] * 4 >= BOARD_SIZE || game->chessMap[row + dr[i] * 4][col + dc[i] * 4] != 1)
                    )
                )
            {
                for (int j = 0; j < 8; j++)
                {
                    if (j == i) continue;
                    //反向的也只有一个
                    if ((j + 4) % 8 == i)
                    {
                        if (row - dr[j] >= 0 && row - dr[j] < BOARD_SIZE && col - dc[j] >= 0 && col - dc[j] < BOARD_SIZE &&
                            row + dr[j] * 3 >= 0 && row + dr[j] * 3 < BOARD_SIZE && col + dc[j] * 3 >= 0 && col + dc[j] * 3 < BOARD_SIZE)
                        {
                            if (//圈5 和 圈6
                                row - dr[j] * 2 >= 0 && row - dr[j] * 2 < BOARD_SIZE && col - dc[j] * 2 >= 0 && col - dc[j] * 2 < BOARD_SIZE && game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 0 &&
                                game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0 &&
                                (row + dr[j] * 4 < 0 || row + dr[j] * 4 >= BOARD_SIZE || col + dc[j] * 4 < 0 || col + dc[j] * 4 >= BOARD_SIZE || game->chessMap[row + dr[j] * 4][col + dc[j] * 4] != 1))
                            {
                                return true;
                            }
                        }
                    }
                    else
                    {
                        if (row - dr[j] >= 0 && row - dr[j] < BOARD_SIZE && col - dc[j] >= 0 && col - dc[j] < BOARD_SIZE &&
                            row + dr[j] * 3 >= 0 && row + dr[j] * 3 < BOARD_SIZE && col + dc[j] * 3 >= 0 && col + dc[j] * 3 < BOARD_SIZE)
                        {
                            if ((//圈2
                                (row - dr[j] * 2 < 0 || row - dr[j] * 2 >= BOARD_SIZE || col - dc[j] * 2 < 0 || col - dc[j] * 2 >= BOARD_SIZE || game->chessMap[row - dr[j] * 2][col - dc[j] * 2] != 1) &&
                                game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 0 &&
                                game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                                (row + dr[j] * 4 < 0 || row + dr[j] * 4 >= BOARD_SIZE || col + dc[j] * 4 < 0 || col + dc[j] * 4 >= BOARD_SIZE || game->chessMap[row + dr[j] * 4][col + dc[j] * 4] != 1)
                                )
                                ||
                                (//圈4
                                    (row - dr[j] * 2 < 0 || row - dr[j] * 2 >= BOARD_SIZE || col - dc[j] * 2 < 0 || col - dc[j] * 2 >= BOARD_SIZE || game->chessMap[row - dr[j] * 2][col - dc[j] * 2] != 1) &&
                                    game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                    game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                                    game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                    game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 1 &&
                                    (row + dr[j] * 4 < 0 || row + dr[j] * 4 >= BOARD_SIZE || col + dc[j] * 4 < 0 || col + dc[j] * 4 >= BOARD_SIZE || game->chessMap[row + dr[j] * 4][col + dc[j] * 4] != 1)
                                    )
                                ||
                                (//圈5 和 圈6
                                    row - dr[j] * 2 >= 0 && row - dr[j] * 2 < BOARD_SIZE && col - dc[j] * 2 >= 0 && col - dc[j] * 2 < BOARD_SIZE && game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 0 &&
                                    game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                    game->chessMap[row + dr[j]][col + dc[j]] == 1 &&
                                    game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                    game->chessMap[row + dr[j] * 3][col + dc[j] * 3] == 0 &&
                                    (row + dr[j] * 4 < 0 || row + dr[j] * 4 >= BOARD_SIZE || col + dc[j] * 4 < 0 || col + dc[j] * 4 >= BOARD_SIZE || game->chessMap[row + dr[j] * 4][col + dc[j] * 4] != 1)
                                    )
                                )
                            {
                                return true;
                            }
                        }
                        else if (row - dr[j] * 2 >= 0 && row - dr[j] * 2 < BOARD_SIZE && col - dc[j] * 2 >= 0 && col - dc[j] * 2 < BOARD_SIZE &&
                            row + dr[j] * 2 >= 0 && row + dr[j] * 2 < BOARD_SIZE && col + dc[j] * 2 >= 0 && col + dc[j] * 2 < BOARD_SIZE)
                        {
                            if ((row - dr[j] * 3 < 0 || row - dr[j] * 3 >= BOARD_SIZE || col - dc[j] * 3 < 0 || col - dc[j] * 3 >= BOARD_SIZE || game->chessMap[row - dr[j] * 3][col - dc[j] * 3] != 1) &&
                                game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 1 &&
                                game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                                game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                                game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                                (row + dr[j] * 3 < 0 || row + dr[j] * 3 >= BOARD_SIZE || col + dc[j] * 3 < 0 || col + dc[j] * 3 >= BOARD_SIZE || game->chessMap[row + dr[j] * 3][col + dc[j] * 3] != 1))
                            {
                                return true;
                            }
                        }
                    }
                }
            }
        }

        //接下来是在中间的位置，只用考虑一种情况 圈2
        else if (row - dr[i] * 2 >= 0 && row - dr[i] * 2 < BOARD_SIZE && col - dc[i] * 2 >= 0 && col - dc[i] * 2 < BOARD_SIZE &&
            row + dr[i] * 2 >= 0 && row + dr[i] * 2 < BOARD_SIZE && col + dc[i] * 2 >= 0 && col + dc[i] * 2 < BOARD_SIZE)
        {
            if ((row - dr[i] * 3 < 0 || row - dr[i] * 3 >= BOARD_SIZE || col - dc[i] * 3 < 0 || col - dc[i] * 3 >= BOARD_SIZE || game->chessMap[row - dr[i] * 3][col - dc[i] * 3] != 1) &&
                game->chessMap[row - dr[i] * 2][col - dc[i] * 2] == 1 &&
                game->chessMap[row - dr[i]][col - dc[i]] == 1 &&
                game->chessMap[row + dr[i]][col + dc[i]] == 0 &&
                game->chessMap[row + dr[i] * 2][col + dc[i] * 2] == 1 &&
                (row + dr[i] * 3 < 0 || row + dr[i] * 3 >= BOARD_SIZE || col + dc[i] * 3 < 0 || col + dc[i] * 3 >= BOARD_SIZE || game->chessMap[row + dr[i] * 3][col + dc[i] * 3] != 1)
                )
            {
                for (int j = 0; j < 8; j++)
                {
                    if (j == i || (j + 4) % 8 == i) continue;
                    else if (row - dr[j] * 2 >= 0 && row - dr[j] * 2 < BOARD_SIZE && col - dc[j] * 2 >= 0 && col - dc[j] * 2 < BOARD_SIZE &&
                        row + dr[j] * 2 >= 0 && row + dr[j] * 2 < BOARD_SIZE && col + dc[j] * 2 >= 0 && col + dc[j] * 2 < BOARD_SIZE)
                    {
                        if ((row - dr[j] * 3 < 0 || row - dr[j] * 3 >= BOARD_SIZE || col - dc[j] * 3 < 0 || col - dc[j] * 3 >= BOARD_SIZE || game->chessMap[row - dr[j] * 3][col - dc[j] * 3] != 1) &&
                            game->chessMap[row - dr[j] * 2][col - dc[j] * 2] == 1 &&
                            game->chessMap[row - dr[j]][col - dc[j]] == 1 &&
                            game->chessMap[row + dr[j]][col + dc[j]] == 0 &&
                            game->chessMap[row + dr[j] * 2][col + dc[j] * 2] == 1 &&
                            (row + dr[j] * 3 < 0 || row + dr[j] * 3 >= BOARD_SIZE || col + dc[j] * 3 < 0 || col + dc[j] * 3 >= BOARD_SIZE || game->chessMap[row + dr[j] * 3][col + dc[j] * 3] != 1))
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}
