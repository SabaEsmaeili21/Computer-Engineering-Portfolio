#include<stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>  
#define LOWER_BOUND1 0 
#define UPPER_BOUND1 24
#define LOWER_BOUND2 85
#define UPPER_BOUND2 111
#define Py 19
#define g 0.4
#define Pi 3.14159265358

int initial_x_position(int lowerbound1, int upperbound1, int lowerbound2, int upperbound2);
void placeTank1(int px, int py);
void PlaceTank2(int px, int py);
void Status(int healthTank1, int healthTank2);
void updateTankposition(int move, int player);
int readMove(int player);
int calculatePower(int power);
void updateBulletPosition(float t, double ang, int power, int X0, int Y0);
void printfGround();
