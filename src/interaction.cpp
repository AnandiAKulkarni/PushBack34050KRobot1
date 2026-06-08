#include "vex.h"
#include "ai_functions.h"

// AI Vision Color Descriptions
aivision::colordesc AISensor__BLUE(1, 31, 159, 192, 19, 0.42);
aivision::colordesc AISensor__RED(2, 238, 46, 43, 10, 0.15);
aivision::colordesc AISensor__YELLOW(3, 241, 186, 54, 10, 0.19);
// AI Vision Declaration and Variables
vex::aivision AISensor(PORT14, AISensor__BLUE, AISensor__RED, AISensor__YELLOW);

//Interaction

void go_to_RR_high_goal_interaction(){
  odom_constants();
  go_to_pos(-get_MAP_HG_X_ABS()-0.8,-get_MAP_HG_Y_ABS(),90);
  chassis.drive_distance(7); 
  drive_until_bump();
  chassis.drive_distance(-0.5);
}


void go_to_BR_high_goal_interaction(){
  odom_constants();
  go_to_pos(get_MAP_HG_X_ABS()-0.5,get_MAP_HG_Y_ABS()+0.7,270);
  chassis.drive_distance(7); 
  drive_until_bump();
  chassis.drive_distance(-0.5);
}



void red_interaction_aisle() {
  grabber_up();
  score_high_from_high_box(100);
  wait(3,seconds);
  chassis.drive_distance(-6);
  //int blockCounter = 0;
  vex::task colorSort = vex::task(color_sort_blue_bottom);
  wait(0.5,seconds);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  wait(0.5,seconds);
  //check if isolation ended well, if not go to mid goal
  if(!(robot_in_range(-33.5,-48, 7))) {
    go_to_RR_high_goal_interaction();
  }
  else{
    chassis.set_coordinates(-33.5,-48,90);
  }
  wait(1,sec);
  colorSort.stop();
  intake_stop();
  //score_high_from_low_box(100);
  //intake_stop();
  vex::task colorSort2 = vex::task(color_sort_blue_bottom);

  //going out to pick up blocks near the loader
  //maybe add loader if it seems important

  chassis.drive_distance(-6);
  go_to_pos(-48, -58);
  // set_robot_dist_pos(30,4,4);
  //wait(0.2,seconds);
  chassis.turn_to_angle(270);
  drive_until_bump(270);
  //chassis.drive_distance(18,chassis.get_absolute_heading(),6,6);
  wait(1.5, seconds);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);
  set_robot_dist_pos(30,4,4);
  wait(0.5, seconds);

  
  //go down the aisle
  
  //pick up blocks near the wall
  go_to_pos(-53,-48,180);
  
  drive_until_bump(180);
  wait(1,seconds);
  chassis.drive_distance(-12);
  chassis.turn_to_angle(90);
  set_robot_dist_pos(40,4,4);
  wait(0.5, seconds);
  chassis.drive_distance(10);
  chassis.turn_to_angle(180);
  drive_until_bump(180);
  wait(1,seconds);
  chassis.drive_distance(-12);
  set_robot_dist_pos(50,4,4);
  wait(0.5, seconds);

  // chassis.turn_to_angle(90);
  // chassis.drive_distance(7);
  // chassis.turn_to_angle(180);
  // drive_until_bump(180);
  // wait(1,seconds);
  // chassis.drive_distance(-12);
  // set_robot_dist_pos(50,4,4);
  
  go_to_pos(-39,-62.5,90);
  chassis.drive_distance(60,90,4,4);
  wait(1,seconds);
  chassis.turn_to_angle(90);
  chassis.drive_distance(-60,90,6,6);
  chassis.turn_to_angle(270);
  drive_until_bump(180);
  wait(1, seconds);
  chassis.drive_distance(-15);
  chassis.turn_to_angle(0);
  chassis.drive_distance(10);
  set_robot_dist_pos(50,4,4);
  wait(0.5, seconds);

  //score picked up blocks in hg
  go_to_RR_high_goal_interaction();
  colorSort2.stop();
  intake_stop();
  score_high_from_high_box(100);
  chassis.drive_stop(hold);
  wait(5,seconds);
  
  //go to park
  chassis.drive_distance(-6);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  go_to_pos(-30,0,90);
  chassis.drive_stop(hold);
  wait(0.4, seconds);
  chassis.drive_with_voltage(-12,-12);
  wait(2,seconds);
  chassis.drive_stop(coast);
  intake_stop();
}

void blue_interaction_aisle(){
  grabber_up();
  score_high_from_high_box(100);
  wait(3,seconds);
  chassis.drive_distance(-6);
  //int blockCounter = 0;
  vex::task colorSort = vex::task(color_sort_red_bottom);
  wait(0.5,seconds);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  wait(0.5,seconds);
  //check if isolation ended well, if not go to mid goal
  if(!(robot_in_range(34,48, 6))) {
    go_to_BR_high_goal_interaction();
  }
  else{
    chassis.set_coordinates(34,48,270);
  }
  wait(1,sec);
  colorSort.stop();
  intake_stop();
  //score_high_from_low_box(100);
  //intake_stop();
  vex::task colorSort2 = vex::task(color_sort_red_bottom);

  //going out to pick up blocks near the loader
  //maybe add loader if it seems important

  chassis.drive_distance(-6);
  go_to_pos(48, 58);
  // set_robot_dist_pos(30,4,4);
  //wait(0.2,seconds);
  chassis.turn_to_angle(90);
  drive_until_bump(90);
  //chassis.drive_distance(18,chassis.get_absolute_heading(),6,6);
  wait(1.5, seconds);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);
  set_robot_dist_pos(30,4,4);

  
  //go down the aisle
  
  //pick up blocks near the wall
  go_to_pos(53,48,0);
  
  drive_until_bump(0);
  wait(1,seconds);
  chassis.drive_distance(-12);
  chassis.turn_to_angle(270);
  set_robot_dist_pos(40,4,4);
  chassis.drive_distance(10);
  chassis.turn_to_angle(0);
  drive_until_bump(0);
  wait(1,seconds);
  chassis.drive_distance(-12);
  set_robot_dist_pos(50,4,4);
  // chassis.turn_to_angle(90);
  // chassis.drive_distance(7);
  // chassis.turn_to_angle(180);
  // drive_until_bump(180);
  // wait(1,seconds);
  // chassis.drive_distance(-12);
  // set_robot_dist_pos(50,4,4);
  
  go_to_pos(39,62.5,270);
  chassis.drive_distance(60,270,4,4);
  wait(1,seconds);
  chassis.turn_to_angle(270);
  chassis.drive_distance(-60,270,6,6);
  chassis.turn_to_angle(90);
  drive_until_bump(90);
  wait(1, seconds);
  chassis.drive_distance(-10);
  chassis.turn_to_angle(180);
  chassis.drive_distance(10);
  set_robot_dist_pos(50,4,4);

  //score picked up blocks in hg
  go_to_BR_high_goal_interaction();
  colorSort2.stop();
  intake_stop();
  score_high_from_high_box(100);
  chassis.drive_stop(hold);
  wait(5,seconds);
  
  //go to park
  chassis.drive_distance(-6);
  go_to_pos(30,0,270);
  chassis.drive_with_voltage(-12,-12);
  wait(2,seconds);
  chassis.drive_stop(coast);
  intake_stop();
}

void red_interaction_score_park(){
  grabber_up();
  int blockCounter = 0;
  vex::task colorSort = vex::task(color_sort_red_bottom);
  wait(0.5,seconds);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  wait(0.5,seconds);
  //check if isolation ended well, if not go to mid goal
  if(!(robot_in_range(-34,-48, 10))) {
    // Brain.Screen.clearScreen();
    // Brain.Screen.printAt(5,20, "Not in correct position");
    // wait(1, seconds);
    go_to_RR_high_goal_interaction();
    
  }
  else{
    // Brain.Screen.clearScreen();
    // Brain.Screen.printAt(5,40, "In correct position");
    // wait(1, seconds);
    chassis.set_coordinates(-34,-48,90);
    
  }
  wait(1,sec);
  colorSort.stop();
  intake_stop();
  score_high_from_low_box(100);
  wait(5,seconds);
  intake_stop();
  //park
  chassis.drive_distance(-6);
  go_to_pos(-30,0,90);
  chassis.drive_with_voltage(-12,-12);
  wait(3,seconds);
  chassis.drive_stop(coast);
  intake_stop();
}

void blue_interaction_score_park(){
  grabber_up();
  int blockCounter = 0;
  vex::task colorSort = vex::task(color_sort_blue_bottom);
  wait(0.5,seconds);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  wait(0.5,seconds);
  //check if isolation ended well, if not go to mid goal
  if(!(robot_in_range(34,48, 4))) {
    go_to_BR_high_goal_interaction();
  }
  else{
    chassis.set_coordinates(34,48,270);
  }
  wait(1,sec);
  colorSort.stop();
  intake_stop();
  score_high_from_low_box(100);
  wait(5,seconds);
  intake_stop();
  vex::task colorSort2 = vex::task(color_sort_blue_bottom);

  //park
  chassis.drive_distance(-6);
  go_to_pos(30,0,270);
  chassis.drive_with_voltage(-12,-12);
  wait(3,seconds);
  chassis.drive_stop(coast);
  intake_stop();
}

void blue_interaction_park_asap(){
  score_high_from_high_box_isolation();
  grabber.spin(reverse,60,percent);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  wait(0.1,seconds);
  //check if isolation ended well, if not go to mid goal
  if(!(robot_in_range(33.5,48, 10))) {
    go_to_BR_high_goal_interaction();
  }
  else{
    chassis.set_coordinates(33.5,48,270);
  }
  wait(0.1,sec);
  intake_stop();
  //park
  chassis.drive_distance(-6);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  go_to_pos(36,0,270);
  grabber.spin(reverse,5,percent);
  chassis.drive_stop(hold);
  wait(0.4, seconds);
  chassis.drive_with_voltage(-12,-12);
  wait(2,seconds);
  chassis.drive_stop(coast);
  intake_stop();
}

void red_interaction_park_asap(){
  score_high_from_high_box_isolation();
  grabber.spin(reverse,60,percent);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  wait(0.1,seconds);
  //check if isolation ended well, if not go to mid goal
  if(!(robot_in_range(-33.5,-48, 10))) {
    go_to_RR_high_goal_interaction();
    Controller.rumble("-");
  }
  else{
    chassis.set_coordinates(-33.5,-48, 90);
  }
  wait(0.1,sec);
  intake_stop();
  // score_high_from_low_box(100);
  // wait(5,seconds);
  // intake_stop();
  //park
  chassis.drive_distance(-6);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  go_to_pos(-36,0,90);
  grabber.spin(reverse,5,percent);
  chassis.drive_stop(hold);
  wait(0.4, seconds);
  chassis.drive_with_voltage(-12,-12);
  wait(2,seconds);
  chassis.drive_stop(coast);
  intake_stop();
}

void red_interaction_corner() { //probably wont use
  grabber_up();
  score_high_from_high_box(100);
  wait(3,seconds);
  chassis.drive_distance(-6);
  //int blockCounter = 0;
  vex::task colorSort = vex::task(color_sort_blue_bottom);
  wait(0.5,seconds);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  wait(0.5,seconds);
  //check if isolation ended well, if not go to mid goal
  if(!(robot_in_range(-34,-48, 3))) {
    go_to_RR_high_goal_interaction();
  }
  else{
  set_robot_dist_pos(50, 3, 3);
  wait(10,sec);  
}
  
  
  
  colorSort.stop();
  intake_stop();
  //score_high_from_low_box(100);
  //intake_stop();
  vex::task colorSort2 = vex::task(color_sort_blue_bottom);
  chassis.drive_distance(-6);


  //going out to pick up blocks near the loader
  //maybe add loader if it seems important
  //go down the aisle
  
  //pick up blocks near the wall
  go_to_pos(-48,-48,225);
  set_robot_dist_pos(1, 1, 1);
  wait(10,sec);
  chassis.drive_distance(34);
  chassis.drive_distance(-5);
  chassis.drive_distance(3);
  wait(2, seconds);
  
  // drive_until_bump(180);
  // wait(1,seconds);
  // chassis.turn_to_angle(250);
  // // chassis.drive_distance(-12);
  // // chassis.turn_to_angle(90);
  // // set_robot_dist_pos(40,4,4);
  // // chassis.drive_distance(8);
  // // chassis.turn_to_angle(180);
  // drive_until_bump(180);
  // wait(1,seconds);
  // chassis.drive_distance(-15);
  // set_robot_dist_pos(50,4,4);
  

  // //chassis.drive_distance(-6);
  // go_to_pos(-48, -63);
  // // set_robot_dist_pos(30,4,4);
  // //wait(0.2,seconds);
  // chassis.turn_to_angle(270);
  // chassis.drive_distance(7);
  //chassis.drive_distance(18,chassis.get_absolute_heading(),6,6);
  // wait(2, seconds);
  // chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);
  // chassis.turn_to_angle(0);
  // chassis.drive_distance(10);
   set_robot_dist_pos(50,4,4);
  
  

  //score picked up blocks in hg
  go_to_RR_high_goal_interaction();
  colorSort2.stop();
  intake_stop();
  score_high_from_high_box(100);
  chassis.drive_stop(hold);
  wait(5,seconds);
  
  //go to park
  chassis.drive_distance(-6);
  go_to_pos(-30,0,90);
  chassis.drive_with_voltage(-12,-12);
  wait(2,seconds);
  chassis.drive_stop(coast);
  intake_stop();
}
