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
void kalman_test();
void go_to_red_low_goal();
void go_to_blue_low_goal();
void go_to_blue_mid_goal();
void go_to_red_mid_goal();