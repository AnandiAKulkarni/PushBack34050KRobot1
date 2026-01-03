#include "vex.h"
#include "ai_functions.h"

extern const float skills_turn_settle_time = 150;
extern const float skills_turn_timeout = 2500;
extern const float skills_drive_settle_time = 150;

void go_to_stack_1() {
  odom_constants();
  go_to_pos(36,36,225);
  chassis.drive_distance(5,chassis.get_absolute_heading(),3,6);
}

void go_to_stack_2() {
  odom_constants();
  go_to_pos(36,-36,315);
  chassis.drive_distance(5,chassis.get_absolute_heading(),3,6);
}

void go_to_stack_3() {
  odom_constants();
  go_to_pos(-36,-36,45);
  chassis.drive_distance(5,chassis.get_absolute_heading(),3,6); 
}

//Robot leaves the park zone, turns, and drives to pick up the first stack of 3 on skills path

void step_1(){
  grabber_up();
  chassis.set_heading(90);
  chassis.drive_distance(-30);
  chassis.turn_to_angle(90);
  chassis.set_coordinates(36,0,chassis.get_absolute_heading());
  set_robot_dist_pos();
  wait(0.1,seconds);
  chassis.drive_distance(8);
  chassis.turn_to_angle(0);
  vex::task colorsorts1 = vex::task(color_sort);
  go_to_stack_1();
  pick_up_stack();
  chassis.drive_distance(10);
  chassis.drive_distance(-1);
  //second stack, 9 blocks
  chassis.turn_to_angle(150,6);
  chassis.drive_distance(50);
  grabber_up();
  go_to_stack_2();
  grab_stack();
  chassis.drive_distance(10);
  colorsorts1.stop();
}

//Robot loads both loaders on the side with the red parkzone
void step_2(){
  vex::task colorsorts2a = vex::task(color_sort);
  chassis.turn_to_angle(135,5);
  chassis.drive_distance(30,chassis.get_absolute_heading(),8,8);
  grabber_up();
  colorsorts2a.stop();
  chassis.turn_to_angle(180);
  set_robot_dist_pos();
  chassis.turn_to_angle(270);
  chassis.drive_distance(-8);
  score_high_from_low_box_slow(); //slow ver to bring blocks up on the way
  go_to_BL_high_goal();
  score_high_from_low_box();
  wait(7,sec); //scored in high
  chassis.drive_distance(-6);
  intake_stop();
  set_robot_dist_pos();
  wait(0.1,seconds);
  vex::task colorsorts2b = vex::task(color_sort);
  chassis.turn_to_angle(180);
  chassis.drive_distance(14);
  chassis.turn_to_angle(270);
  chassis.drive_distance(75, chassis.get_absolute_heading(),8,8);
  set_robot_dist_pos();
  wait(0.1, seconds);
  STATUS shouldLoadGoal = isFilledLoader();
  if (shouldLoadGoal == Unknown) { //double check
   shouldLoadGoal =  isFilledLoader();
  } 
  if (shouldLoadGoal == True) { //loader is full, move on to long goal
    chassis.drive_distance(10);
    colorsorts2b.stop();
    chassis.turn_to_angle(180);
    chassis.drive_distance(-10);
    set_robot_dist_pos();
    go_to_RL_high_goal();
    score_high_from_high_box();
  } else { //loader is empty, so fill it
    go_to_RR_loader();
    colorsorts2b.stop();
    score_loader_from_high_box();
    wait(5,sec);
    intake_stop();
  }
}

void step_3(){
  //starts at loader
  grabber_up();
  //chassis.set_coordinates(-55,-48, 270 );
  chassis.drive_distance(-5);
  set_robot_dist_pos();
  score_high_from_low_box_slow();
  go_to_RR_high_goal(); //score remaining blue blocks in high goal
  score_high_from_low_box();
  wait(4,sec);
  chassis.drive_distance(-5);
  go_to_stack_3(); //across field
  chassis.drive_distance(8);
  score_low_from_low_box(); //knock stack onto bullseye
  wait(0.5,sec);
  chassis.drive_distance(-8);
  chassis.turn_to_angle(0);
  chassis.drive_distance(42);
  chassis.turn_to_angle(45); //go to stack 4
  chassis.drive_distance(8);
  score_low_from_high_box(); //score remaining red blocks in bullseye
  chassis.drive_distance(2);
  wait(2,sec);
  park_in_red();
}