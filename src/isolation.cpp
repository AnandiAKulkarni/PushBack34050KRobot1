#include "vex.h"


void grabber_up_isolation(){
  grabber.spin(reverse,20,percent); //for no wait time
}

void grabber_up_isolation_cb(){
  grabber.spin(reverse,10,percent); //for risky auton on second stack
}



void go_to_RR_high_goal_iso(){
  odom_constants();
  go_to_pos(-get_MAP_HG_X_ABS(),-get_MAP_HG_Y_ABS()-1.5);
  chassis.turn_to_angle(90,12,2,100, 2000);
  chassis.drive_distance(9, chassis.get_absolute_heading(), 12, 6); 
  chassis.drive_stop(coast);
}

void go_to_BR_high_goal_iso(){
  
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

void isolation_red(){ //slot 3
    //start at right corner of red park zone facing the stack 135deg
    // set_robot_dist_pos();
    grabber.spin(reverse,60,percent);
    chassis.set_coordinates(-45.5,-6, 135);
    vex:: task colorsortiso = task(color_sort_red_bottom);
    pick_stack_iso(); //picks up stack using grabber with color sort on red side
    chassis.drive_distance(10);
    chassis.drive_distance(-10);
    grabber_up_isolation();
    go_to_red_low_goal_isolation();
    colorsortiso.stop();
    intake_stop();
    score_low_from_low_box(75);
    grabber.spin(reverse,100,percent); //fast ver to not hit low goal
    chassis.drive_distance(13, chassis.get_absolute_heading(), 11, 6); //drive more forward to goal
    score_low_from_low_box(95); //red scored
    wait(1.25, seconds); //finished scoring in low goal
    intake_stop();
    score_high_from_low_box(10);
    chassis.drive_distance(-47,chassis.get_absolute_heading(), 12, 6); //used to be 45
    score_high_from_low_box(30);
    go_to_RR_high_goal_iso();
    score_high_from_low_box(100);
    wait(5,seconds);
}

void isolation_blue(){ //slot 4
    //start at right corner of blue park zone facing the stack 135 deg
    // set_robot_dist_pos();
    grabber.spin(reverse,60,percent);
    chassis.set_coordinates(-45.5,-6, 135);
    vex:: task colorsortiso = task(color_sort_blue_bottom);
    pick_stack_iso(); //picks up stack using grabber with color sort on blue side
    chassis.drive_distance(10);
    chassis.drive_distance(-10);
    grabber_up_isolation();
    go_to_red_low_goal_isolation();
    colorsortiso.stop();
    intake_stop();
    score_low_from_low_box(75);
    grabber.spin(reverse,100,percent); //fast ver to not hit low goal
    chassis.drive_distance(13, chassis.get_absolute_heading(), 11, 6); //drive more forward to goal
    score_low_from_low_box(95); //blue scored
    wait(1.25, seconds); //finished scoring in low goal
    intake_stop();
    score_high_from_low_box(10);
    chassis.drive_distance(-47,chassis.get_absolute_heading(), 12, 6); //used to be 45
    score_high_from_low_box(40);
    go_to_RR_high_goal_iso();
    score_high_from_low_box(100);
    wait(5,seconds);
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

int iso_grabber_task_1() {
  wait(0.30, seconds);
  grabber.spin(forward,100,percent);
  //wait(1, seconds);
  //grabber.spin(forward, 80, percent);
  return 0;
}

int iso_grabber_task_2() {
  //bring grabber up after 1st stack
  grabber.spin(forward, 100, percent);
  wait(2,seconds);
  grabber.spin(reverse,100,percent);
  wait(0.45, seconds);
  grabber.spin(forward,100,percent);
  return 0;
}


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
//start second task
vex:: task grabbertask2 = task(iso_grabber_task_2);
go_to_pos_turn_slow(-24,-24);
chassis.drive_distance(6);
chassis.drive_distance(-3); //was -4
//end second task
grabbertask2.stop();
grabber_up_isolation();
colorsortiso.stop();
intake_stop();
score_low_from_low_box(60);
//go to low goal
chassis.turn_to_angle(45);
chassis.drive_distance(21,chassis.get_absolute_heading(),12,6);
grabber.spin(reverse,100,percent); //fast ver to not hit low goal
score_low_from_low_box(95); //red scored
wait(0.6, seconds); //finished scoring in low goal
intake_stop();
score_high_from_low_box(20);
chassis.drive_distance(-48,chassis.get_absolute_heading(), 11, 6); //used to be 45
score_high_from_low_box(40);
go_to_RR_high_goal_iso();
score_high_from_low_box(100);
wait(3,seconds);
}

void isolation_two_stack_blue(){
//start at park zone left corner, 45 deg facing stack 1
grabber.spin(reverse,60,percent);
chassis.set_coordinates(-45.5,6, 45);
vex:: task colorsortiso = task(color_sort_blue_bottom);
vex:: task grabbertask = task(iso_grabber_task_1);
//task 1
chassis.drive_distance(30, chassis.get_absolute_heading(), 12, 6);
//end task 1
grabbertask.stop();
//start second task
vex:: task grabbertask2 = task(iso_grabber_task_2);
go_to_pos(-24,-24);
chassis.drive_distance(4);
chassis.drive_distance(-2); //was -4
//end second task
grabbertask2.stop();
colorsortiso.stop();
intake_stop();
score_low_from_low_box(80);
//go to low goal
chassis.turn_to_angle(45);
grabber_up_isolation();
chassis.drive_distance(20,chassis.get_absolute_heading(),12,6);
grabber.spin(reverse,100,percent); //fast ver to not hit low goal
score_low_from_low_box(95); //blue scored
wait(0.55, seconds); //finished scoring in low goal
intake_stop();
score_high_from_low_box(10);
chassis.drive_distance(-52,chassis.get_absolute_heading(), 11, 6); //used to be 45
score_high_from_low_box(55);
go_to_RR_high_goal_iso();
score_high_from_low_box(100);
wait(3,seconds);
}

void isolation_one_stack_red(){
//start at park zone left corner, 45 deg facing stack 1
grabber.spin(reverse,60,percent);
chassis.set_coordinates(-45.5,-4, 135);
vex:: task colorsortiso = task(color_sort_red_bottom);
vex:: task grabbertask = task(iso_grabber_task_safe);
//task 1
chassis.drive_distance(34, chassis.get_absolute_heading(), 12, 6);
chassis.drive_distance(10,chassis.get_absolute_heading(),6,6);
//end task 1+

chassis.drive_distance(-13.5);
grabbertask.stop();
//go to low goal
chassis.turn_to_angle(45,6);
grabber_up_isolation();
chassis.drive_distance(20,chassis.get_absolute_heading(),10,6,1.5,300,1000);
wait(0.5, seconds);
colorsortiso.stop();
intake_stop();
// chassis.drive_distance(10,chassis.get_absolute_heading(),12,6);
// wait(1, seconds);
// colorsortiso.stop();
// intake_stop();
// score_low_from_low_box(50);
// chassis.drive_distance(10,chassis.get_absolute_heading(),8,6);
grabber.spin(reverse,100,percent); //fast ver to not hit low goal
score_low_from_low_box(95); //blue scored
wait(1.5, seconds); //finished scoring in low goal
intake_stop();
score_high_from_low_box(10);
chassis.drive_distance(-50,chassis.get_absolute_heading(), 11, 6); //used to be 45
score_high_from_low_box(55);
go_to_RR_high_goal_iso();
score_high_from_low_box(100);
wait(3,seconds);
}

void isolation_one_stack_blue(){

}