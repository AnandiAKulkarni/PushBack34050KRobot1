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
  grabber.spin(reverse,5,percent);
  vex::task colorSort = vex::task(color_sort);
  if(!(robot_in_range(-37,-48,4))) {
    chassis.set_coordinates(GPS.xPosition(inches), GPS.yPosition(inches), GPS.heading());
    set_robot_dist_pos();
    wait(0.1,seconds);
    go_to_RR_high_goal();
  }
  //loop through guarding and checking
  for(int i = 1; i > 0; i++) {
    go_to_RR_high_goal();
    colorSort.stop();
    intake_stop();
    score_high_from_high_box();
    wait(2,sec);
    intake_stop();
    colorSort.resume();
    chassis.drive_distance(-5,chassis.get_absolute_heading(),12,12);
    chassis.turn_to_angle(270,12,5,200,1300);
    chassis.drive_distance(-4);
    //poll for blocks
    DETECTION_OBJECT nearestblock = findTarget(OBJECT::BallRed);
    if (nearestblock.depth < 10){
      chassis.drive_distance(4);
      go_to_pos(nearestblock.mapLocation.x, nearestblock.mapLocation.y);
    }
  }
}
