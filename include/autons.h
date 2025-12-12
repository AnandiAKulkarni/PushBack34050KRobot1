#pragma once
#include "JAR-Template/drive.h"

class Drive;

extern Drive chassis;

void default_constants();
int color_sort();
void intake_block_low_box();
void intake_block_high_box();
void intake_stop();
void eject();
void step_1();
void step2();
void step3();
void step4();
void step5();
void skills();
void score_low_from_low_box();
void score_mid_from_low_box();
void score_high_from_low_box();
void score_loader_from_low_box();
void score_low_from_high_box();
void score_mid_from_high_box();
void score_high_from_high_box();
void score_loader_from_high_box();
void AITest();
void go_to_red_low_goal();//
void go_to_blue_low_goal();//
void go_to_blue_mid_goal();//
void go_to_red_mid_goal();//
void kalman_test();
void park_in_red();//
void park_in_blue();//
void park_in_middle();
void go_to_RL_high_goal();//
void go_to_BR_high_goal();//
void go_to_BL_high_goal();//
void go_to_RR_high_goal();//
void go_to_RL_loader();//
void go_to_BR_loader();//
void go_to_BL_loader();//
void go_to_RR_loader();//
void grab_stack();
void store_grabber();
void turn_to_angle_pid(float angle);