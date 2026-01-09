#include "vex.h"
#include "ai_functions.h"

// AI Vision Color Descriptions
aivision::colordesc AISensor__BLUE(1, 31, 159, 192, 19, 0.42);
aivision::colordesc AISensor__RED(2, 238, 46, 43, 10, 0.15);
aivision::colordesc AISensor__YELLOW(3, 241, 186, 54, 10, 0.19);
// AI Vision Declaration and Variables
vex::aivision AISensor(PORT14, AISensor__BLUE, AISensor__RED, AISensor__YELLOW);

//Interaction

//Begins at high goal and mostly guards auton points while attempting to score a few extra blocks
void red_right_defense() {
  //setup for interaction
  grabber.spin(reverse,100,percent);
  vex::task colorSort = vex::task(color_sort);
  chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
  set_robot_dist_pos();
  wait(10,sec);
  //check if isolation ended well, if not go to high goal
  if(!(robot_in_range(-38,-48, 5))) {
    go_to_RR_high_goal_no_turn();
  }
  int turnCounter = 0;
  int blockCounter = 0;
  //loop through guarding and checking
  while(true) {
    //Go to high goal so opponents can't descore, or score in goal
    if(blockCounter > 0){
      go_to_RR_high_goal();
      colorSort.stop();
      intake_stop();
      score_high_from_high_box();
      wait(5,sec);
      intake_stop();
      colorSort.resume();
      blockCounter = 0;
    }
    else{
      go_to_RR_high_goal_no_turn();
      wait(2,sec);
    }
    //drive back to make the turn, then turn to scan for blocks
    chassis.drive_distance(-8);
    if(turnCounter%3 == 0){
      chassis.turn_to_angle(0);
    }
    if(turnCounter%3 == 1){
      chassis.turn_to_angle(-45);
    }
    if(turnCounter%3 == 2){
      chassis.turn_to_angle(-90);
      set_robot_dist_pos();
      wait(0.1,seconds);
    }
    turnCounter++;
    //Scan for blocks
    DETECTION_OBJECT nearestblock = findTarget(OBJECT::BallRed);
    if (nearestblock.depth < 10){
      go_to_pos(nearestblock.mapLocation.x, nearestblock.mapLocation.y);
      wait(1,seconds);
      blockCounter++;
    }
  }
}
