#include "vex.h"

extern const float skills_turn_settle_time = 150;
extern const float skills_turn_timeout = 2500;
extern const float skills_drive_settle_time = 150;

//Robot leaves the park zone, turns, and drives to pick up the first stack of 3 on skills path

void step_1(){
  //first stack, 9 blocks
  grabber_up();
  chassis.drive_distance(-27); //leaves park zone
  chassis.turn_to_angle(90);
  chassis.drive_distance(22,chassis.get_absolute_heading(),6,6);
  pick_up_stack();
  chassis.drive_distance(15);
  chassis.drive_distance(-1);
  wait(1,sec);
  chassis.drive_stop(hold);
  //grabber_up();
  //color_sort.stop();
  
  // //third stack, 9 blocks
  // chassis.drive_distance(-8);
  // chassis.turn_to_angle(0);
  // chassis.drive_distance();
  // chassis.turn_to_angle(90);
  // chassis.drive_distance(18);
  // pick_up_stack();
  // chassis.drive_distance(12);
  // //vex:: task color_sort= task(color_sort);
  // wait(2,sec);
  // chassis.turn_to_angle(0);
  // //color_sort.stop();
  
  //second stack, 9 blocks
  chassis.turn_to_angle(0);
  chassis.drive_distance(24,chassis.get_absolute_heading(),10,10);
  grabber_up();
  intake_stop();
  chassis.drive_distance(17,chassis.get_absolute_heading(),6,6);
  pick_up_stack();
  chassis.drive_distance(6);
  chassis.turn_to_angle(-30);
  chassis.drive_distance(34);
  grabber_up();
  //chassis.turn_to_angle(-135);

  // //fourth stack, 3 blocks
  // chassis.drive_distance(12);
  // chassis.drive_distance(16,-45,6,6);
  // pick_up_stack();
  // chassis.drive_distance(8);
  // wait(1,sec);
  // //chassis.drive_distance(-3);
  // grabber_up();
  chassis.turn_to_angle(90);
  score_high_from_low_box(); //scores blue balls
  chassis.drive_distance(12);
  //score_high_from_low_box();
  //scores in high
}

//Robot loads both loaders on the side with the red parkzone
void step_2(){
grabber_up();
chassis.drive_distance(-10);
chassis.turn_to_angle(0);
chassis.drive_distance(14);
chassis.turn_to_angle(90);
chassis.drive_distance(85, chassis.get_absolute_heading(),10,10);
//robot is across the field

// chassis.turn_to_angle(180);
// //chassis.drive_distance(5);
// grab_stack();
// intake_block_low_box();
// //vex:: task color_sort= task(color_sort);
// chassis.drive_distance(2);
// chassis.drive_stop(hold);
// intake_stop();
// //color_sort.stop();
// //grabs stack in front of loader

chassis.turn_to_angle(180);
chassis.drive_distance(16);
chassis.turn_to_angle(90);
chassis.drive_distance(18);
score_loader_from_high_box();
wait(5, seconds);
intake_stop();
//scores red in one of the loaders

chassis.drive_distance(-17);
chassis.turn_to_angle(225);
chassis.drive_distance(12);
grab_stack();
intake_block_low_box();
//vex:: task color_sort= task(color_sort);
chassis.drive_distance(20);
chassis.drive_stop(hold);
//intake_stop();
grabber_up();
chassis.drive_distance(10);
intake_stop();



//color_sort.stop();
//picks up stack of 9


score_low_from_low_box();




}




//ORIGINAL SKILLS PATH

//   chassis.turn_to_angle(0);
//   chassis.drive_distance(20);
//   score_loader_from_low_box();
//   wait(5,seconds);
// // scores in the closest loader

//   chassis.drive_distance(-20);
//   chassis.turn_to_angle(270);
//   chassis.drive_distance(48);
//   chassis.turn_to_angle(0);
//   chassis.drive_distance(20);
//   score_loader_from_low_box();
//   wait(5,seconds);
//   //goes to the other loader and scores there
// }

// void step_3(){
//   chassis.turn_to_angle(180);
//   chassis.drive_distance(44);
//   score_high_from_high_box();
//   wait(5,seconds);
// //scores in red high

//   chassis.drive_distance(-15);
//   chassis.turn_to_angle(225);
//   chassis.drive_distance(15);
//   chassis.turn_to_angle(180);
//   chassis.drive_distance(72);
//   chassis.turn_to_angle(95);
//   chassis.drive_distance(20);
// //goes to red side and picks up a 3 block stack

//   chassis.turn_to_angle(45);
//   chassis.drive_distance(30);
// //picks up a 9 block stack

//   chassis.turn_to_angle(90);
//   chassis.drive_distance(48);
// //picks up a 9 block stack

//   chassis.turn_to_angle(135);
//   chassis.drive_distance(30);
// //picks up a 3 block stack

// }

// void step_4(){
//   chassis.turn_to_angle(90);
//   chassis.drive_distance(20);
//   score_loader_from_high_box();
//   wait(5,seconds);
// //loads one of the red side loaders

//   chassis.drive_distance(-20);
//   chassis.turn_to_angle(0);
//   chassis.drive_distance(44);
//   score_high_from_high_box();
//   wait(5,seconds);
// //scores into the blue high goal

//   chassis.drive_distance(-24);
//   chassis.turn_to_angle(270);
//   chassis.drive_distance(96);
//   chassis.turn_to_angle(180);
//   chassis.drive_distance(20);
//   score_loader_from_high_box();
//   wait(5,seconds);
// //loads the second red side loader

// }

// void step_5(){
//     chassis.drive_distance(-24);
//     chassis.turn_to_angle(90);
//     chassis.drive_distance(-48);
//     chassis.turn_to_angle(0);
//     chassis.drive_distance(-24);

// }