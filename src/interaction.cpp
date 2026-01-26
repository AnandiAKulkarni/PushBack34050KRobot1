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
void red_interaction() {
  wait(0.5,seconds);
  grabber_up();
  chassis.set_heading(0);
  vex::task cs = vex::task(color_sort_red_bottom);
  wait(3,seconds);
  cs.stop();
  intake_stop();
  score_high_from_low_box(100);
  wait(3,seconds);
  intake_stop();
  vex::task cs2 = vex::task(color_sort_red_bottom);
  chassis.drive_distance(-9);

  chassis.turn_to_angle(-90);
  chassis.drive_distance(12,chassis.get_absolute_heading(),6,6);
  wait(0.5,sec);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);

  chassis.turn_to_angle(-135);
  chassis.drive_distance(12,chassis.get_absolute_heading(),6,6);
  wait(0.5,sec);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);

  chassis.turn_to_angle(-180);
  chassis.drive_distance(12,chassis.get_absolute_heading(),6,6);
  wait(0.5,sec);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);

  chassis.turn_to_angle(-190);
  chassis.drive_distance(12,chassis.get_absolute_heading(),6,6);
  wait(0.5,sec);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);

  chassis.turn_to_angle(0);
  chassis.drive_distance(8.5);
  wait(3,sec);
  cs2.stop();
  intake_stop();
  score_high_from_low_box(100);
  wait(5,seconds);
  intake_stop();

  wait(60,seconds);
  chassis.drive_distance(-10);
  chassis.turn_to_angle(-90);
  wait(0.5,seconds);
  chassis.drive_distance(48,chassis.get_absolute_heading(),6,6);
  chassis.turn_to_angle(0);
  chassis.drive_with_voltage(-12,-12);
  wait(3,sec);
  chassis.drive_stop(coast);
}

void blue_interaction(){
  wait(0.5,seconds);
  grabber_up();
  chassis.set_heading(0);
  vex::task cs = vex::task(color_sort_blue_bottom);
  wait(3,seconds);
  cs.stop();
  intake_stop();
  score_high_from_low_box(100);
  wait(3,seconds);
  intake_stop();
  vex::task cs2 = vex::task(color_sort_blue_bottom);
  chassis.drive_distance(-9);

  chassis.turn_to_angle(-90);
  chassis.drive_distance(12,chassis.get_absolute_heading(),6,6);
  wait(0.5,sec);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);

  chassis.turn_to_angle(-135);
  chassis.drive_distance(12,chassis.get_absolute_heading(),6,6);
  wait(0.5,sec);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);

  chassis.turn_to_angle(-180);
  chassis.drive_distance(12,chassis.get_absolute_heading(),6,6);
  wait(0.5,sec);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);

  chassis.turn_to_angle(-190);
  chassis.drive_distance(12,chassis.get_absolute_heading(),6,6);
  wait(0.5,sec);
  chassis.drive_distance(-12,chassis.get_absolute_heading(),6,6);

  chassis.turn_to_angle(0);
  chassis.drive_distance(8.5);
  wait(3,sec);
  cs2.stop();
  intake_stop();
  score_high_from_low_box(100);
  wait(5,seconds);
  intake_stop();

  wait(60,seconds);
  chassis.drive_distance(-10);
  chassis.turn_to_angle(-90);
  wait(0.5,seconds);
  chassis.drive_distance(48,chassis.get_absolute_heading(),6,6);
  chassis.turn_to_angle(0);
  chassis.drive_with_voltage(-12,-12);
  wait(3,sec);
  chassis.drive_stop(coast);
}
