#include "vex.h"


void grabber_up_isolation(){
  grabber.spin(reverse,20,percent); //for no wait time
}

void grabber_up_isolation_cb(){
  grabber.spin(reverse,10,percent); //for risky auton on second stack
}

void go_to_RR_high_goal_iso(){
  odom_constants();
  go_to_pos(-get_MAP_HG_X_ABS(),-get_MAP_HG_Y_ABS()+0.5);
  chassis.turn_to_angle(90,12,2,100, 2000);
  chassis.drive_distance(9, chassis.get_absolute_heading(), 12, 6); 
  chassis.drive_stop(coast);
}

void go_to_BR_high_goal_iso(){
  odom_constants();
  go_to_pos(get_MAP_HG_X_ABS()+0.5,get_MAP_HG_Y_ABS());
  chassis.turn_to_angle(270,12,2,100, 2000);
  chassis.drive_distance(9, chassis.get_absolute_heading(), 12, 6); 
  chassis.drive_stop(coast);

}

void go_to_blue_low_goal_isolation(){}

void go_to_red_low_goal_isolation(){
  odom_constants();
  go_to_pos(-24,-24,45);
  chassis.drive_distance(17,chassis.get_absolute_heading(),12,6); //tested
}

void pick_stack_iso() {
  odom_constants();
  chassis.drive_distance(10);
  //go_to_pos(-36,-36,45);
  chassis.drive_distance(4.7,chassis.get_absolute_heading(),7,6);
  pick_up_stack();
  chassis.drive_distance(1);
 // chassis.turn_to_angle(315); //turn back to not drive into goal and score wrong color + not cross line
}

void isolation_red_distance_test(){
    //start at right corner of parking zone
    grabber_up();
    chassis.drive_distance(34);
    chassis.turn_to_angle(-90);
    chassis.drive_distance(14);
    wait(2,sec);

    chassis.drive_distance(-15.5);
    chassis.turn_to_angle(-135);
    
    chassis.drive_distance(23);
    
    wait(3,sec);
    grabber_up();
    chassis.drive_distance(25);
    wait(5,sec);

}

void grab_stack_test(){
    grab_stack();
    intake_block_low_box();
    for (int i = 0; i < 10; i++) {
        // chassis.drive_distance(-2);
        chassis.drive_distance(2);
        wait(0.75, seconds);
    }
}

// used to pick up the full first stack for 
// control bonus and win point isolation 
int iso_grabber_task_1() {
  wait(0.30, seconds);
  grabber.spin(forward,100,percent);
  //wait(1, seconds);
  //grabber.spin(forward, 80, percent);
  return 0;
}

//now used for red and blue
//used to pick up half the stack for control bonus iso
int iso_grabber_task_2_red() {
  //bring grabber up after 1st stack
  wait(2,seconds);
  grabber.spin(reverse,100,percent);
  wait(0.35, seconds);
  grabber.spin(forward,100,percent);
  return 0;
}

// used to pick up the full second stack for win point
// to have enough blocks
int iso_grabber_task_2_win_point() {
  //bring grabber up after 1st stack
  wait(2,seconds);
  grabber.spin(reverse,100,percent);
  // while (chassis.get_X_position()!=-24 && chassis.get_Y_position()!=-7){
  //   grabber.spin(reverse, 100, percent);
  // }
  // grabber.spin(forward,100,percent);
  return 0;
}

//not used bc i reuse red code on blue side
int iso_grabber_task_2_blue(){
  wait(2,seconds);
  grabber.spin(reverse,100,percent);
  wait(0.33, seconds);
  grabber.spin(forward,100,percent);
  return 0;
}

//used for one stack isolation code
int iso_grabber_task_safe() {
  wait(0.40, seconds);
  grabber.spin(forward,100,percent);
  grabber.spin(forward, 80, percent);
  return 0;
}


void isolation_two_stack_red(){
//start at park zone left corner, 45 deg facing stack 1
grabber.spin(reverse,60,percent);
chassis.set_coordinates(-45.5,4.5, 45);
vex:: task colorsortiso = task(color_sort_red_bottom);
vex:: task grabbertask = task(iso_grabber_task_1);
//task 1
chassis.drive_distance(30, chassis.get_absolute_heading(), 12, 6);
//end task 1
grabbertask.stop();
grabber.spin(forward, 100, percent);
//start second task
vex:: task grabbertask2 = task(iso_grabber_task_2_red);
go_to_pos_turn_slow(-24,-24);
chassis.drive_distance(6);
chassis.drive_distance(-3); //was -4
//end second task
grabbertask2.stop();
grabber_up_isolation();
colorsortiso.stop();
intake_stop();
score_low_from_low_box(80);
//go to low goal
chassis.turn_to_angle(45);
chassis.drive_distance(21,chassis.get_absolute_heading(),12,6);
grabber.spin(reverse,100,percent); //fast ver to not hit low goal
//stay in place
chassis.drive_stop(hold);
score_low_from_low_box(100); //red scored
wait(0.6, seconds); //finished scoring in low goal
intake_stop();
score_high_from_low_box(20);
chassis.drive_distance(-48,chassis.get_absolute_heading(), 11, 6); //used to be 45
score_high_from_low_box(40);
go_to_RR_high_goal_iso();
score_high_from_low_box(100);
wait(3,seconds);
}


//same as red but with changed color sort
void isolation_two_stack_blue(){
//start at park zone left corner, 45 deg facing stack 1
grabber.spin(reverse,60,percent);
chassis.set_coordinates(-45.5,4.5, 45);
vex:: task colorsortiso = task(color_sort_blue_bottom);
vex:: task grabbertask = task(iso_grabber_task_1);
//task 1
chassis.drive_distance(30, chassis.get_absolute_heading(), 12, 6);
//end task 1
grabbertask.stop();
grabber.spin(forward, 100, percent);
//start second task
vex:: task grabbertask2 = task(iso_grabber_task_2_red);
go_to_pos_turn_slow(-24,-24);
chassis.drive_distance(6);
chassis.drive_distance(-3); //was -4
//end second task
grabbertask2.stop();
grabber_up_isolation();
colorsortiso.stop();
intake_stop();
score_low_from_low_box(80);
//go to low goal
chassis.turn_to_angle(45);
chassis.drive_distance(21,chassis.get_absolute_heading(),12,6);
grabber.spin(reverse,100,percent); //fast ver to not hit low goal
//stay in place
chassis.drive_stop(hold);
score_low_from_low_box(100); //red scored
wait(0.6, seconds); //finished scoring in low goal
intake_stop();
score_high_from_low_box(20);
chassis.drive_distance(-48,chassis.get_absolute_heading(), 11, 6); //used to be 45
score_high_from_low_box(40);
go_to_RR_high_goal_iso();
score_high_from_low_box(100);
wait(3,seconds);
}

void isolation_one_stack_blue(){
//start at park zone left corner, 45 deg facing stack 1
grabber.spin(reverse,60,percent);
chassis.set_coordinates(45.5,4, -45);
vex:: task colorsortiso = task(color_sort_blue_bottom);
vex:: task grabbertask = task(iso_grabber_task_safe);

//task 1
chassis.drive_distance(34, chassis.get_absolute_heading(), 12, 6);
chassis.drive_distance(10,chassis.get_absolute_heading(),6,6);
//end task 1+

chassis.drive_distance(-14.5, chassis.get_absolute_heading(), 12, 6);
grabbertask.stop();
//go to low goal
chassis.turn_to_angle(-135,6);
grabber_up_isolation();
chassis.drive_distance(10,chassis.get_absolute_heading(),5,6,1.5,300,1000);
chassis.drive_distance(10,chassis.get_absolute_heading(),5,6,1.5,300,1000);

wait(1, seconds); //sort
colorsortiso.stop();
intake_stop();

//score in low goal
grabber.spin(reverse,100,percent); //fast ver to not hit low goal
score_low_from_low_box(95); //blue scored
wait(1.6, seconds); //finished scoring in low goal
intake_stop();

//score in high goal
score_high_from_low_box(10);
chassis.drive_distance(-50,chassis.get_absolute_heading(), 12, 6); //used to be 45
score_high_from_low_box(60);
go_to_BR_high_goal_iso();
score_high_from_low_box(100);
wait(3,seconds);
}

void isolation_one_stack_red(){
grabber.spin(reverse,60,percent);
chassis.set_coordinates(-45.5,-4, 135);
vex:: task colorsortiso = task(color_sort_red_bottom);
vex:: task grabbertask = task(iso_grabber_task_safe);

//task 1
chassis.drive_distance(34, chassis.get_absolute_heading(), 12, 6);
chassis.drive_distance(10,chassis.get_absolute_heading(),6,6);
//end task 1+

chassis.drive_distance(-14.5, chassis.get_absolute_heading(), 12, 6);
grabbertask.stop();
//go to low goal
chassis.turn_to_angle(45,6);
grabber_up_isolation();
chassis.drive_distance(10,chassis.get_absolute_heading(),5,6,1.5,300,1000);
chassis.drive_distance(10,chassis.get_absolute_heading(),5,6,1.5,300,1000);

wait(1, seconds); //sort
colorsortiso.stop();
intake_stop();

//score in low goal
grabber.spin(reverse,100,percent); //fast ver to not hit low goal
score_low_from_low_box(95); //blue scored
wait(1.6, seconds); //finished scoring in low goal
intake_stop();

//score in high goal
score_high_from_low_box(10);
chassis.drive_distance(-50,chassis.get_absolute_heading(), 12, 6); //used to be 45
score_high_from_low_box(60);
go_to_RR_high_goal_iso();
score_high_from_low_box(100);
wait(3,seconds);
}

void isolation_win_point_red(){
//start at park zone left corner, 45 deg facing stack 1
grabber.spin(reverse,60,percent);
chassis.set_coordinates(-45.5,4.5, 45);
vex:: task colorsortiso = task(color_sort_blue_bottom);
vex:: task grabbertask = task(iso_grabber_task_1);
//task 1
chassis.drive_distance(30, chassis.get_absolute_heading(), 12, 6);
//end task 1
grabbertask.stop();
grabber.spin(forward, 100, percent);
//start second task
vex:: task grabbertask2 = task(iso_grabber_task_2_win_point);
go_to_pos_turn_slow(-24,-13);
grabbertask2.stop();
grab_stack_fast();
go_to_pos(-48, -48, 225);
chassis.drive_distance(4);
chassis.drive_distance(-4);
grabber_up_isolation();
// chassis.drive_distance(8);
// chassis.drive_distance(-8);
// wait(0.2, seconds);
colorsortiso.stop();
intake_stop();
score_high_from_high_box(20);
go_to_RR_high_goal_iso();
score_high_from_high_box(100);
wait(5,seconds);
}

void isolation_win_point_blue(){
//start at park zone left corner, 45 deg facing stack 1
grabber.spin(reverse,60,percent);
chassis.set_coordinates(-45.5,4.5, 45);
vex:: task colorsortiso = task(color_sort_red_bottom);
vex:: task grabbertask = task(iso_grabber_task_1);
//task 1
chassis.drive_distance(30, chassis.get_absolute_heading(), 12, 6);
//end task 1
grabbertask.stop();
grabber.spin(forward, 100, percent);
//start second task
vex:: task grabbertask2 = task(iso_grabber_task_2_win_point);
go_to_pos_turn_slow(-24,-13);
grabbertask2.stop();
grab_stack_fast();
go_to_pos(-48, -48, 225);
chassis.drive_distance(4);
chassis.drive_distance(-4);
grabber_up_isolation();
// chassis.drive_distance(8);
// chassis.drive_distance(-8);
colorsortiso.stop();
intake_stop();
score_high_from_high_box(20);
go_to_RR_high_goal_iso();
score_high_from_high_box(100);
wait(5,seconds);
}
void isolation_win_point_blue_repeat(){
//start at park zone left corner, 45 deg facing stack 1
grabber.spin(reverse,60,percent);
chassis.set_coordinates(45.5,-4.5, 225);
vex:: task colorsortiso = task(color_sort_red_bottom);
vex:: task grabbertask = task(iso_grabber_task_1);
//task 1
chassis.drive_distance(30, chassis.get_absolute_heading(), 12, 6);
//end task 1
grabbertask.stop();
grabber.spin(forward, 100, percent);
//start second task
vex:: task grabbertask2 = task(iso_grabber_task_2_win_point);
go_to_pos_turn_slow(24,13);
grabbertask2.stop();
grab_stack_fast();
go_to_pos(48, 48, 45);
chassis.drive_distance(4);
chassis.drive_distance(-4);
grabber_up_isolation();
// chassis.drive_distance(8);
// chassis.drive_distance(-8);
// wait(0.2, seconds);
colorsortiso.stop();
intake_stop();
score_high_from_high_box(20);
go_to_BR_high_goal_iso();
score_high_from_high_box(100);
wait(5,seconds);
}



