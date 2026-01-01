/*----------------------------------------------------------------------------*//*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       james                                                     */
/*    Created:      Mon Aug 31 2020                                           */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

// ---- START VEXCODE CONFIGURED DEVICES ----
// ---- END VEXCODE CONFIGURED DEVICES ----
#include "ai_functions.h"

using namespace vex;

// A global instance of competition
competition Competition;
ai::jetson  jetson_comms;


/*---------------------------------------------------------------------------*/
/*                             VEXcode Config                                */
/*                                                                           */
/*  Before you do anything else, start by configuring your motors and        */
/*  sensors. In VEXcode Pro V5, you can do this using the graphical          */
/*  configurer port icon at the top right. In the VSCode extension, you'll   */
/*  need to go to robot-config.cpp and robot-config.h and create the         */
/*  motors yourself by following the style shown. All motors must be         */
/*  properly reversed, meaning the drive should drive forward when all       */
/*  motors spin forward.                                                     */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                             JAR-Template Config                           */
/*                                                                           */
/*  Where all the magic happens. Follow the instructions below to input      */
/*  all the physical constants and values for your robot. You should         */
/*  already have configured your motors.                                     */
/*---------------------------------------------------------------------------*/

Drive chassis(

//Pick your drive setup from the list below:
//ZERO_TRACKER_NO_ODOM
//ZERO_TRACKER_ODOM
//TANK_ONE_FORWARD_ENCODER
//TANK_ONE_FORWARD_ROTATION
//TANK_ONE_SIDEWAYS_ENCODER
//TANK_ONE_SIDEWAYS_ROTATION
//TANK_TWO_ENCODER
//TANK_TWO_ROTATION
//HOLONOMIC_TWO_ENCODER
//HOLONOMIC_TWO_ROTATION
//
//Write it here:
ZERO_TRACKER_ODOM,

//Add the names of your Drive motors into the motor groups below, separated by commas, i.e. motor_group(Motor1,Motor2,Motor3).
//You will input whatever motor names you chose when you configured your robot using the sidebar configurer, they don't have to be "Motor1" and "Motor2".

//Left Motors:
motor_group(LeftFront, LeftBackBottom, LeftBackTop),

//Right Motors:
motor_group(RightFront, RightBackBottom, RightBackTop),

//Specify the PORT NUMBER of your inertial sensor, in PORT format (i.e. "PORT1", not simply "1"):
PORT5,

//Input your wheel diameter. (4" omnis are actually closer to 4.125"):
3.22,

//External ratio, must be in decimal, in the format of input teeth/output teeth.
//If your motor has an 84-tooth gear and your wheel has a 60-tooth gear, this value will be 1.4.
//If the motor drives the wheel directly, this value is 1:
0.667,

//Gyro scale, this is what your gyro reads when you spin the robot 360 degrees.
//For most cases 360 will do fine here, but this scale factor can be very helpful when precision is necessary.
360,

/*---------------------------------------------------------------------------*/
/*                                  PAUSE!                                   */
/*                                                                           */
/*  The rest of the drive constructor is for robots using POSITION TRACKING. */
/*  If you are not using position tracking, leave the rest of the values as  */
/*  they are.                                                                */
/*---------------------------------------------------------------------------*/

//If you are using ZERO_TRACKER_ODOM, you ONLY need to adjust the FORWARD TRACKER CENTER DISTANCE.

//FOR HOLONOMIC DRIVES ONLY: Input your drive motors by position. This is only necessary for holonomic drives, otherwise this section can be left alone.
//LF:      //RF:    
PORT1,     -PORT2,

//LB:      //RB: 
PORT3,     -PORT4,

//If you are using position tracking, this is the Forward Tracker port (the tracker which runs parallel to the direction of the chassis).
//If this is a rotation sensor, enter it in "PORT1" format, inputting the port below.
//If this is an encoder, enter the port as an integer. Triport A will be a "1", Triport B will be a "2", etc.
3,

//Input the Forward Tracker diameter (reverse it to make the direction switch):
2.75,

//Input Forward Tracker center distance (a positive distance corresponds to a tracker on the right side of the robot, negative is left.)
//For a zero tracker tank drive with odom, put the positive distance from the center of the robot to the right side of the drive.
//This distance is in inches:
6.25,

//Input the Sideways Tracker Port, following the same steps as the Forward Tracker Port:
1,

//Sideways tracker diameter (reverse to make the direction switch):
-2.75,

//Sideways tracker center distance (positive distance is behind the center of the robot, negative is in front):
5.5

);


/*----------------------------------------------------------------------------*/
// Create a robot_link on PORT1 using the unique name robot_32456_1
// The unique name should probably incorporate the team number
// and be at least 12 characters so as to generate a good hash
//
// The Demo is symetrical, we send the same data and display the same status on both
// manager and worker robots
// Comment out the following definition to build for the worker robot
#define  MANAGER_ROBOT    1

#if defined(MANAGER_ROBOT)
#pragma message("building for the manager")
ai::robot_link       link( PORT15, "robot_32456_1", linkType::manager );
#else
#pragma message("building for the worker")
ai::robot_link       link( PORT10, "robot_32456_1", linkType::worker );
#endif

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                          Auto_Isolation Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous isolation  */
/*  phase of a VEX AI Competition.                                           */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void auto_Isolation(void) {
  grabber_up();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();  
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen(); 
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  grabber_up();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  grabber_up();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  grabber_up();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  grabber_up();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();
  grabber_up();
  Brain.Screen.printAt(5,80, "isFilledLoader: %d", isFilledLoader());
  wait(3,sec);
  Brain.Screen.clearScreen();

  //step_1();
  //step_2();
  //step_3();

}


/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                        Auto_Interaction Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous interaction*/
/*  phase of a VEX AI Competition.                                           */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/


void auto_Interaction(void) {
  //chassis.set_coordinates(GPS.xPosition(), GPS.yPosition(), GPS.heading());
  // Add functions for interaction phase
}


/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                          AutonomousMain Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous phase of   */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*---------------------------------------------------------------------------*/

bool firstAutoFlag = true;

void autonomousMain(void) {
  // ..........................................................................
  // The first time we enter this function we will launch our Isolation routine
  // When the field goes disabled after the isolation period this task will die
  // When the field goes enabled for the second time this task will start again
  // and we will enter the interaction period. 
  // ..........................................................................

  if(firstAutoFlag)
    auto_Isolation();
  else 
    auto_Interaction();

  firstAutoFlag = false;
}


/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void usercontrol(void) {
  // User control code here, inside the loop
  Intake.setVelocity(90, percent);
  BackRoller.setVelocity(90, percent);
  FrontRoller.setVelocity(90, percent);
  LowBox.setVelocity(90, percent);
  HighBox.setVelocity(90, percent);
  LoaderRoller.setVelocity(90, percent);
  while (1) {
    // This is the main execution loop for the user control program.
    // Each time through the loop your program should update motor + servo
    // values based on feedback from the joysticks.

    // ........................................................................
    Controller.ButtonL1.pressed(intake_block_low_box);
    Controller.ButtonL1.released(intake_stop);
    Controller.ButtonL2.pressed(intake_block_high_box);
    Controller.ButtonL2.released(intake_stop);
    Controller.ButtonR1.pressed(score_low_from_low_box);
    Controller.ButtonR1.released(intake_stop);
    Controller.ButtonR2.pressed(score_low_from_high_box);
    Controller.ButtonR2.released(intake_stop);
    Controller.ButtonUp.pressed(score_mid_from_low_box);
    Controller.ButtonUp.released(intake_stop);
    Controller.ButtonDown.pressed(score_mid_from_high_box);
    Controller.ButtonDown.released(intake_stop);
    Controller.ButtonLeft.pressed(score_high_from_low_box);
    Controller.ButtonLeft.released(intake_stop);
    Controller.ButtonRight.pressed(score_high_from_high_box);
    Controller.ButtonRight.released(intake_stop);
    Controller.ButtonA.pressed(score_loader_from_low_box);
    Controller.ButtonA.released(intake_stop);
    Controller.ButtonB.pressed(score_loader_from_high_box);
    Controller.ButtonB.released(intake_stop);
    Controller.ButtonX.pressed(grab_stack);
    Controller.ButtonY.pressed(grabber_up);
   
    chassis.control_tank();

    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}


int main() {

  // local storage for latest data from the Jetson Nano
  static AI_RECORD local_map;

  // Run at about 15Hz
  int32_t loop_time = 33;

  // start the status update display
  //thread t1(dashboardTask);

  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomousMain);
  Competition.drivercontrol(usercontrol);

  // print through the controller to the terminal (vexos 1.0.12 is needed)
  // As USB is tied up with Jetson communications we cannot use
  // printf for debug.  If the controller is connected
  // then this can be used as a direct connection to USB on the controller
  // when using VEXcode.
  //
  //FILE *fp = fopen("/dev/serial2","wb");
  this_thread::sleep_for(loop_time);

  vexcodeInit();
  default_constants();

  while(1) {
      // get last map data
      //jetson_comms.get_data( &local_map );
      // set our location to be sent to partner robot
      link.set_remote_location( local_map.pos.x, local_map.pos.y, local_map.pos.az, local_map.pos.status );

      //fprintf(fp, "%.2f %.2f %.2f\n", local_map.pos.x, local_map.pos.y, local_map.pos.az);

      // request new data    
      // NOTE: This request should only happen in a single task.    
      jetson_comms.request_map();

      // Allow other tasks to run
      this_thread::sleep_for(loop_time);
  }
}