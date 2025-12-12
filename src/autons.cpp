#include "vex.h"

extern const float skills_turn_settle_time = 150;
extern const float skills_turn_timeout = 2500;
extern const float skills_drive_settle_time = 150;
// AI Vision Color Descriptions
aivision::colordesc AISensor__BLUE(1, 31, 159, 192, 19, 0.42);
aivision::colordesc AISensor__RED(2, 238, 46, 43, 10, 0.15);
aivision::colordesc AISensor__YELLOW(3, 241, 186, 54, 10, 0.19);
// AI Vision Declaration and Variables
vex::aivision AISensor(PORT14, AISensor__BLUE, AISensor__RED, AISensor__YELLOW);
bool blueRingDetected = false;
int noBlueRingTimes = 0;
int blueRingTimes = 0;
int blockCertaintyLevel = 0;

/**
 * Resets the constants for auton movement.
 * Modify these to change the default behavior of functions like
 * drive_distance(). For explanations of the difference between
 * drive, heading, turning, and swinging, as well as the PID and
 * exit conditions, check the docs.
 */

void default_constants(){
  // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  chassis.set_drive_constants(10, 1.5, 2, 10, 0);
  chassis.set_heading_constants(6, .4, 0.02, 1, 0);
  chassis.set_turn_constants(12, .4, .03, 3.95, 15);
  chassis.set_swing_constants(12, .3, .001, 2, 15);

  // Each exit condition set is in the form of (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(1.5, 300, 5000);
  chassis.set_turn_exit_conditions(1, 300, 3000);
  chassis.set_swing_exit_conditions(1, 300, 3000);
}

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

//Prints gps coordinates and odom coordinates to compare them
void kalman_test(){
  while(1){
    Brain.Screen.clearScreen();
    Brain.Screen.printAt(5,20, "Odom x: %f", chassis.get_X_position());
    Brain.Screen.printAt(5,40, "Odom y: %f", chassis.get_Y_position());
    Brain.Screen.printAt(5,60, "Odom Heading: %f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5,80, "GPS x: %f", GPSSensor.xPosition(inches));
    Brain.Screen.printAt(5,100, "GPS y: %f", GPSSensor.yPosition(inches));
    Brain.Screen.printAt(5,120, "GPS Heading: %f", GPSSensor.heading());
    task::sleep(20);
  }
}

 //Should end in the same place it began, but the second movement will be curved while the first is straight.


//AI Driving 

int look_for_blue_blocks() {
  while (true) {
    // Get a snapshot of all Blue Color objects.
    AISensor.takeSnapshot(AISensor__BLUE);
    Brain.Screen.clearScreen();
    Brain.Screen.setCursor(1, 1);
    Brain.Screen.print(AISensor.objectCount);
    // Check to make sure an object was detected in the snapshot before starting intake.
    if (AISensor.objectCount > 0) {
      blueRingDetected = true;
      intake_block_low_box();
      intake_block_high_box();
    }
    else
    {
      blueRingDetected = false;
      wait(2,seconds);
      intake_stop();
    }
    wait(5, msec);
  }
    return(0);
}

void AITest(){
  //Start a loop that is constantly looking for blue blocks
  while (true) {
    // Get a snapshot of all Blue Color objects.
    AISensor.takeSnapshot(AISensor__BLUE);
    // Check to make sure an object was detected before changing a class-wide field and starting the intake to pick it up.
    if (AISensor.objectCount > 0) {
      blueRingDetected = true;
      intake_block_low_box();
      intake_block_high_box();
    }
    //If no object is detected, set the boolean to false 
    else
    {
      blueRingDetected = false;
    }
    //Give the brain and sensors a break, give the boolean time to update
    wait(5, msec);

    //If an object is NOT detected, increment a counter used to make sure there is no block, keep turning to keep scanning
    if(blueRingDetected == false){
      noBlueRingTimes += 1;
      chassis.turn_right();
      //Make it clear that we are NOT SURE if we see a block
      blockCertaintyLevel = 0;
      //If we haven't seen a block for a while, go to another location and reset the no block certainty counter to 0
      if(noBlueRingTimes > 500){
      intake_stop();
      chassis.drive_with_voltage(6,6);
      wait(0.8,seconds);
      chassis.drive_stop(coast);
      noBlueRingTimes = 0;
    }
    }
    //If an object IS detected, increment a counter used to make sure there is a block
    if(blueRingDetected == true){
      blueRingTimes += 1;
      blockCertaintyLevel += 1;
      //If we see a block for a while but can't get it, let it go.
      if(blueRingTimes > 300){
      chassis.drive_with_voltage(-8,-1);
      wait(0.6,seconds);
      chassis.drive_stop(coast);
      blueRingTimes = 0;
      }
      //THEN, if we are CERTAIN that there is a block, go for it with the intake
      if (blockCertaintyLevel > 22){
        intake_block_low_box();
        intake_block_high_box();
        chassis.drive_with_voltage(6,6);
        wait(0.5,seconds);
        chassis.drive_stop(coast);
        //Once the block is picked up, set the certaintly level back to 0
        blockCertaintyLevel = 0;
      }
    }
    wait(5, msec);
  }
}

void turn_to_angle_pid(float angle){ 
  if(abs(angle - chassis.get_absolute_heading()) > 90 && abs(angle - chassis.get_absolute_heading()) <= 180){
    chassis.turn_to_angle(angle,9,1,300,3000,.3, .03, 3, 25);
  }
  else{
    chassis.turn_to_angle(angle,10,1,250,2500, 0.15 , 0.02, 2, 25);
  }
}


//Robot leaves the park zone, turns, and drives to pick up the first stack of 3 on skills path

void step_1(){
  //first stack, 3 blocks
  chassis.drive_distance(-24);
  chassis.turn_to_angle(275);
  chassis.drive_distance(45);

  //second stack, 9 blocks
  chassis.turn_to_angle(135);
  chassis.drive_distance(30);
  
  //third stack, 9 blocks
  chassis.turn_to_angle(90);
  chassis.drive_distance(48);
  
  //fourth stack, 3 blocks
  chassis.turn_to_angle(45);
  chassis.drive_distance(30);
}


//Robot loads both loaders on the side with the blue parkzone
void step_2(){
  chassis.turn_to_angle(0);
  chassis.drive_distance(20);
  score_loader_from_low_box();
  wait(5,seconds);
// scores in the closest loader

  chassis.drive_distance(-20);
  chassis.turn_to_angle(270);
  chassis.drive_distance(48);
  chassis.turn_to_angle(0);
  chassis.drive_distance(20);
  score_loader_from_low_box();
  wait(5,seconds);
  //goes to the other loader and scores there
}

void step_3(){
  chassis.turn_to_angle(180);
  chassis.drive_distance(44);
  score_high_from_high_box();
  wait(5,seconds);
//scores in red high

  chassis.drive_distance(-15);
  chassis.turn_to_angle(225);
  chassis.drive_distance(15);
  chassis.turn_to_angle(180);
  chassis.drive_distance(72);
  chassis.turn_to_angle(95);
  chassis.drive_distance(20);
//goes to red side and picks up a 3 block stack

  chassis.turn_to_angle(45);
  chassis.drive_distance(30);
//picks up a 9 block stack

  chassis.turn_to_angle(90);
  chassis.drive_distance(48);
//picks up a 9 block stack

  chassis.turn_to_angle(135);
  chassis.drive_distance(30);
//picks up a 3 block stack

}

void step_4(){
  chassis.turn_to_angle(90);
  chassis.drive_distance(20);
  score_loader_from_high_box();
  wait(5,seconds);
//loads one of the red side loaders

  chassis.drive_distance(-20);
  chassis.turn_to_angle(0);
  chassis.drive_distance(44);
  score_high_from_high_box();
  wait(5,seconds);
//scores into the blue high goal

  chassis.drive_distance(-24);
  chassis.turn_to_angle(270);
  chassis.drive_distance(96);
  chassis.turn_to_angle(180);
  chassis.drive_distance(20);
  score_loader_from_high_box();
  wait(5,seconds);
//loads the second red side loader

}

void step_5(){
    chassis.drive_distance(-24);
    chassis.turn_to_angle(90);
    chassis.drive_distance(-48);
    chassis.turn_to_angle(0);
    chassis.drive_distance(-24);

}

//Intake and scoring functions
void intake_block_high_box(){
  Intake.setVelocity(100, percent);
  Intake.spin(forward);
  BackRoller.spin(forward);
  FrontRoller.setVelocity(50, percent);
  FrontRoller.spin(forward);
  HighBox.spin(forward);
}

void intake_block_low_box(){
  Intake.spin(forward);
  LowBox.spin(forward);
}

void intake_stop(){
  BackRoller.setVelocity(100, percent);
  BackRoller.stop(coast);
  Intake.setVelocity(100, percent);
  Intake.stop(coast);
  FrontRoller.stop(coast);
  LoaderRoller.stop(coast);
  HighBox.setVelocity(100, percent);
  HighBox.stop(coast);
  LowBox.setVelocity(100, percent);
  LowBox.stop(coast);
}

void score_low_from_low_box(){
  Intake.spin(reverse);
  LowBox.spin(reverse);
  BackRoller.spin(forward);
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
  HighBox.setVelocity(20, percent);
  HighBox.spin(reverse);
  BackRoller.setVelocity(20, percent);
  BackRoller.spin(forward);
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
  LoaderRoller.spin(reverse);
}

void score_mid_from_high_box(){
  Intake.spin(forward);
  HighBox.setVelocity(80, percent);
  HighBox.spin(reverse);
  BackRoller.spin(reverse);
  FrontRoller.spin(reverse);
  LoaderRoller.spin(reverse);
}

void score_high_from_high_box(){
  Intake.spin(forward);
  HighBox.spin(reverse);
  //BackRoller.spin(forward);
  FrontRoller.spin(forward);
  LoaderRoller.spin(reverse);
}

void score_loader_from_high_box(){
  Intake.spin(forward);
  HighBox.spin(reverse);
  BackRoller.spin(reverse);
  FrontRoller.spin(forward, 50, percent);
  LoaderRoller.spin(forward);
}

void eject(){
  Intake.spin(forward);
  FrontRoller.spin(reverse);
  BackRoller.spin(forward);
}

void grab_stack(){
  StackGrabber.spin(forward);
}

void store_grabber(){
  StackGrabber.spinToPosition(0,degrees,false);
} 

//Go to location functions 

void park_in_red(){

}

void park_in_blue(){

}

void go_to_BL_loader(){
  
}

void go_to_RR_loader(){
  
}

void go_to_RL_loader(){
  
}

void go_to_BR_loader(){
  
}

void go_to_BR_high_goal(){


}

void go_to_BL_high_goal(){
  
}

void go_to_RR_high_goal(){
  
}

void go_to_RL_high_goal(){
  
}
void go_to_red_mid_goal(){
  odom_constants();
//chassis.set_coordinates(chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading());
  // chassis.turn_to_point(24, 24);
  chassis.drive_to_point(-18,-24);
  chassis.turn_to_angle(45);
  chassis.drive_distance(14); 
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

int color_sort(){
  while(true){
  if ((VisionSensor.isNearObject() && VisionSensor.hue() > 200 && VisionSensor.hue() < 240)){
    intake_block_low_box();
    wait(1, seconds);
  }
  else if ((VisionSensor.isNearObject() && VisionSensor.hue() > 350 && VisionSensor.hue() < 20)) {
    intake_block_high_box();
  }

  else {
    Intake.spin(forward);
    BackRoller.spin(forward);
    HighBox.spin(forward);
    FrontRoller.spin(forward);
    LowBox.stop();
  }
}
  return 0;
}