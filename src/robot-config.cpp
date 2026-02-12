#include "vex.h"

using namespace vex;
using signature = vision::signature;
using code = vision::code;

// A global instance of brain used for printing to the V5 Brain screen.
brain  Brain;
controller Controller = controller();

//The motor constructor takes motors as (port, ratio, reversed), so for example
//motor LeftFront = motor(PORT1, ratio6_1, false);

//Add your devices below, and don't forget to do the same in robot-config.h:
//Drivetrain motors
motor LeftFront = motor(PORT16, ratio6_1, true);
motor LeftBackTop = motor(PORT14, ratio6_1, false);
motor LeftBackBottom = motor(PORT15, ratio6_1, true);
motor RightFront = motor(PORT20, ratio6_1, false);
motor RightBackBottom = motor(PORT19, ratio6_1, false);
motor RightBackTop = motor(PORT18, ratio6_1, true);
//Intake motors
motor Intake = motor(PORT10, ratio18_1, false);
motor LowBox = motor(PORT13, ratio18_1, true);
motor HighBox = motor(PORT7, ratio18_1, true);
motor LoaderRoller = motor(PORT8, ratio18_1, true);
motor FrontRoller = motor(PORT9, ratio18_1, true);
motor BackRoller = motor(PORT6, ratio18_1, false);
motor grabber = motor(PORT4, ratio18_1, false);

// //Pistons
// digital_out IntakePiston = digital_out(Brain.ThreeWirePort.H);
// digital_out HighPiston = digital_out(Brain.ThreeWirePort.G);
// //AI Vision
// aivision::colordesc AISensor__BLUE(1, 31, 159, 192, 19, 0.42);
// aivision::colordesc AISensor__RED(2, 238, 46, 43, 10, 0.15);
// aivision::colordesc AISensor__YELLOW(3, 241, 186, 54, 10, 0.19);
// vex::aivision AISensor(PORT11, AISensor__BLUE, AISensor__RED, AISensor__YELLOW);
optical VisionSensor = optical(PORT2);
// //GPS
<<<<<<< Updated upstream
gps GPS = gps(PORT11,0.00, -7.00, inches, 180.00);
distance FrontDistance = distance(PORT1);
distance LeftDistance = distance(PORT21);
distance RightDistance = distance(PORT17);
inertial InertialSensor = inertial(PORT5);
=======
gps GPSSensor = gps(PORT11,0.00, 0.00, mm, 180.00);
>>>>>>> Stashed changes

void vexcodeInit( void ) {
  Intake.setVelocity(90, percent);
  BackRoller.setVelocity(90, percent);
  FrontRoller.setVelocity(90, percent);
  LowBox.setVelocity(90, percent);
  HighBox.setVelocity(90, percent);
  LoaderRoller.setVelocity(90, percent);
  InertialSensor.calibrate();
}