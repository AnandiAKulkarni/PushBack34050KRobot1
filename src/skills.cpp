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
  chassis.drive_distance(4,chassis.get_absolute_heading(),3,6); //distance 4 used to be 5 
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
  chassis.drive_distance(6);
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
  chassis.drive_distance(12);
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
  grabber_up();
  chassis.drive_distance(-5);
  set_robot_dist_pos();
  go_to_RR_high_goal(); //score remaining blue blocks in high goal
  wait(4,sec);
  chassis.drive_distance(-5);
  vex::task colorsorts3 = vex::task(color_sort);
  go_to_stack_3(); //across field
  score_low_from_low_box(); //knock stack onto bullseye
  wait(1,sec);
  chassis.drive_distance(-6);
  chassis.turn_to_angle(0);
  chassis.drive_distance(42);
  chassis.turn_to_angle(45); //go to stack 4
  score_low_from_high_box(); //score remaining red blocks in bullseye
  wait(2,sec);
  park_in_red();
}

//ORIGINAL SKILLS PATH
//   chassis.turn_to_angle(0);
//   chassis.drive_distance(20);
//   score_loader_from_low_box();
//   wait(5,seconds);
// // scores in the closest loader

//   chassis.drive_distance(-20);
//   chassis.turn_to_angle(270);
//   chassis.drive_distance(48);
//   chassis.turn_to_angle(0);
//   chassis.drive_distance(20);
//   score_loader_from_low_box();
//   wait(5,seconds);
//   //goes to the other loader and scores there
// }

// void step_3(){
//   chassis.turn_to_angle(180);
//   chassis.drive_distance(44);
//   score_high_from_high_box();
//   wait(5,seconds);
// //scores in red high

//   chassis.drive_distance(-15);
//   chassis.turn_to_angle(225);
//   chassis.drive_distance(15);
//   chassis.turn_to_angle(180);
//   chassis.drive_distance(72);
//   chassis.turn_to_angle(95);
//   chassis.drive_distance(20);
// //goes to red side and picks up a 3 block stack

//   chassis.turn_to_angle(45);
//   chassis.drive_distance(30);
// //picks up a 9 block stack

//   chassis.turn_to_angle(90);
//   chassis.drive_distance(48);
// //picks up a 9 block stack

//   chassis.turn_to_angle(135);
//   chassis.drive_distance(30);
// //picks up a 3 block stack

// }

// void step_4(){
//   chassis.turn_to_angle(90);
//   chassis.drive_distance(20);
//   score_loader_from_high_box();
//   wait(5,seconds);
// //loads one of the red side loaders

//   chassis.drive_distance(-20);
//   chassis.turn_to_angle(0);
//   chassis.drive_distance(44);
//   score_high_from_high_box();
//   wait(5,seconds);
// //scores into the blue high goal

//   chassis.drive_distance(-24);
//   chassis.turn_to_angle(270);
//   chassis.drive_distance(96);
//   chassis.turn_to_angle(180);
//   chassis.drive_distance(20);
//   score_loader_from_high_box();
//   wait(5,seconds);
// //loads the second red side loader

// }

// void step_5(){
//     chassis.drive_distance(-24);
//     chassis.turn_to_angle(90);
//     chassis.drive_distance(-48);
//     chassis.turn_to_angle(0);
//     chassis.drive_distance(-24);

// }