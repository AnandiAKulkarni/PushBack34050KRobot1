#include "vex.h"

void isolation_red(){ //slot 3
    //start at right corner of red park zone facing the stack 135deg
    // set_robot_dist_pos();
    grabber.spin(reverse,60,percent);
    chassis.set_coordinates(-45.5,-6, 135);
    vex:: task colorsortiso = task(color_sort_red_bottom);
    pick_stack_red(); //picks up stack using grabber with color sort on red side
    //grabber.spin(reverse,100,percent);
    //grabber_up_isolation();
    chassis.drive_distance(10);
    chassis.drive_distance(-10);
    //grabber.spin(reverse,100,percent);
    grabber_up_isolation();
    go_to_red_low_goal_isolation();
    grabber.spin(reverse,100,percent); //fast ver to not hit low goal
    chassis.drive_distance(13); //drive more forward to goal
    grabber_up_isolation();
    colorsortiso.stop();
    score_low_from_low_box(); //red scored
    wait(1.2, seconds); //finished scoring in low goal
    intake_stop();
    chassis.drive_distance(-45);
    score_high_from_low_box_slow();
    go_to_RR_high_goal_iso();
    score_high_from_low_box();
    wait(5,seconds);
}

void isolation_blue(){ //slot 4
    //start at right corner of blue park zone facing the stack 135deg
    // set_robot_dist_pos();
    grabber.spin(reverse,60,percent);
    chassis.set_coordinates(-45.5,-6, 135);
    vex:: task colorsortiso = task(color_sort_blue_bottom);
    pick_stack_red(); //picks up stack using grabber with color sort on blue side
    //grabber.spin(reverse,100,percent);
    //grabber_up_isolation();
    chassis.drive_distance(10);
    chassis.drive_distance(-10);
    //grabber.spin(reverse,100,percent);
    grabber_up_isolation();
    go_to_red_low_goal_isolation();
    grabber.spin(reverse,100,percent); //fast ver to not hit low goal
    chassis.drive_distance(13); //drive more forward to goal
    grabber_up_isolation();
    colorsortiso.stop();
    score_low_from_low_box(); //blue scored
    wait(1.2, seconds); //finished scoring in low goal
    intake_stop();
    chassis.drive_distance(-45);
    score_high_from_low_box_slow();
    go_to_RR_high_goal_iso();
    score_high_from_low_box();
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
