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
  chassis.set_drive_constants(10, 1.5, 0, 10, 0);
  chassis.set_heading_constants(6, .4, 0, 1, 0);
  chassis.set_turn_constants(12, .41, .03, 3.25, 15);
  chassis.set_swing_constants(12, .3, .001, 2, 15);


  // Each exit condition set is in the form of (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(1.5, 300, 5000);
  chassis.set_turn_exit_conditions(1, 250, 3000);
  chassis.set_swing_exit_conditions(1, 300, 3000);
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

void square (){
  chassis.drive_stop(hold);
  chassis.turn_to_angle(-15);
  chassis.turn_to_angle(-30);
  chassis.turn_to_angle(-45);
  chassis.turn_to_angle(-60);
  chassis.turn_to_angle(-75);
  chassis.turn_to_angle(-90);
  chassis.turn_to_angle(-105);
  chassis.turn_to_angle(-120);
  chassis.turn_to_angle(-135);
  chassis.turn_to_angle(-150);
  chassis.turn_to_angle(-165);
  chassis.turn_to_angle(-180);
}
  

void auton_1(){
  grabber_up();
  chassis.set_heading(60);
  intake_block_low_box();
  chassis.drive_distance(30);
  grab_stack(); //grabber down
  wait(1,sec);
  chassis.turn_to_angle(110);  
  chassis.drive_distance(60);
  chassis.turn_to_angle(0);
  chassis.drive_distance(10);
  score_high_from_low_box();
}

