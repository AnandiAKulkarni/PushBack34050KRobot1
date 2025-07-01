#pragma once
#include "JAR-Template/drive.h"

class Drive;

extern Drive chassis;

void default_constants();

void drive_test();
void turn_test();
void swing_test();
void full_test();
void odom_test();
void tank_odom_test();
void intake_block_in();
void intake_stop();
void scoreInMiddle();
void scoreInHigh();
void scoreInLow();
void go_to_close_low_goal();
void go_to_close_mid_goal();
void kalman_test();