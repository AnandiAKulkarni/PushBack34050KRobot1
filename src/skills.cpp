#include "vex.h"
#include "ai_functions.h"

extern const float skills_turn_settle_time = 150;
extern const float skills_turn_timeout = 2500;
extern const float skills_drive_settle_time = 150;

void grab_stack_fast(){ //grabber goes down test for stack 2 and 3
  grabber.spin(forward,100,percent);
  chassis.drive_distance(5,chassis.get_absolute_heading(), 2.5, 2.5);
  grabber.spin(forward,50,percent);
}

void score_loader_from_high_box_skills(float p){
  HighBox.spin(reverse, 0.5*p, percent); 
  BackRoller.spin(reverse, 0.5*p, percent);
  FrontRoller.spin(forward, 0.3*p, percent);
  LoaderRoller.spin(forward, p, percent);
}

void score_high_from_low_box_skills(float p){
  Intake.spin(forward,p,percent);
  LowBox.spin(reverse,p,percent); 
  FrontRoller.spin(forward,0.7*p,percent);
  LoaderRoller.spin(reverse,p,percent);
  BackRoller.spin(forward,0.4*p,percent);
  HighBox.spin(reverse,0.1*p,percent);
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
  grab_stack_fast();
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
  grab_stack_fast(); //stack 3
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

void step_1_risky(){
  grabber.spin(reverse, 50, percent);
  chassis.set_heading(90);
  chassis.drive_distance(-25);
  chassis.turn_to_angle(90);
  chassis.set_coordinates(41, 0, chassis.get_absolute_heading());
  set_robot_dist_pos(75, 4, 4);
  wait(0.1, sec);
  chassis.drive_distance(4);
  vex::task colorsort1 = vex::task(color_sort_skills);

  // Stack 1
  go_to_pos(34, 14); 
  grab_stack_fast();
  chassis.drive_distance(13, chassis.get_absolute_heading(), 7, 6);
  chassis.turn_to_angle(180, 4);

  // Stack 2
  chassis.drive_distance(18, chassis.get_absolute_heading(), 8, 6);
  grabber.spin(reverse, 70, percent);
  go_to_pos(26, -11);
  grab_stack_fast();
  colorsort1.stop();
  intake_stop();
}

void step_2_risky(){
  vex::task colorsort2 = vex::task(color_sort_skills);
  chassis.drive_distance(9, chassis.get_absolute_heading(), 8, 6); //more forward after stack 2
  chassis.turn_to_angle(270,4); //to turn counterclockwise
  chassis.drive_distance(5, chassis.get_absolute_heading(), 12, 6);
  wait(0.8, seconds); //wait for small bot
  
  // Stack 3
  chassis.drive_distance(13,chassis.get_absolute_heading(),8,6);
  grabber.spin(reverse,60,percent);
  chassis.drive_distance(17,chassis.get_absolute_heading(),7,6);
  grab_stack_fast();
  chassis.drive_distance(35,chassis.get_absolute_heading(),8,6);
  grabber.spin(reverse,10,percent); 

  //setting pos safe for high goal
  go_to_pos(-48, -44, 180);
  wait(0.1,seconds);
  set_robot_dist_pos(24, 7, 7);
  wait(0.4,seconds);

  // Score in high goal
  go_to_RR_high_goal_skills();
  chassis.drive_distance(-1.2); //so goal doesn't jam against grabber
  wait(0.5, sec); //color sort finish
  colorsort2.stop();
  intake_stop();
  chassis.drive_stop(hold); //hold when scoring
  score_high_from_low_box_skills(100);
  LowBox.stop(); //unjam other rollers, then score
  wait(0.4,sec);
  score_high_from_low_box_skills(100);
  wait(13,sec);
  intake_stop();
}

void step_3_risky(){
  //starts at hg
  grabber.spin(reverse,10,percent);
  chassis.drive_distance(-7);
  FrontRoller.spin(reverse, 100, percent); //outtake stuck blocks
  LoaderRoller.spin(forward, 100, percent); //outtake stuck blocks
  //set pos
  chassis.turn_to_angle(270);
  wait(0.1,seconds);
  set_robot_dist_pos(68,7,7);
  wait(0.4,seconds);
  
  // Score in RR loader 
  intake_stop();
  intake_block_low_box(); //if any near loader
  go_to_RR_loader();
  score_loader_from_high_box_skills(100);
  wait(6.5,seconds);
  intake_stop();
  chassis.drive_distance(-3,chassis.get_absolute_heading(),12,6);
  set_robot_dist_pos(30,4,4);

  //parking
  intake_stop();
  score_low_from_low_box(100); //bullseye
  go_to_pos(-36,0,90);
  chassis.drive_with_voltage(-12,-12);
  wait(1.9, seconds);
  chassis.drive_stop(coast);
  intake_stop();
}

void skills_risky() {
  step_1_risky();
  step_2_risky();
  step_3_risky();
}