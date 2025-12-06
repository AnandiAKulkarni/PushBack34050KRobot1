#include "vex.h"

// AI Vision Color Descriptions
aivision::colordesc AISensor__BLUE(1, 31, 159, 192, 19, 0.42);
aivision::colordesc AISensor__RED(2, 238, 46, 43, 10, 0.15);
aivision::colordesc AISensor__YELLOW(3, 241, 186, 54, 10, 0.19);
// AI Vision Declaration and Variables
vex::aivision AISensor(PORT14, AISensor__BLUE, AISensor__RED, AISensor__YELLOW);
bool blueRingDetected = false;
int noBlueRingTimes = 0;
int blueRingTimes = 0;
int blockCertaintyLevel = 0;

//AI Driving 

int look_for_blue_blocks() {
  while (true) {
    // Get a snapshot of all Blue Color objects.
    AISensor.takeSnapshot(AISensor__BLUE);
    Brain.Screen.clearScreen();
    Brain.Screen.setCursor(1, 1);
    Brain.Screen.print(AISensor.objectCount);
    // Check to make sure an object was detected in the snapshot before starting intake.
    if (AISensor.objectCount > 0) {
      blueRingDetected = true;
      intake_block_low_box();
      intake_block_high_box();
    }
    else
    {
      blueRingDetected = false;
      wait(2,seconds);
      intake_stop();
    }
    wait(5, msec);
  }
    return(0);
}

void AITest(){
  //Start a loop that is constantly looking for blue blocks
  while (true) {
    // Get a snapshot of all Blue Color objects.
    AISensor.takeSnapshot(AISensor__BLUE);
    // Check to make sure an object was detected before changing a class-wide field and starting the intake to pick it up.
    if (AISensor.objectCount > 0) {
      blueRingDetected = true;
      intake_block_low_box();
      intake_block_high_box();
    }
    //If no object is detected, set the boolean to false 
    else
    {
      blueRingDetected = false;
    }
    //Give the brain and sensors a break, give the boolean time to update
    wait(5, msec);

    //If an object is NOT detected, increment a counter used to make sure there is no block, keep turning to keep scanning
    if(blueRingDetected == false){
      noBlueRingTimes += 1;
      chassis.turn_right();
      //Make it clear that we are NOT SURE if we see a block
      blockCertaintyLevel = 0;
      //If we haven't seen a block for a while, go to another location and reset the no block certainty counter to 0
      if(noBlueRingTimes > 500){
      intake_stop();
      chassis.drive_with_voltage(6,6);
      wait(0.8,seconds);
      chassis.drive_stop(coast);
      noBlueRingTimes = 0;
    }
    }
    //If an object IS detected, increment a counter used to make sure there is a block
    if(blueRingDetected == true){
      blueRingTimes += 1;
      blockCertaintyLevel += 1;
      //If we see a block for a while but can't get it, let it go.
      if(blueRingTimes > 300){
      chassis.drive_with_voltage(-8,-1);
      wait(0.6,seconds);
      chassis.drive_stop(coast);
      blueRingTimes = 0;
      }
      //THEN, if we are CERTAIN that there is a block, go for it with the intake
      if (blockCertaintyLevel > 22){
        intake_block_low_box();
        intake_block_high_box();
        chassis.drive_with_voltage(6,6);
        wait(0.5,seconds);
        chassis.drive_stop(coast);
        //Once the block is picked up, set the certaintly level back to 0
        blockCertaintyLevel = 0;
      }
    }
    wait(5, msec);
  }
  
}