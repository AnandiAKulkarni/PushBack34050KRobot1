#include "vex.h"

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
  chassis.set_heading_constants(6, .4, 0.03, 1, 0);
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

/**
 * The expected behavior is to return to the start position.
 */

void drive_test(){
  chassis.drive_distance(6);
  chassis.drive_distance(12);
  chassis.drive_distance(18);
  chassis.drive_distance(-36);
}

/**
 * The expected behavior is to return to the start angle, after making a complete turn.
 */

void turn_test(){
  chassis.turn_to_angle(5);
  chassis.turn_to_angle(30);
  chassis.turn_to_angle(90);
  chassis.turn_to_angle(225);
  chassis.turn_to_angle(0);
}

/**
 * Should swing in a fun S shape.
 */

void swing_test(){
  chassis.left_swing_to_angle(90);
  chassis.right_swing_to_angle(0);
}

/**
 * A little of this, a little of that; it should end roughly where it started.
 */

void full_test(){
  chassis.drive_distance(24);
  chassis.turn_to_angle(-45);
  chassis.drive_distance(-36);
  chassis.right_swing_to_angle(-90);
  chassis.drive_distance(24);
  chassis.turn_to_angle(0);
}

/**
 * Doesn't drive the robot, but just prints coordinates to the Brain screen 
 * so you can check if they are accurate to life. Push the robot around and
 * see if the coordinates increase like you'd expect.
 */

void odom_test(){
  chassis.set_coordinates(0, 0, 0);
  while(1){
    Brain.Screen.clearScreen();
    Brain.Screen.printAt(5,20, "X: %f", chassis.get_X_position());
    Brain.Screen.printAt(5,40, "Y: %f", chassis.get_Y_position());
    Brain.Screen.printAt(5,60, "Heading: %f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5,80, "ForwardTracker: %f", chassis.get_ForwardTracker_position());
    Brain.Screen.printAt(5,100, "SidewaysTracker: %f", chassis.get_SidewaysTracker_position());
    task::sleep(20);
  }
}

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

/**
 * Should end in the same place it began, but the second movement
 * will be curved while the first is straight.
 */

void tank_odom_test(){
  odom_constants();
  chassis.set_coordinates(0, 0, 0);
  chassis.turn_to_point(24, 24);
  chassis.drive_to_point(24,24);
  chassis.drive_to_point(0,0);
  chassis.turn_to_angle(0);
}

void intake_block_in(){
  Chain.setVelocity(90, percent);
  Chain.spin(reverse);
  BoxIntake.setVelocity(90, percent);
  BoxIntake.spin(forward);
  HighRoller.setVelocity(90, percent);
  HighRoller.spin(reverse);
}

void scoreInMiddle(){
  Chain.setVelocity(100, percent);
  Chain.spin(reverse);
  BoxIntake.setVelocity(50, percent);
  BoxIntake.spin(reverse);
  HighRoller.setVelocity(90, percent);
  HighRoller.spin(forward);
}

void scoreInLow(){
  Chain.setVelocity(90, percent);
  Chain.spin(forward);
  BoxIntake.setVelocity(90, percent);
  BoxIntake.spin(reverse);
}

void scoreInHigh(){
  Chain.setVelocity(100, percent);
  Chain.spin(reverse);
  BoxIntake.setVelocity(50, percent);
  BoxIntake.spin(reverse);
  HighRoller.setVelocity(90, percent);
  HighRoller.spin(reverse);
}

void intake_stop(){
  Chain.stop();
  BoxIntake.stop();
  HighRoller.stop();
}

void park_in_red(){

}

void park_in_blue(){

}

void go_to_BL_loader(){
  
}

void go_to_BR_loader(){
  
}

void go_to_RL_loader(){
  
}

void go_to_RR_loader(){
  
}

void go_to_BR_high_goal(){


}

void go_to_BL_high_goal(){
  
}

void go_to_RR_high_goal(){
  
}

void go_to_RL_high_goal(){
  
}
void go_to_blue_mid_goal(){
  odom_constants();
  chassis.set_coordinates(chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading());
  // chassis.turn_to_point(24, 24);
  chassis.drive_to_point(-18,-24);
  chassis.turn_to_angle(45);
  chassis.drive_distance(14); 
}
void go_to_red_mid_goal(){
  odom_constants();
  chassis.set_coordinates(chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading());
  chassis.drive_to_point(18,24);
  chassis.turn_to_angle(225);
  chassis.drive_distance(14);
void go_to_red_mid_goal();
  
}

void go_to_blue_low_goal(){
  odom_constants();
  chassis.set_coordinates(chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading());
  chassis.drive_to_point(-24, 24);//values to tune for kalman
  chassis.turn_to_angle(135); //+180 GPS Heading
  chassis.drive_distance(12); //tested one
  
}
void go_to_red_low_goal(){
  odom_constants();
  chassis.set_coordinates(chassis.get_X_position(), chassis.get_Y_position(), chassis.get_absolute_heading());
  chassis.drive_to_point(24,-24);//values to tune for kalman
  chassis.turn_to_angle(315);//+180 GPS Heading
  chassis.drive_distance(12); //tested
  
}