#include "vex.h"
#include "ai_functions.h"

extern const float skills_turn_settle_time = 150;
extern const float skills_turn_timeout = 2500;
extern const float skills_drive_settle_time = 150;

void grab_stack_testing(){ //grabber goes down test for stack 2 and 3
  grabber.spin(forward,100,percent);
  chassis.drive_distance(5,chassis.get_absolute_heading(), 2.5, 2.5);
  grabber.spin(forward,90,percent);
}

void go_to_stack_1() {
  odom_constants();
  go_to_pos(38,38,225);
  chassis.drive_distance(6,chassis.get_absolute_heading(),4,6);
}

void go_to_stack_2() {
  odom_constants();
  go_to_pos(36,-36,315);
  chassis.drive_distance(4.7,chassis.get_absolute_heading(),4,6);
}

void go_to_stack_3() {
  chassis.drive_distance(10,chassis.get_absolute_heading(),4,6); 
}

//Robot leaves the park zone, turns, and drives to pick up the first stack of 3 on skills path
void step_1(){
  grabber_up();
  chassis.set_heading(90);
  chassis.drive_distance(-25);
  chassis.turn_to_angle(90);
  chassis.set_coordinates(41,0,chassis.get_absolute_heading());
  set_robot_dist_pos(75,3,3);
  wait(0.1,sec);
  chassis.drive_distance(4);
  //chassis.turn_to_angle(0);
  vex::task colorsorts1 = vex::task(color_sort_blue_bottom);
  go_to_stack_1();
  pick_up_stack();
  chassis.drive_distance(10);
  chassis.drive_distance(-1);
  //second stack, 9 blocks
  chassis.turn_to_angle(150,6);
  chassis.drive_distance(50);
  grabber.spin(reverse,50,percent);
  //grabber_up();
  go_to_stack_2();
  grab_stack_testing();
  chassis.drive_distance(10);
  colorsorts1.stop();
  intake_stop();
} 

void step_2(){
  vex::task colorsorts2 = vex::task(color_sort_blue_bottom);
  chassis.turn_to_angle(270,6); //to turn counterclockwise
  chassis.drive_distance(20,chassis.get_absolute_heading(),8,6);
  grabber.spin(reverse,60,percent);
  chassis.drive_distance(15,chassis.get_absolute_heading(),8,6);
  grab_stack_testing(); //stack 3
  chassis.drive_distance(33,chassis.get_absolute_heading(),6,6);
  //set_robot_dist_pos(48,7,7);
  set_robot_dist_pos(48, 55, 20, 20, 20);
  wait(0.5,seconds);
  grabber.spin(reverse,10,percent);
  go_to_RR_high_goal_skills();
  colorsorts2.stop();
  intake_stop();
  score_high_from_low_box(100);
  wait(10,sec);
  intake_stop();
}

void step_3(){
  //starts at hg
  grabber.spin(reverse,10,percent);
  //chassis.set_coordinates(-55,-48, 270 );
  chassis.drive_distance(-7);
  chassis.turn_to_angle(270);
  set_robot_dist_pos(68,7,7);
  wait(0.1,seconds);
  intake_block_low_box();
  go_to_RR_loader();
  score_loader_from_high_box(100);
  wait(6,seconds);
  chassis.drive_distance(-3);
  chassis.turn_to_angle(45);
  chassis.drive_distance(40,chassis.get_absolute_heading(),12,12);
  chassis.turn_to_angle(0);
  chassis.drive_distance(20,chassis.get_absolute_heading(),12,12);
  chassis.turn_to_angle(90);
  chassis.drive_with_voltage(-12,-12);
  wait(2, seconds);
  chassis.drive_stop(coast);
}

void skills() {
  step_1();
  step_2();
  step_3();
}

// Stack 1 (24, 24)
int grabber_task_1() {
  double targetX = 24.0;
  double targetY = 24.0;
  double tolerance = 9.0; //edit this when picking wrong
  int safety_timeout = 0; 

  // Wait for position or timeout
  while ((fabs(chassis.get_X_position() - targetX) > tolerance || 
          fabs(chassis.get_Y_position() - targetY) > tolerance) && safety_timeout < 450) { //edit this when picking wrong
    wait(5, msec);
    safety_timeout++;
  }

  grabber.spin(forward, 100, percent);
  return 0; // Task ends itself
}

// Stack 2 (24, -24)
int grabber_task_2() {
  grabber.spin(reverse, 50, percent); //grabber up
  wait(1.25, seconds);

  double targetX = 24.0;
  double targetY = -24.0;
  double tolerance = 9.0;
  int safety_timeout = 0;

  while ((fabs(chassis.get_X_position() - targetX) > tolerance || 
          fabs(chassis.get_Y_position() - targetY) > tolerance) && safety_timeout < 250) {
    wait(5, msec);
    safety_timeout++;
  }

  grabber.spin(forward, 100, percent);
  return 0; // Task ends itself
}

void step_1_risky(){
  grabber_up();
  chassis.set_heading(90);
  chassis.drive_distance(-25);
  chassis.turn_to_angle(90);
  chassis.set_coordinates(41, 0, chassis.get_absolute_heading());
  set_robot_dist_pos(75, 3, 3);
  wait(0.1, sec);
  chassis.drive_distance(4);
  
  vex::task colorsort1 = vex::task(color_sort_blue_bottom);

  // Stack 1
  vex::task grabbertask = task(grabber_task_1);
  go_to_pos(24, 24); 
  // REMOVED: grabbertask.stop() -> Let task finish itself

  chassis.drive_distance(3);
  chassis.turn_to_angle(180, 6);

  // Stack 2
  vex::task grabbertask2 = task(grabber_task_2);
  go_to_pos(24, -24);
  // REMOVED: grabbertask2.stop() Let the task finish itself!

  chassis.drive_distance(2);
  colorsort1.stop();
  intake_stop();
}

void step_2_risky(){
  vex::task colorsort2 = vex::task(color_sort_blue_bottom);
  chassis.turn_to_angle(270,6); //to turn counterclockwise
  chassis.drive_distance(20,chassis.get_absolute_heading(),9,6);
  grabber.spin(reverse,60,percent);
  chassis.drive_distance(14,chassis.get_absolute_heading(),9,6);
  grab_stack_testing(); //stack 3
  chassis.drive_distance(34,chassis.get_absolute_heading(),6,6);
  //set_robot_dist_pos(48,7,7);
  set_robot_dist_pos(48, 55, 20, 20, 20);
  wait(0.1,seconds);
  grabber.spin(reverse,10,percent);
  go_to_RR_high_goal_skills();
  colorsort2.stop();
  intake_stop();
  score_high_from_low_box(100);
  wait(8,sec);
  intake_stop();
}

void step_3_risky(){
  //starts at hg
  grabber.spin(reverse,10,percent);
  //chassis.set_coordinates(-55,-48, 270 );
  chassis.drive_distance(-7,chassis.get_absolute_heading(),12,12);
  chassis.turn_to_angle(270);
  set_robot_dist_pos(68,7,7);
  wait(0.1,seconds);
  intake_block_low_box();
  go_to_RR_loader();
  score_loader_from_high_box(100);
  wait(5,seconds);
  intake_stop();
  chassis.drive_distance(-3);
  set_robot_dist_pos(30,4,4);
  chassis.turn_to_angle(20);
  chassis.drive_distance(75,chassis.get_absolute_heading(),12,12);
  go_to_RL_loader();
  score_loader_from_high_box(100);
  wait(5,seconds);
  chassis.drive_distance(-3);
  set_robot_dist_pos(30,4,4);
  //parking
  chassis.turn_to_angle(145);
  chassis.drive_distance(56,chassis.get_absolute_heading(),12,12);
  chassis.turn_to_angle(90);
  chassis.drive_with_voltage(-12,-12);
  wait(2, seconds);
  chassis.drive_stop(coast);
}

void skills_risky() {
  step_1_risky();
  step_2_risky();
  step_3_risky();
}