#include <iostream>
#include <SDL.h> // 引入SDL库，用于图形界面
#include <ctime>
#include <chrono> // 引入时间处理库
#include <cstdlib>
#include <string>
#include <cmath>

// 定义屏幕和游戏元素的尺寸
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 960

#define PLAYER_SIZE 40 // 玩家对象的大小，以像素为单位
#define ENEMY1_SIZE 50 // 敌人1对象的大小，以像素为单位
#define ENEMY2_SIZE 80 // 敌人2对象的大小，以像素为单位
#define BULLET_SIZE 8 // 子弹对象的大小，以像素为单位
#define MAX_ENEMY1_COUNT 40000000 // 游戏中允许存在的最大敌人1数量
#define MAX_ENEMY2_COUNT 40000000 // 游戏中允许存在的最大敌人2数量
#define MAX_BULLET_COUNT 40000000 // 游戏中允许存在的最大子弹数量
double ENEMY1_INTERVAL_SEC = 0.6; // 敌人1产生的间隔时间，单位为秒
double ENEMY2_INTERVAL_SEC = 15; // 敌人2产生的间隔时间，单位为秒
double BULLET_FIRE_INTERVAL_SEC = 0.25; // 玩家发射子弹的时间间隔，单位为秒
#define BULLET_SPEED 30; // 子弹的移动速度，单位为像素/秒
int ENEMY1_SPEED = 5; // 敌人1的移动速度，单位为像素/秒
int ENEMY2_SPEED = 3; // 敌人2的移动速度，单位为像素/秒
#define SCORE_RECT_WIDTH 100 // 得分条的宽度，以像素为单位
#define SCORE_RECT_HEIGHT 20 // 得分条的高度，以像素为单位

// SDL窗口和渲染器
SDL_Window* gWindow = nullptr;
SDL_Renderer* gRenderer = nullptr;

// 定义游戏中的位置结构
struct Position {
	int x, y;
};

// 定义敌人1结构
struct Enemy1 {
	int x, y;
	bool isActive; // 是否处于活动状态
	int hitCount; // 被击中的次数
};

// 定义敌人2结构
struct Enemy2 {
	int x, y;
	bool isActive; // 是否处于活动状态
	int hitCount; // 被击中的次数
};

// 定义子弹结构
struct Bullet {
	int x, y;
	bool isActive; // 是否处于活动状态
};

// 子弹数组
Bullet bullets[MAX_BULLET_COUNT];
int bulletCount = 0;

// 模板函数，用于限制数值在最小和最大值之间
template<typename T>
T clamp(T val, const T& min, const T& max) {
	return std::max(min, std::min(val, max));
}

// 敌人1数组
Enemy1 enemies1[MAX_ENEMY1_COUNT];
int enemy1Count = 0;

// 敌人2数组
Enemy2 enemies2[MAX_ENEMY2_COUNT];
int enemy2Count = 0;

// 玩家位置
Position player;
bool gameover = false; // 游戏是否结束
int score = 0; // 得分
bool paused = 0;

// 初始化SDL环境
bool init() {
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
		return false;
	gWindow = SDL_CreateWindow("SDL Space Game", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
	if (gWindow == nullptr)
		return false;
	gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED);
	if (gRenderer == nullptr)
		return false;
	return true;
}

// 关闭SDL环境
void close() {
	SDL_DestroyRenderer(gRenderer);
	SDL_DestroyWindow(gWindow);
	SDL_Quit();
}

// 绘制矩形
void drawRect(SDL_Renderer* renderer, int x, int y, int w, int h, Uint8 r, Uint8 g, Uint8 b) {
	SDL_Rect rect = { x, y, w, h };
	SDL_SetRenderDrawColor(renderer, r, g, b, 255);
	SDL_RenderFillRect(renderer, &rect);
}

// 绘制玩家飞船
void drawPlayer(SDL_Renderer* renderer) {
	drawRect(renderer, player.x + 17, player.y + 3, 8, 35, 237, 28, 36);
	drawRect(renderer, player.x + 18, player.y + 2, 6, 1, 237, 28, 36);
	drawRect(renderer, player.x + 19, player.y + 1, 4, 1, 237, 28, 36);
	drawRect(renderer, player.x + 20, player.y, 2, 1, 237, 28, 36);
	drawRect(renderer, player.x + 5, player.y + 16, 32, 7, 237, 28, 36);
	drawRect(renderer, player.x + 4, player.y + 17, 34, 1, 237, 28, 36);
	drawRect(renderer, player.x + 3, player.y + 18, 36, 1, 237, 28, 36);
	drawRect(renderer, player.x + 2, player.y + 19, 38, 1, 237, 28, 36);
	drawRect(renderer, player.x + 1, player.y + 20, 40, 1, 237, 28, 36);
	drawRect(renderer, player.x, player.y + 21, 42, 2, 237, 28, 36);
	drawRect(renderer, player.x + 11, player.y + 34, 20, 4, 237, 28, 36);
	drawRect(renderer, player.x + 10, player.y + 35, 22, 1, 237, 28, 36);
	drawRect(renderer, player.x + 9, player.y + 36, 24, 1, 237, 28, 36);
	drawRect(renderer, player.x + 8, player.y + 37, 26, 1, 237, 28, 36);
	drawRect(renderer, player.x + 6, player.y + 14, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 11, player.y + 14, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 29, player.y + 14, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 34, player.y + 14, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 6, player.y + 23, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 11, player.y + 23, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 29, player.y + 23, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 34, player.y + 23, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 12, player.y + 32, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 28, player.y + 32, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 12, player.y + 38, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 28, player.y + 38, 2, 2, 127, 127, 127);
	drawRect(renderer, player.x + 18, player.y + 38, 6, 1, 255, 201, 14);
	drawRect(renderer, player.x + 19, player.y + 39, 4, 2, 255, 201, 14);
}

// 绘制分数条
void drawScoreBar(SDL_Renderer* renderer) {
	int scorePercentage = (score % 1000) / 10;
	int	BORDER_THICK = 2;
	drawRect(renderer, SCREEN_WIDTH - SCORE_RECT_WIDTH - 20 - BORDER_THICK, 20 - BORDER_THICK, SCORE_RECT_WIDTH + 2 * BORDER_THICK, SCORE_RECT_HEIGHT + 2 * BORDER_THICK, 255, 255, 255);
	drawRect(renderer, SCREEN_WIDTH - SCORE_RECT_WIDTH - 20, 20, SCORE_RECT_WIDTH, SCORE_RECT_HEIGHT, 0, 0, 0);

	Uint8 r = 0, g = 0, b = 0;
	int scoreRange = score / 1000;
	switch (scoreRange % 2) {
	case 0:
		r = 250;
		g = 200;
		b = 0;   // Yellow
		break;
	default:
		r = 0;
		g = 255;
		b = 0; // Green
		break;
	}
	drawRect(renderer, SCREEN_WIDTH - SCORE_RECT_WIDTH - 20, 20, scorePercentage * SCORE_RECT_WIDTH / 100, SCORE_RECT_HEIGHT, r, g, b);
}

// 绘制子弹
void drawBullet(SDL_Renderer* renderer, const Bullet& bullet) {
	drawRect(renderer, bullet.x, bullet.y, BULLET_SIZE, BULLET_SIZE, 255, 0, 0);
	drawRect(renderer, bullet.x, bullet.y, 2, 2, 0, 0, 0);
	drawRect(renderer, bullet.x + BULLET_SIZE - 2, bullet.y, 2, 2, 0, 0, 0);
	drawRect(renderer, bullet.x + BULLET_SIZE - 2, bullet.y + BULLET_SIZE - 2, 2, 2, 0, 0, 0);
	drawRect(renderer, bullet.x, bullet.y + BULLET_SIZE - 2, 2, 2, 0, 0, 0);
}

// 绘制敌人1
void drawEnemies1(SDL_Renderer* renderer) {
	for (int i = 0; i < enemy1Count; ++i) {
		if (enemies1[i].isActive) {
			drawRect(renderer, enemies1[i].x + 20, enemies1[i].y + 3, 10, 44, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 21, enemies1[i].y + 47, 8, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 22, enemies1[i].y + 48, 6, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 23, enemies1[i].y + 49, 4, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 8, enemies1[i].y + 3, 34, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 9, enemies1[i].y + 4, 32, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 10, enemies1[i].y + 5, 30, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 11, enemies1[i].y + 6, 28, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x, enemies1[i].y + 21, 50, 2, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 1, enemies1[i].y + 23, 48, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 2, enemies1[i].y + 24, 46, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 3, enemies1[i].y + 25, 44, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 4, enemies1[i].y + 26, 42, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 5, enemies1[i].y + 27, 40, 1, 0, 162, 233);
			drawRect(renderer, enemies1[i].x + 13, enemies1[i].y + 1, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 35, enemies1[i].y + 1, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 13, enemies1[i].y + 7, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 35, enemies1[i].y + 7, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 7, enemies1[i].y + 19, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 12, enemies1[i].y + 19, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 36, enemies1[i].y + 19, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 41, enemies1[i].y + 19, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 7, enemies1[i].y + 28, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 12, enemies1[i].y + 28, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 36, enemies1[i].y + 28, 2, 2, 127, 127, 127);
			drawRect(renderer, enemies1[i].x + 22, enemies1[i].y, 6, 2, 255, 201, 14);
			drawRect(renderer, enemies1[i].x + 20, enemies1[i].y + 2, 10, 1, 255, 201, 14);
		}
	}
}

// 绘制敌人2
void drawEnemies2(SDL_Renderer* renderer) {
	for (int i = 0; i < enemy2Count; ++i) {
		if (enemies2[i].isActive) {
			drawRect(renderer, enemies2[i].x + 33, enemies2[i].y + 41, 14, 1, 0, 109, 213);
			drawRect(renderer, enemies2[i].x + 28, enemies2[i].y + 35, 25, 24, 83, 58, 0);
			drawRect(renderer, enemies2[i].x + 32, enemies2[i].y + 60, 16, 7, 41, 31, 30);
			drawRect(renderer, enemies2[i].x, enemies2[i].y + 43, 1, 6, 126, 85, 0);
			drawRect(renderer, enemies2[i].x + 1, enemies2[i].y + 42, 1, 8, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 2, enemies2[i].y + 41, 1, 10, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 3, enemies2[i].y + 40, 1, 12, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 4, enemies2[i].y + 39, 1, 14, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 5, enemies2[i].y + 38, 2, 16, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 7, enemies2[i].y + 37, 1, 18, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 8, enemies2[i].y + 36, 1, 20, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 9, enemies2[i].y + 35, 1, 23, 227, 43, 26);
			drawRect(renderer, enemies2[i].x + 10, enemies2[i].y + 35, 1, 23, 217, 0, 39);
			drawRect(renderer, enemies2[i].x + 11, enemies2[i].y + 35, 1, 23, 255, 0, 40);
			drawRect(renderer, enemies2[i].x + 12, enemies2[i].y + 35, 1, 23, 138, 0, 32);
			drawRect(renderer, enemies2[i].x + 13, enemies2[i].y + 35, 2, 23, 255, 255, 1);
			drawRect(renderer, enemies2[i].x + 15, enemies2[i].y + 35, 1, 23, 215, 0, 39);
			drawRect(renderer, enemies2[i].x + 16, enemies2[i].y + 35, 1, 23, 242, 158, 16);
			drawRect(renderer, enemies2[i].x + 17, enemies2[i].y + 35, 9, 23, 255, 222, 3);
			drawRect(renderer, enemies2[i].x + 26, enemies2[i].y + 35, 1, 23, 255, 188, 0);
			drawRect(renderer, enemies2[i].x + 27, enemies2[i].y + 35, 1, 23, 178, 116, 0);
			drawRect(renderer, enemies2[i].x + 28, enemies2[i].y + 35, 2, 23, 83, 58, 0);
			drawRect(renderer, enemies2[i].x + 30, enemies2[i].y + 35, 2, 23, 152, 105, 0);
			drawRect(renderer, enemies2[i].x + 79, enemies2[i].y + 43, 1, 6, 126, 85, 0);
			drawRect(renderer, enemies2[i].x + 78, enemies2[i].y + 42, 1, 8, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 77, enemies2[i].y + 41, 1, 10, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 76, enemies2[i].y + 40, 1, 12, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 75, enemies2[i].y + 39, 1, 14, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 73, enemies2[i].y + 38, 2, 16, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 72, enemies2[i].y + 37, 1, 18, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 71, enemies2[i].y + 36, 1, 20, 255, 249, 14);
			drawRect(renderer, enemies2[i].x + 70, enemies2[i].y + 35, 1, 23, 217, 0, 39);
			drawRect(renderer, enemies2[i].x + 69, enemies2[i].y + 35, 1, 23, 227, 43, 26);
			drawRect(renderer, enemies2[i].x + 68, enemies2[i].y + 35, 1, 23, 217, 0, 39);
			drawRect(renderer, enemies2[i].x + 67, enemies2[i].y + 35, 1, 23, 255, 0, 40);
			drawRect(renderer, enemies2[i].x + 66, enemies2[i].y + 35, 1, 23, 138, 0, 32);
			drawRect(renderer, enemies2[i].x + 64, enemies2[i].y + 35, 2, 23, 255, 255, 1);
			drawRect(renderer, enemies2[i].x + 63, enemies2[i].y + 35, 1, 23, 215, 0, 39);
			drawRect(renderer, enemies2[i].x + 62, enemies2[i].y + 35, 1, 23, 242, 158, 16);
			drawRect(renderer, enemies2[i].x + 53, enemies2[i].y + 35, 9, 23, 255, 222, 3);
			drawRect(renderer, enemies2[i].x + 52, enemies2[i].y + 35, 1, 23, 255, 188, 0);
			drawRect(renderer, enemies2[i].x + 51, enemies2[i].y + 35, 1, 23, 178, 116, 0);
			drawRect(renderer, enemies2[i].x + 49, enemies2[i].y + 35, 2, 23, 83, 58, 0);
			drawRect(renderer, enemies2[i].x + 47, enemies2[i].y + 35, 2, 23, 152, 105, 0);
			drawRect(renderer, enemies2[i].x + 9, enemies2[i].y + 34, 24, 1, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 8, enemies2[i].y + 35, 1, 1, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 7, enemies2[i].y + 36, 1, 1, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 6, enemies2[i].y + 36, 1, 2, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 6, enemies2[i].y + 37, 1, 2, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 5, enemies2[i].y + 37, 1, 1, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 4, enemies2[i].y + 38, 1, 1, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 3, enemies2[i].y + 39, 1, 1, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 2, enemies2[i].y + 40, 1, 1, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 1, enemies2[i].y + 41, 1, 1, 153, 116, 0);
			drawRect(renderer, enemies2[i].x + 1, enemies2[i].y + 50, 1, 1, 169, 144, 0);
			drawRect(renderer, enemies2[i].x + 2, enemies2[i].y + 51, 1, 1, 169, 144, 0);
			drawRect(renderer, enemies2[i].x + 3, enemies2[i].y + 52, 1, 1, 169, 144, 0);
			drawRect(renderer, enemies2[i].x + 4, enemies2[i].y + 53, 1, 1, 169, 144, 0);
			drawRect(renderer, enemies2[i].x + 5, enemies2[i].y + 54, 1, 1, 184, 176, 101);
			drawRect(renderer, enemies2[i].x + 6, enemies2[i].y + 54, 1, 1, 184, 176, 101);
			drawRect(renderer, enemies2[i].x + 6, enemies2[i].y + 55, 1, 1, 184, 176, 101);
			drawRect(renderer, enemies2[i].x + 7, enemies2[i].y + 55, 1, 1, 212, 208, 0);
			drawRect(renderer, enemies2[i].x + 7, enemies2[i].y + 56, 1, 1, 184, 176, 101);
			drawRect(renderer, enemies2[i].x + 8, enemies2[i].y + 56, 1, 1, 205, 191, 44);
			drawRect(renderer, enemies2[i].x + 8, enemies2[i].y + 57, 1, 1, 184, 176, 101);
			drawRect(renderer, enemies2[i].x + 8, enemies2[i].y + 58, 19, 1, 184, 176, 101);
			drawRect(renderer, enemies2[i].x + 26, enemies2[i].y + 58, 1, 1, 208, 191, 55);
			drawRect(renderer, enemies2[i].x + 27, enemies2[i].y + 58, 1, 1, 235, 210, 61);
			drawRect(renderer, enemies2[i].x + 28, enemies2[i].y + 58, 2, 1, 81, 88, 27);
			drawRect(renderer, enemies2[i].x + 26, enemies2[i].y + 59, 4, 1, 223, 224, 228);
			drawRect(renderer, enemies2[i].x + 39, enemies2[i].y + 61, 2, 2, 108, 87, 84);
			drawRect(renderer, enemies2[i].x + 39, enemies2[i].y + 66, 2, 1, 149, 124, 102);
			drawRect(renderer, enemies2[i].x + 39, enemies2[i].y + 63, 2, 3, 245, 193, 149);
			drawRect(renderer, enemies2[i].x + 36, enemies2[i].y + 60, 3, 8, 69, 53, 50);
			drawRect(renderer, enemies2[i].x + 41, enemies2[i].y + 59, 3, 8, 69, 53, 50);
			drawRect(renderer, enemies2[i].x + 33, enemies2[i].y + 67, 14, 1, 30, 37, 30);
			drawRect(renderer, enemies2[i].x + 37, enemies2[i].y + 68, 6, 1, 29, 23, 6);
			drawRect(renderer, enemies2[i].x + 35, enemies2[i].y + 21, 10, 18, 255, 168, 7);
			drawRect(renderer, enemies2[i].x + 37, enemies2[i].y + 28, 6, 10, 255, 255, 15);
			drawRect(renderer, enemies2[i].x + 37, enemies2[i].y + 44, 6, 8, 100, 255, 255);
			drawRect(renderer, enemies2[i].x + 27, enemies2[i].y + 12, 26, 7, 214, 117, 13);
			drawRect(renderer, enemies2[i].x + 27, enemies2[i].y + 11, 26, 1 , 171, 135, 109);
			drawRect(renderer, enemies2[i].x + 38, enemies2[i].y + 8, 4, 3, 229, 228, 229); 
			drawRect(renderer, enemies2[i].x + 39, enemies2[i].y + 9, 2, 2, 225, 167, 0);
			drawRect(renderer, enemies2[i].x + 31, enemies2[i].y +13, 19, 1, 81, 52, 17);
			drawRect(renderer, enemies2[i].x + 34, enemies2[i].y + 14, 4, 3, 55, 17, 5);
			drawRect(renderer, enemies2[i].x + 42, enemies2[i].y + 14, 3,3, 59, 23, 5);
			drawRect(renderer, enemies2[i].x + 36, enemies2[i].y +54, 3, 3, 100, 255, 255);
			drawRect(renderer, enemies2[i].x + 41, enemies2[i].y + 54, 3, 3, 57, 255, 255);
			drawRect(renderer, enemies2[i].x + 38, enemies2[i].y + 69,4, 2, 217, 214, 1);
			drawRect(renderer, enemies2[i].x + 37, enemies2[i].y + 71,6, 1, 235, 236, 101);
			drawRect(renderer, enemies2[i].x + 30, enemies2[i].y + 60, 1, 4, 223, 224, 228);
			drawRect(renderer, enemies2[i].x + 31, enemies2[i].y + 63, 1, 3, 223, 224, 228); 
			drawRect(renderer, enemies2[i].x + 33, enemies2[i].y + 68, 4, 1, 223, 224, 228); 
			drawRect(renderer, enemies2[i].x + 43, enemies2[i].y + 68, 5, 1, 223, 224, 228);
			drawRect(renderer, enemies2[i].x + 49, enemies2[i].y + 60, 1, 4, 223, 224, 228);
			drawRect(renderer, enemies2[i].x + 48, enemies2[i].y + 63, 1, 3, 223, 224, 228);
			drawRect(renderer, enemies2[i].x + 50, enemies2[i].y + 59, 4, 1, 223, 224, 228);
			drawRect(renderer, enemies2[i].x + 32, enemies2[i].y + 52, 16, 1, 160, 200, 98);
			drawRect(renderer, enemies2[i].x + 33, enemies2[i].y + 42, 13, 2, 82, 100, 69);
			drawRect(renderer, enemies2[i].x + 35, enemies2[i].y + 42, 1, 12, 119, 97, 19);
			drawRect(renderer, enemies2[i].x + 44, enemies2[i].y + 43, 1, 14, 119, 97, 19);
			drawRect(renderer, enemies2[i].x + 33, enemies2[i].y + 32, 14, 2, 255, 208, 6);
			drawRect(renderer, enemies2[i].x + 47, enemies2[i].y + 22, 1, 10, 169, 171, 171);
			drawRect(renderer, enemies2[i].x + 32, enemies2[i].y + 22, 1, 9, 169, 171, 171);
			drawRect(renderer, enemies2[i].x + 47, enemies2[i].y + 15, 5, 4, 241, 141, 15);
			drawRect(renderer, enemies2[i].x + 33, enemies2[i].y + 32, 14, 2, 255, 208, 6);
			}
	}
}

// 处理用户输入的函数，根据SDL事件来更新玩家和子弹的状态
void handleInput(SDL_Event* e) {
	// 检查事件类型是否为键盘按下
	if (e->type == SDL_KEYDOWN) {
		// 根据按下的键来执行相应的操作
		switch (e->key.keysym.sym) {
			// 左移或A键按下，玩家向左移动
		case SDLK_a: case SDLK_LEFT: player.x -= PLAYER_SIZE / 3; break;
			// 右移或D键按下，玩家向右移动
		case SDLK_d: case SDLK_RIGHT: player.x += PLAYER_SIZE / 3; break;
			// 上移或W键按下，玩家向上移动
		case SDLK_w: case SDLK_UP: player.y -= PLAYER_SIZE / 3; break;
			// 下移或S键按下，玩家向下移动
		case SDLK_s: case SDLK_DOWN: player.y += PLAYER_SIZE / 3; break;
			// 空格键按下，发射子弹
		case SDLK_SPACE:
			if (bulletCount < MAX_BULLET_COUNT) {
				// 设置子弹的位置在玩家中心偏左
				bullets[bulletCount].x = player.x + PLAYER_SIZE / 2 - BULLET_SIZE / 2;
				bullets[bulletCount].y = player.y;
				bullets[bulletCount].isActive = true;
				++bulletCount; // 增加子弹计数
			}
			break;
			// ESC键按下，切换游戏暂停状态
		case SDLK_ESCAPE:
			paused = !paused; // 切换暂停状态
			if (paused)
				std::cout << "得分为:" << score << std::endl;
			break;
		}
		// 确保玩家不会移出屏幕边界
		player.x = clamp(player.x, 0, SCREEN_WIDTH - PLAYER_SIZE);
		player.y = clamp(player.y, 0, SCREEN_HEIGHT - PLAYER_SIZE);
	}
	// 处理鼠标移动事件
	if (e->type == SDL_MOUSEMOTION) {
		int mouseX, mouseY;
		// 获取当前鼠标位置
		SDL_GetMouseState(&mouseX, &mouseY);
		// 根据鼠标位置更新玩家位置，并确保不会移出屏幕边界
		player.x = clamp(mouseX - PLAYER_SIZE / 2, 0, SCREEN_WIDTH - PLAYER_SIZE);
		player.y = clamp(mouseY - PLAYER_SIZE / 2, 0, SCREEN_HEIGHT - PLAYER_SIZE);
	}
}

// 检查两个矩形是否碰撞
bool checkCollision(const SDL_Rect& a, const SDL_Rect& b) {
	return !(a.x + a.w <= b.x || a.x >= b.x + b.w || a.y + a.h <= b.y || a.y >= b.y + b.h);
}

int main(int argc, char* args[]) {
	// 初始化SDL环境，如果失败则打印错误信息并退出程序
	if (!init()) {
		printf("Failed to initialize!\n");
		return -1;
	}

	bool quit = false; // 控制游戏循环退出的标志
	SDL_Event e; // SDL事件对象，用于接收用户输入和其他事件
	srand(time(nullptr)); // 初始化随机数生成器

	// 设置玩家初始位置
	player.x = SCREEN_WIDTH / 2 - PLAYER_SIZE / 2; // 玩家x坐标位于屏幕中间偏左
	player.y = SCREEN_HEIGHT - PLAYER_SIZE; // 玩家y坐标位于屏幕底部

	// 初始化时间点，用于控制敌人生成、子弹发射和得分更新
	auto lastSpawnTime1 = std::chrono::steady_clock::now();
	auto lastSpawnTime2 = std::chrono::steady_clock::now();
	auto lastBulletFireTime = std::chrono::steady_clock::now();
	auto lastScoreUpdateTime = std::chrono::steady_clock::now();

	// 记录上次打印分数的时间
	auto lastScorePrintTime = std::chrono::steady_clock::now();

	// 游戏主循环，直到用户退出或游戏结束
	while (!quit && !gameover) {
		// 检查并处理所有事件
		while (SDL_PollEvent(&e) != 0) {
			if (e.type == SDL_QUIT) quit = true; // 如果接收到退出事件，设置退出标志
			else handleInput(&e); // 处理其他输入事件
		}
		if (!paused) {
			// 设置渲染颜色为黑色，并清除屏幕
			SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 255);
			SDL_RenderClear(gRenderer);

			

			drawPlayer(gRenderer);// 绘制玩家飞船
			drawEnemies1(gRenderer);// 绘制所有敌人1
			drawEnemies2(gRenderer);// 绘制所有敌人2
			drawScoreBar(gRenderer);// 绘制分数条

			// 绘制所有激活的子弹
			for (int i = 0; i < bulletCount; ++i) {
				if (bullets[i].isActive) {
					drawBullet(gRenderer, bullets[i]);
				}
			}

			// 更新屏幕显示
			SDL_RenderPresent(gRenderer);
			// 延迟一小段时间，控制游戏帧率
			SDL_Delay(8);

			// 获取当前时间点
			auto currentTime = std::chrono::steady_clock::now();
			// 计算从上次生成敌人1到现在的时间差
			std::chrono::duration<float> elapsedTime = currentTime - lastSpawnTime1;
			// 如果敌人1数量未达到上限，并且时间差大于等于预设的生成间隔，则生成新的敌人1
			if (enemy1Count < MAX_ENEMY1_COUNT && elapsedTime.count() >= ENEMY1_INTERVAL_SEC) {
				lastSpawnTime1 = currentTime; // 更新上次生成敌人1的时间
				enemies1[enemy1Count].x = rand() % (SCREEN_WIDTH - ENEMY1_SIZE); // 随机设置敌人1的x坐标
				enemies1[enemy1Count].y = 0; // 设置敌人1的y坐标为屏幕顶部
				enemies1[enemy1Count].isActive = true; // 设置敌人1为激活状态
				enemies1[enemy1Count].hitCount = 0; // 初始化敌人1的命中计数
				++enemy1Count; // 增加敌人1数量计数
			}
			// 计算从上次生成敌人2到现在的时间差
			elapsedTime = currentTime - lastSpawnTime2;
			// 如果敌人2数量未达到上限，并且时间差大于等于预设的生成间隔，则生成新的敌人2
			if (enemy2Count < MAX_ENEMY2_COUNT && elapsedTime.count() >= ENEMY2_INTERVAL_SEC) {
				lastSpawnTime2 = currentTime; // 更新上次生成敌人2的时间
				enemies2[enemy2Count].x = rand() % (SCREEN_WIDTH - ENEMY2_SIZE); // 随机设置敌人2的x坐标
				enemies2[enemy2Count].y = 0; // 设置敌人2的y坐标为屏幕顶部
				enemies2[enemy2Count].isActive = true; // 设置敌人2为激活状态
				enemies2[enemy2Count].hitCount = 0; // 初始化敌人2的命中计数
				++enemy2Count; // 增加敌人2         数量计数
			}



			// 计算从上次发射子弹到现在的时间差
			elapsedTime = currentTime - lastBulletFireTime;
			// 如果时间差大于等于预设的发射间隔，则发射新的子弹
			if (elapsedTime.count() >= BULLET_FIRE_INTERVAL_SEC) {
				lastBulletFireTime = currentTime; // 更新上次发射子弹的时间
				for (int i = 0; i < 4; ++i) { // 尝试发射4颗子弹
					if (bulletCount < MAX_BULLET_COUNT) { // 如果子弹数量未达到上限
						bullets[bulletCount].x = player.x + PLAYER_SIZE / 2 - BULLET_SIZE / 2; // 设置子弹的x坐标为玩家中心偏左
						bullets[bulletCount].y = player.y; // 设置子弹的y坐标为玩家底部
						bullets[bulletCount].isActive = true; // 设置子弹为激活状态
						++bulletCount; // 增加子弹数量计数
					}
				}
			}

			// 更新所有激活的敌人1的位置
			for (int i = 0; i < enemy1Count; ++i) {
				if (enemies1[i].isActive) {
					enemies1[i].y += ENEMY1_SPEED; // 敌人向下移动
					if (enemies1[i].y > SCREEN_HEIGHT) { // 如果敌人超出屏幕底部
						enemies1[i].isActive = false; // 设置敌人为非激活状态
					}
				}
			}

			// 更新所有激活的敌人2的位置
			for (int i = 0; i < enemy2Count; ++i) {
				if (enemies2[i].isActive) {
					enemies2[i].y += ENEMY2_SPEED; // 敌人向下移动
					if (enemies2[i].y > SCREEN_HEIGHT) { // 如果敌人超出屏幕底部
						enemies2[i].isActive = false; // 设置敌人为非激活状态
					}
				}
			}

			// 更新所有激活的子弹的位置
			for (int i = 0; i < bulletCount; ++i) {
				if (bullets[i].isActive) {
					bullets[i].y -= BULLET_SPEED; // 子弹向上移动
					if (bullets[i].y < 0) { // 如果子弹超出屏幕顶部
						bullets[i].isActive = false; // 设置子弹为非激活状态
					}
				}
			}

			// 检查所有激活的子弹与所有激活的敌人1之间的碰撞
			for (int i = 0; i < bulletCount; ++i) {
				if (bullets[i].isActive) {
					for (int j = 0; j < enemy1Count; ++j) {
						if (enemies1[j].isActive) {
							SDL_Rect bulletRect = { bullets[i].x, bullets[i].y, BULLET_SIZE, BULLET_SIZE };
							SDL_Rect enemy1Rect = { enemies1[j].x, enemies1[j].y, ENEMY1_SIZE, ENEMY1_SIZE };
							if (checkCollision(bulletRect, enemy1Rect)) { // 如果子弹与敌人1发生碰撞
								enemies1[j].hitCount++; // 增加敌人1的命中计数
								if (enemies1[j].hitCount >= 8) { // 如果敌人1被击中两次
									enemies1[j].isActive = false; // 设置敌人1为非激活状态
									score += 20; // 增加得分
								}
								bullets[i].isActive = false; // 确保子弹在碰撞后被设置为非活动状态
							}
						}
					}
				}
			}

			// 检查所有激活的子弹与所有激活的敌人2之间的碰撞
			for (int i = 0; i < bulletCount; ++i) {
				if (bullets[i].isActive) {
					for (int j = 0; j < enemy2Count; ++j) {
						if (enemies2[j].isActive) {
							SDL_Rect bulletRect = { bullets[i].x, bullets[i].y, BULLET_SIZE, BULLET_SIZE };
							SDL_Rect enemy2Rect = { enemies2[j].x, enemies2[j].y, ENEMY2_SIZE, ENEMY2_SIZE };
							if (checkCollision(bulletRect, enemy2Rect)) { // 如果子弹与敌人2发生碰撞
								enemies2[j].hitCount++; // 增加敌人2的命中计数
								if (enemies2[j].hitCount >= 32) { // 如果敌人2被击中八次
									enemies2[j].isActive = false; // 设置敌人2为非激活状态
									score += 30; // 增加得分
								}
								bullets[i].isActive = false; // 确保子弹在碰撞后被设置为非活动状态
							}
						}
					}
				}
			}

			// 检查所有激活的敌人1与玩家之间的碰撞
			for (int i = 0; i < enemy1Count; ++i) {
				if (enemies1[i].isActive) {
					SDL_Rect playerRect = { player.x, player.y, PLAYER_SIZE, PLAYER_SIZE };
					SDL_Rect enemy1Rect = { enemies1[i].x, enemies1[i].y, ENEMY1_SIZE, ENEMY1_SIZE };
					if (checkCollision(playerRect, enemy1Rect)) { // 如果敌人1与玩家发生碰撞
						gameover = true; // 设置游戏结束标志
						break;
					}
				}
			}

			// 检查所有激活的敌人2与玩家之间的碰撞
			for (int i = 0; i < enemy2Count; ++i) {
				if (enemies2[i].isActive) {
					SDL_Rect playerRect = { player.x, player.y, PLAYER_SIZE, PLAYER_SIZE };
					SDL_Rect enemy2Rect = { enemies2[i].x, enemies2[i].y, ENEMY2_SIZE, ENEMY2_SIZE };
					if (checkCollision(playerRect, enemy2Rect)) { // 如果敌人2与玩家发生碰撞
						gameover = true; // 设置游戏结束标志
						break;
					}
				}
			}

			// 计算从上次更新得分到现在的时间差
			elapsedTime = currentTime - lastScoreUpdateTime;
			// 如果时间差大于等于0.3秒，则更新得分
			if (elapsedTime.count() >= 0.3f) {
				score += 1; // 增加得分
				lastScoreUpdateTime = currentTime; // 更新上次更新得分的时间
			}

			/*更新为按下ESC键打印当前得分，舍弃下面每十秒更新分数的部分
			// 计算从上次打印分数到现在的时间差
			elapsedTime = currentTime - lastScorePrintTime;
			// 如果时间差大于等于10秒，则打印分数
			if (elapsedTime.count() >= 10.0f) {
				std::cout << "得分为:" << score << std::endl;
				lastScorePrintTime = currentTime; // 更新上次打印分数的时间
			}
			*/

			// 触发游戏难度的增加
			ENEMY1_SPEED = -35.00 * exp(-0.05 * (score / 1000)) + 40.00;// 增加敌人1速度
			ENEMY1_INTERVAL_SEC = 0.40 * exp(-0.30 * (score / 1000)) + 0.20;// 调整敌人1生成间隔时间
			ENEMY2_SPEED = -7.00 * exp(-0.05 * (score / 1000)) + 10.00;// 增加敌人2速度
			ENEMY2_INTERVAL_SEC = 5.00 * exp(-0.10 * (score / 1000)) + 5.00;// 调整敌人2生成间隔时间
			BULLET_FIRE_INTERVAL_SEC = 0.20 * exp(-0.30 * (score / 1000)) + 0.05;// 调整子弹发射间隔时间

			// 如果游戏结束，延迟一段时间后退出循环
			if (gameover) {
				SDL_Delay(500); // 延迟0.5秒
				quit = true;
			}
		}
	}

	std::cout << std::endl << "Game Over!" << std::endl << "得分为:" << score << std::endl;

	close();// 清理SDL资源
	return 0; // 正常退出程序
}