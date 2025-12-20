#include "vex.h"

void isolation_red(){
    //start at right corner of parking zone
    grabber_up();
    chassis.drive_distance(34); //leaves park zone
    chassis.turn_to_angle(-90);
    chassis.drive_distance(15);
    score_high_from_high_box();
    wait(2,sec);
    chassis.drive_distance(-16);
    chassis.turn_to_angle(-135);
    vex::task colorsorts1 = vex::task(color_sort);
    chassis.drive_distance(23);
    pick_up_stack();
    wait(3,sec);
    grabber_up();
    chassis.drive_distance(20);
    colorsorts1.stop();
    score_low_from_high_box();
    wait(5,sec);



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
