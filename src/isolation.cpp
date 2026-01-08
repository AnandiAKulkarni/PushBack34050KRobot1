#include "vex.h"

void isolation_red(){ //slot 3
    //start at right corner of parking zone facing the wall straight
    // set_robot_dist_pos();
    grabber_up_isolation();
    chassis.set_coordinates(-45.5,-6, 135);
    vex:: task colorsortiso= task(color_sort);
    pick_stack_red(); //picks up stack using grabber with color sort on red side
    score_low_from_high_box_slow(); //slow ver when on the way
    grabber_up_isolation();
    go_to_red_low_goal();
    chassis.drive_distance(2);
    score_low_from_high_box();
    wait(1.5, seconds); //finished scoring in low goal
    colorsortiso.stop();
    intake_stop();
    chassis.drive_distance(-40);
    colorsortiso.resume();
    go_to_RR_high_goal();
    score_high_from_high_box();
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
