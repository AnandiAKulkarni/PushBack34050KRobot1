using namespace vex;

extern brain Brain;
extern controller Controller;
//Drivetrain motors
extern motor LeftFront;
extern motor LeftBackBottom;
extern motor LeftBackTop;
extern motor RightFront;
extern motor RightBackBottom;
extern motor RightBackTop;
//Intake motors
extern motor Intake;
extern motor LowBox;
extern motor HighBox;
extern motor LoaderRoller;
extern motor FrontRoller;
extern motor BackRoller;
extern motor leftWing;
extern motor rightWing;
// //Pistons
// extern digital_out IntakePiston;
// extern digital_out HighPiston;
// //AI Vision
extern aivision AISensor;
extern optical VisionSensor;
extern gps GPSSensor;

//To set up a motor called LeftFront here, you'd use
//extern motor LeftFront;

//Add your devices below, and don't forget to do the same in robot-config.cpp:



void  vexcodeInit( void );