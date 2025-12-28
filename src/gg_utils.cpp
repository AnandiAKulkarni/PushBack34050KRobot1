#include "vex.h"
#include "ai_functions.h"
const float MAP_LOADER_Y_ABS = 48;
const float MAP_HG_Y_ABS = 48;
const float MAP_LOADER_x_ABS = 55;
const float MAP_HG_X_ABS = 36;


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
  odom_constants();
  go_to_pos(-40,0,90);
  chassis.drive_distance(-30);
}

void park_in_blue(){
  odom_constants();
  go_to_pos(40,0,90);
  chassis.drive_distance(-30);
}

void go_to_BL_loader(){
  odom_constants();
  go_to_pos(MAP_LOADER_x_ABS,-MAP_LOADER_Y_ABS,90);
  chassis.drive_distance(4.5);
}

void go_to_RR_loader(){
  odom_constants();
  go_to_pos(-MAP_LOADER_x_ABS,-MAP_LOADER_Y_ABS,270);
  chassis.drive_distance(4.5);
}

void go_to_RL_loader(){
  odom_constants();
  go_to_pos(-MAP_LOADER_x_ABS, MAP_LOADER_Y_ABS,270);
  chassis.drive_distance(4.5);
}

void go_to_BR_loader(){
  odom_constants();
  go_to_pos(MAP_LOADER_x_ABS,MAP_LOADER_Y_ABS,90);
  chassis.drive_distance(4.5);
}

void go_to_BR_high_goal(){
  odom_constants();
  go_to_pos(MAP_HG_X_ABS,MAP_HG_Y_ABS,270);
  chassis.drive_distance(2);
}

void go_to_BL_high_goal(){
  odom_constants();
  go_to_pos(MAP_HG_X_ABS,-MAP_HG_Y_ABS,270);
  chassis.drive_distance(2);
}

void go_to_RR_high_goal(){
  odom_constants();
  go_to_pos(-MAP_HG_X_ABS,-MAP_HG_Y_ABS,270);
  chassis.drive_distance(2);
}

void go_to_RL_high_goal(){
  odom_constants();
  go_to_pos(-MAP_HG_X_ABS,MAP_HG_Y_ABS,270);
  chassis.drive_distance(2);
}

void go_to_red_mid_goal(){
  odom_constants();
  go_to_pos(-24,24,135);
  chassis.drive_distance(13);
}

void go_to_blue_mid_goal(){
  odom_constants();
  go_to_pos(24,-24,315);
  chassis.drive_distance(13);
}

void go_to_red_low_goal(){
  odom_constants();
  go_to_pos(-24,-24,45);
  chassis.drive_distance(13); //tested
  
}

void go_to_blue_low_goal(){
  odom_constants();
  go_to_pos(24,24,225);
  chassis.drive_distance(13);
}

void grabber_test(){
  grabber_up();
  chassis.drive_distance(16);
  chassis.drive_distance(4,chassis.get_absolute_heading(),4,4);
  grab_stack();
  intake_block_low_box();
  chassis.drive_distance(10);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(10);
}

void go_to_pos(float x, float y, float heading){
  chassis.turn_to_point(x,y);
  chassis.drive_distance(hypot(x-chassis.get_kalman_x_pos(),y-chassis.get_kalman_y_pos()));
  chassis.turn_to_angle(heading);
}

//auto intakes, make sure to not change intake during this
int color_sort(){
  while(true){
  if ((VisionSensor.isNearObject() && VisionSensor.hue() > 200 && VisionSensor.hue() < 240)){
    Intake.spin(forward,100,percent);
    LowBox.spin(forward,100,percent);
    BackRoller.spin(forward);
    FrontRoller.spin(forward);
    HighBox.spin(forward);
    wait(0.2,sec);

  }
  else {
    Intake.spin(forward,100,percent);
    if((VisionSensor.isNearObject() && VisionSensor.hue() > 350 || VisionSensor.hue() < 20)){
      LowBox.spin(reverse,100,percent);
    } 
    else{
      LowBox.spin(forward,50,percent);
    }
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