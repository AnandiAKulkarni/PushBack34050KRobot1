#include "vex.h"
#include "ai_functions.h"

/**
 * Sets constants to be more effective for odom movements.
 * For functions like drive_to_point(), it's often better to have
 * a slower max_voltage and greater settle_error than you would otherwise.
 */

void odom_constants(){
  default_constants();
  chassis.heading_max_voltage = 10;
  chassis.drive_max_voltage = 8;
  chassis.drive_settle_error = 3;
  chassis.boomerang_lead = .5;
  chassis.drive_min_voltage = 0;
}

void grab_stack(){ //grabber goes down
  grabber.spin(forward,90,percent);
  wait(.8,sec);
  grabber.spin(forward,20,percent);
}
void grabber_up(){
  grabber.spin(reverse,60,percent);
  wait(.8,sec);
  grabber.spin(reverse,5,percent);
}

//Intake and scoring functions
void intake_block_high_box(){
  Intake.spin(forward);
  LowBox.spin(reverse);
  BackRoller.spin(forward);
  FrontRoller.spin(forward);
  HighBox.spin(forward);
}

void intake_block_low_box(){
  Intake.spin(forward);
  LowBox.spin(forward);
}

void intake_stop(){
  BackRoller.stop(coast);
  Intake.stop(coast);
  FrontRoller.stop(coast);
  LoaderRoller.stop(coast);
  HighBox.stop(coast);
  LowBox.stop(coast);
}

void score_low_from_low_box(){
  Intake.spin(reverse);
  LowBox.spin(reverse);
}

void score_mid_from_low_box(){
  Intake.spin(forward);
  LowBox.spin(reverse);
  BackRoller.spin(forward);
  FrontRoller.spin(reverse);
}

void score_high_from_low_box(){
  Intake.spin(forward);
  LowBox.spin(reverse); 
  FrontRoller.spin(forward);
  LoaderRoller.spin(reverse);
}

void score_loader_from_low_box(){
  Intake.spin(forward);
  LowBox.spin(reverse);
  BackRoller.spin(forward);
  FrontRoller.spin(forward, 50, percent);
  LoaderRoller.spin(forward);
  HighBox.spin(reverse);
}

void score_low_from_high_box(){
  Intake.spin(reverse);
  HighBox.spin(reverse);
  BackRoller.spin(reverse);
  FrontRoller.spin(reverse);
}

void score_mid_from_high_box(){
  Intake.spin(forward);
  HighBox.spin(reverse);
  BackRoller.spin(reverse);
  FrontRoller.spin(reverse);
}

void score_high_from_high_box(){
  Intake.spin(forward);
  HighBox.spin(reverse);
  FrontRoller.spin(forward);
  LoaderRoller.spin(reverse);
}

void score_loader_from_high_box(){
  Intake.spin(forward);
  HighBox.spin(reverse, 50, percent); 
  BackRoller.spin(reverse, 50, percent);
  FrontRoller.spin(forward, 50, percent);
  LoaderRoller.spin(forward);
}

void eject(){
  Intake.spin(forward);
  FrontRoller.spin(reverse);
  BackRoller.spin(forward);
}


//Go to location functions 

void park_in_red(){

}

void park_in_blue(){

}

void go_to_BL_loader(){
  moveToPosition(1710, -1200, 90);
}

void go_to_RR_loader(){
  moveToPosition(-1710, -1200, 270);
}

void go_to_RL_loader(){
  moveToPosition(-1710, 1200, 270);
}

void go_to_BR_loader(){
  moveToPosition(1710, 1200, 90);
}

void go_to_BR_high_goal(){
  chassis.turn_to_point(650, 1200);
  chassis.drive_to_point(650, 1200);
  goToGoal();
}

void go_to_BL_high_goal(){
  chassis.turn_to_point(650, -1200);
  chassis.drive_to_point(650,-1200);
  goToGoal();
}

void go_to_RR_high_goal(){
  chassis.turn_to_point(650, 1200);
  chassis.drive_to_point(650,1200);
  goToGoal();
}

void go_to_RL_high_goal(){
  chassis.turn_to_point(-650, 1200);
  chassis.drive_to_point(-650,1200);
  goToGoal();
}
void go_to_red_mid_goal(){
  odom_constants();
//chassis.set_coordinates(chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading());
  // chassis.turn_to_point(24, 24);
  chassis.drive_to_point(-18,-24);
  chassis.turn_to_angle(45);
  chassis.drive_distance(14); 
  goToGoal();
}

void go_to_blue_mid_goal(){
  odom_constants();
//chassis.set_coordinates(chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading());
  chassis.drive_to_point(18,24);
  chassis.turn_to_angle(225);
  chassis.drive_distance(14);
}

void go_to_red_low_goal(){
  odom_constants();
//chassis.set_coordinates(chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading());
  chassis.drive_to_point(-24, 24);//values to tune for kalman
  chassis.turn_to_angle(135); //+180 GPS Heading
  chassis.drive_distance(12); //tested one
  
}
void go_to_blue_low_goal(){
  odom_constants();
// chassis.set_coordinates(chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading());
  chassis.drive_to_point(24,-24);//values to tune for kalman
  chassis.turn_to_angle(315);//+180 GPS Heading
  chassis.drive_distance(12); //tested
}

void go_to_pos(float x, float y, float heading){
  chassis.turn_to_point(x,y);
  chassis.drive_distance(hypot(x-chassis.get_kalman_x_pos(),y-chassis.get_kalman_y_pos()));
  chassis.turn_to_angle(heading);
}

<<<<<<< HEAD
//auto intakes, make sure to not change intake during this
int color_sort(){
  while(true){
  if ((VisionSensor.isNearObject() && VisionSensor.hue() > 200 && VisionSensor.hue() < 240)){
    Intake.spin(forward,100,percent);
=======
int color_sort(){
  while(true){
  if ((VisionSensor.isNearObject() && VisionSensor.hue() > 200 && VisionSensor.hue() < 240)){
    Intake.spin(forward,80,percent);
>>>>>>> f772af7db32a31247f1489453953240e4d245113
    LowBox.spin(forward,100,percent);
    BackRoller.spin(forward);
    FrontRoller.spin(forward);
    HighBox.spin(forward);
<<<<<<< HEAD
    wait(0.2,sec);

=======
    //wait(0.5,sec);

  }
  else {
    Intake.spin(forward,100,percent);
    LowBox.stop(coast);
    BackRoller.spin(forward);
    FrontRoller.spin(forward);
    HighBox.spin(forward);
>>>>>>> f772af7db32a31247f1489453953240e4d245113
  }
  else {
    Intake.spin(forward,100,percent);
    LowBox.spin(forward,3,percent);
    BackRoller.spin(forward);
    FrontRoller.spin(forward);
    HighBox.spin(forward);
  }
  wait(5,msec);
}
  return 0;
}
  void pick_up_stack(){
  //intake_block_low_box();
  grab_stack();
  //vex:: task color_sort= task(color_sort);
  chassis.drive_distance(2);
}