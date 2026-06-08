#include "vex.h"
#include "ai_functions.h"
const float MAP_LOADER_Y_ABS = 48;
const float MAP_HG_Y_ABS = 48; //vex official value is 48
const float MAP_LOADER_x_ABS = 55;
const float MAP_HG_X_ABS = 40;
const float FRONT_SENSOR_OFFSET = 6; 
const float LEFT_SENSOR_OFFSET  = 7.50;
const float RIGHT_SENSOR_OFFSET = 7.50;
const double FIELD_WIDTH = 144;
const double WALL_TO_CENTER = FIELD_WIDTH / 2.0;

//--------------------------------------------------------------------------------------------------
// Testing + Helper Functions
//--------------------------------------------------------------------------------------------------

/**
 * Sets constants to be more effective for odom movements.
 * For functions like drive_to_point(), it's often better to have
 * a slower max_voltage and greater settle_error than you would otherwise.
 */

void odom_constants(){
  default_constants();
  chassis.heading_max_voltage = 10;
  chassis.drive_max_voltage = 8;
  chassis.drive_settle_error = 3;
  chassis.boomerang_lead = .5;
  chassis.drive_min_voltage = 0;
}

bool robot_in_range(float x, float y, float dist){
  if(chassis.get_X_position() > x - dist && chassis.get_X_position() < x + dist && chassis.get_Y_position() > y - dist && chassis.get_Y_position() < y + dist) {
    return true;
  }
  return false;
}

double toRadians(double degrees) {
  return degrees * (M_PI / 180.0);
}

// Helper to normalize angles to [0, 360)
double normalizeAngle(double angle) {
    while (angle < 0) angle += 360;
    while (angle >= 360) angle -= 360;
    return angle;
}

void set_robot_dist_pos(float maxDist, float xRange, float yRange)  {
set_robot_dist_pos(maxDist, maxDist, maxDist, xRange,  yRange);
}

void set_robot_dist_pos(float maxFDist, float maxLDist, float maxRDist, float xRange, float yRange) {
    // --- CONSTANTS ---
    const double FIELD_RADIUS = 72.0;    // Distance from center to any wall (inches)

    
    // --- VARIABLES FOR AVERAGING ---
    double sumX = 0, sumY = 0;
    int countX = 0, countY = 0;

    // 1. Get Robot Heading
    double robotHeading = chassis.get_absolute_heading(); // 0-360 degrees

    // 2. Define Sensors in a structure to loop through them easily
    // {Raw Distance, Relative Angle (deg), Distance from Center to Sensor}
    struct Sensor {
        double rawDist;
        double mountAngle;
        double offsetDist;
        double maxDist;

    };

    Sensor sensors[] = {
        {FrontDistance.objectDistance(inches),   0.0, FRONT_SENSOR_OFFSET, maxFDist}, // Front
        {LeftDistance.objectDistance(inches),  -90.0, LEFT_SENSOR_OFFSET, maxLDist},  // Left points -90 relative to front
        {RightDistance.objectDistance(inches),  90.0, RIGHT_SENSOR_OFFSET, maxRDist}  // Right points +90 relative to front
    };
    
    // 3. Process Each Sensor
    int cardinal;
    for (Sensor s : sensors) {
        // Skip invalid readings
        if (s.rawDist <= 0 || s.rawDist > s.maxDist) continue;

        // A. Calculate Global Angle of this specific sensor
        double globalAngle = normalizeAngle(robotHeading + s.mountAngle);

        // B. Find which cardinal direction (0, 90, 180, 270) this sensor is closest to
        // 0=North, 90=East, 180=South, 270=West
        cardinal = (int)(round(globalAngle / 90.0) * 90) % 360;

        // C. Calculate Tilt (Error) for accurate distance
        // The difference between the actual angle and the perfect wall angle
        double tiltDeg = globalAngle - cardinal; 
        double tiltRad = toRadians(tiltDeg);

        // D. Calculate Perpendicular Distance to the wall
        double perpDist = s.rawDist * cos(tiltRad);
        double totalDistFromCenter = perpDist + s.offsetDist;

        // E. Update X or Y based on which wall we are hitting
        switch (cardinal) {
            case 0: // Facing NORTH Wall (+Y)
                // We are below the wall, so subtract distance from wall's Y
                sumY += (FIELD_RADIUS - totalDistFromCenter);
                countY++;
                break;

            case 90: // Facing EAST Wall (+X)
                // We are to the left of the wall
                sumX += (FIELD_RADIUS - totalDistFromCenter);
                countX++;
                break;

            case 180: // Facing SOUTH Wall (-Y)
                // We are above the wall, so add distance to wall's Y
                sumY += (-FIELD_RADIUS + totalDistFromCenter);
                countY++;
                break;

            case 270: // Facing WEST Wall (-X)
                // We are to the right of the wall
                sumX += (-FIELD_RADIUS + totalDistFromCenter);
                countX++;
                break;
        }
    }

    // 4. Apply Updates
    // Only update if we got valid readings for that axis
    //if (countX > 0) chassis.odom.X_position = sumX / countX;
    //if (countY > 0) chassis.odom.Y_position = sumY / countY;
    if(countX > 0 && sumX / countX > chassis.get_X_position()-xRange && sumX / countX < chassis.get_X_position()+xRange) {
      chassis.set_coordinates(sumX / countX, chassis.get_Y_position(), chassis.get_absolute_heading());
    } else {
        Brain.Screen.printAt(5,180, "Xgap too much");
        printPosition(sumX / countX, sumY / countY);
        // wait(5,sec);// uncomment when debugging
    }
    if(countY > 0 && sumY / countY > chassis.get_Y_position()-yRange && sumY / countY < chassis.get_Y_position()+yRange) {
      chassis.set_coordinates(chassis.get_X_position(), sumY / countY, chassis.get_absolute_heading());
    } else {
        Brain.Screen.printAt(5,200, "Ygap too much");
        printPosition(sumX / countX, sumY / countY);
        // wait(5,sec); //uncomment when debugging
    }
    
    printPosition(sumX / countX, sumY / countY);
    wait(0.1,sec);
}

void printPosition(float newX, float newY) {
    Brain.Screen.printAt(5,20, "Odom x: %f", chassis.get_X_position());
    Brain.Screen.printAt(5,40, "Odom y: %f", chassis.get_Y_position());
    Brain.Screen.printAt(5,60, "Odom Heading: %f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5,80, "new x: %f", newX);
    Brain.Screen.printAt(5,100, "new y: %f", newY);
    Brain.Screen.printAt(5,120, "front dist %f", FrontDistance.objectDistance(inches));
    Brain.Screen.printAt(5,140, "left dist: %f", LeftDistance.objectDistance(inches));
    Brain.Screen.printAt(5,160, "right dist: %f", RightDistance.objectDistance(inches));
}

void grabber_test(){
  grabber_up();
  chassis.drive_distance(16);
  chassis.drive_distance(4,chassis.get_absolute_heading(),4,4);
  grab_stack();
  intake_block_low_box();
  chassis.drive_distance(10);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(10);
}

//--------------------------------------------------------------------------------------------------
// Accessor Functions
//--------------------------------------------------------------------------------------------------

float get_MAP_LOADER_Y_ABS(){
  return MAP_LOADER_Y_ABS;
}

float get_MAP_LOADER_X_ABS(){
  return MAP_LOADER_x_ABS;
}

float get_MAP_HG_Y_ABS(){
  return MAP_HG_Y_ABS;
}

float get_MAP_HG_X_ABS(){
  return MAP_HG_X_ABS;
}

//--------------------------------------------------------------------------------------------------
// Stack Grabber Functions
//--------------------------------------------------------------------------------------------------

void grab_stack(){ //grabber goes down
  grabber.spin(forward,90,percent);
  chassis.drive_distance(5,chassis.get_absolute_heading(), 2.5, 2.5);
  grabber.spin(forward,20,percent);
}

void grabber_up(){
  grabber.spin(reverse,60,percent);
  wait(.8,sec);
  grabber.spin(reverse,5,percent);
}

void pick_up_stack(){
  //intake_block_low_box();
  grab_stack();
  //vex:: task color_sort= task(color_sort);
  chassis.drive_distance(2);
}

//--------------------------------------------------------------------------------------------------
// Intake Functions
//--------------------------------------------------------------------------------------------------

//Intake and scoring functions
void intake_block_high_box(){
  Intake.spin(forward);
  LowBox.spin(reverse);
  BackRoller.spin(forward);
  FrontRoller.spin(forward);
  HighBox.spin(forward);
}

void intake_block_low_box(){
  Intake.spin(forward);
  LowBox.spin(forward);
}

void intake_stop(){
  BackRoller.stop(coast);
  Intake.stop(coast);
  FrontRoller.stop(coast);
  LoaderRoller.stop(coast);
  HighBox.stop(coast);
  LowBox.stop(coast);
  
}

//--------------------------------------------------------------------------------------------------
// Intake Functions
//--------------------------------------------------------------------------------------------------

void score_low_from_low_box(float p){
  Intake.spin(reverse, p, percent); //used to have no percent
  LowBox.spin(reverse, p, percent);
}

void score_mid_from_low_box(float p){
  Intake.spin(forward, p, percent);
  LowBox.spin(reverse, p, percent);
  BackRoller.spin(forward, p, percent);
  FrontRoller.spin(reverse, p, percent);
}

void score_high_from_low_box(float p){
  Intake.spin(forward,p,percent);
  LowBox.spin(reverse,p,percent); 
  FrontRoller.spin(forward,0.7*p,percent);
  LoaderRoller.spin(reverse,p,percent);
  BackRoller.spin(forward,0.4*p,percent);
  //HighBox.spin(forward,0.5 *p,percent);
}

void score_loader_from_low_box(float p){
  Intake.spin(forward, p, percent);
  LowBox.spin(reverse, p, percent);
  BackRoller.spin(forward, 0.8*p, percent);
  FrontRoller.spin(forward, 0.5*p, percent);
  LoaderRoller.spin(forward, p, percent);
  HighBox.spin(reverse,p, percent);
}

void score_low_from_high_box(float p){
  Intake.spin(reverse, p, percent);
  HighBox.spin(reverse, p, percent);
  BackRoller.spin(reverse, p, percent);
  FrontRoller.spin(reverse, p, percent);
  
}

void score_mid_from_high_box(float p){
  Intake.spin(forward, p, percent);
  HighBox.spin(reverse, p, percent);
  BackRoller.spin(reverse, p, percent);
  FrontRoller.spin(reverse, p, percent);
}

void score_high_from_high_box(float p){
  Intake.spin(forward, p, percent);
  HighBox.spin(reverse, p, percent);
  FrontRoller.spin(forward, p, percent);
  LoaderRoller.spin(reverse, p, percent);
}

void score_high_from_high_box_isolation(float p){
  //Intake.spin(forward, p, percent);
  HighBox.spin(reverse, p, percent);
  FrontRoller.spin(forward, p, percent);
  LoaderRoller.spin(reverse, p, percent);
}

void score_loader_from_high_box(float p){
  Intake.spin(reverse, p, percent);
  HighBox.spin(reverse, 0.5*p, percent); 
  BackRoller.spin(reverse, 0.5*p, percent);
  FrontRoller.spin(forward, 0.3*p, percent);
  LoaderRoller.spin(forward, p, percent);
}

void score_low_from_low_box(){
    float p = 100;
  Intake.spin(reverse, p, percent); //used to have no percent
  LowBox.spin(reverse, p, percent);
}

void score_mid_from_low_box(){
    float p = 100;
  Intake.spin(forward, p, percent);
  LowBox.spin(reverse, p, percent);
  BackRoller.spin(forward, p, percent);
  FrontRoller.spin(reverse, p, percent);
}

void score_high_from_low_box(){
    float p = 100;
  Intake.spin(forward,p,percent);
  LowBox.spin(reverse,p,percent); 
  FrontRoller.spin(forward,0.7*p,percent);
  LoaderRoller.spin(reverse,p,percent);
  BackRoller.spin(reverse,0.1*p,percent);
  //HighBox.spin(forward,0.5 *p,percent);
}

void score_loader_from_low_box(){
    float p = 100;
  Intake.spin(forward, p, percent);
  LowBox.spin(reverse, p, percent);
  BackRoller.spin(forward, 0.8*p, percent);
  FrontRoller.spin(forward, 0.5*p, percent);
  LoaderRoller.spin(forward, p, percent);
  HighBox.spin(reverse,0.5* p, percent);
}

void score_low_from_high_box(){
    float p = 100;
  Intake.spin(reverse, p, percent);
  HighBox.spin(reverse, p, percent);
  BackRoller.spin(reverse, p, percent);
  FrontRoller.spin(reverse, p, percent);
  
}

void score_mid_from_high_box(){
  float p = 100;
  Intake.spin(forward, p, percent);
  HighBox.spin(reverse, p, percent);
  BackRoller.spin(reverse, p, percent);
  FrontRoller.spin(reverse, p, percent);
}

void score_high_from_high_box(){
  float p = 100;
  Intake.spin(forward, p, percent);
  HighBox.spin(reverse, p, percent);
  FrontRoller.spin(forward, p, percent);
  LoaderRoller.spin(reverse, p, percent);
}

void score_high_from_high_box_isolation(){
  float p = 100;
  //Intake.spin(forward, p, percent);
  HighBox.spin(reverse, p, percent);
  FrontRoller.spin(forward, p, percent);
  LoaderRoller.spin(reverse, p, percent);
}

void score_loader_from_high_box(){
  float p=100;
  Intake.spin(reverse, p, percent);
  HighBox.spin(reverse, 0.5*p, percent); 
  BackRoller.spin(reverse, 0.5*p, percent);
  FrontRoller.spin(forward, 0.3*p, percent);
  LoaderRoller.spin(forward, p, percent);
}


//--------------------------------------------------------------------------------------------------
// Location Functions
//--------------------------------------------------------------------------------------------------


void go_to_BL_loader(){
  odom_constants();
  go_to_pos(MAP_LOADER_x_ABS,-MAP_LOADER_Y_ABS+0.5,90);
  chassis.drive_distance(4.5);
}

void go_to_RR_loader(){
  odom_constants();
  go_to_pos(-MAP_LOADER_x_ABS,-MAP_LOADER_Y_ABS-0.5,270); //offset val used to be -0.3 y val
  chassis.drive_distance(4.5);
}

void go_to_RL_loader(){
  odom_constants();
  go_to_pos(-MAP_LOADER_x_ABS, MAP_LOADER_Y_ABS-0.5,270);//was -0.5 y val offset
  chassis.drive_distance(4.5);
}

void go_to_BR_loader(){
  odom_constants();
  go_to_pos(MAP_LOADER_x_ABS,MAP_LOADER_Y_ABS-0.5,90);
  chassis.drive_distance(4.5);
}

void go_to_BR_high_goal(){
  odom_constants();
  go_to_pos(MAP_HG_X_ABS,MAP_HG_Y_ABS,270);
  chassis.drive_distance(9); 
}

void go_to_BL_high_goal(){
  odom_constants();
  go_to_pos(MAP_HG_X_ABS,-MAP_HG_Y_ABS,270);
  chassis.drive_distance(9); 
}

void go_to_RR_high_goal(){
  odom_constants();
  go_to_pos(-MAP_HG_X_ABS-0.5,-MAP_HG_Y_ABS+0.5,90);
  chassis.drive_distance(9); 
}

void go_to_RR_high_goal_skills(){
  odom_constants();
  go_to_pos(-MAP_HG_X_ABS-0.5,-MAP_HG_Y_ABS-0.3,90);
  chassis.drive_distance(9); 
}

void go_to_RL_high_goal(){
  odom_constants();
  go_to_pos(-MAP_HG_X_ABS,MAP_HG_Y_ABS,90);
  chassis.drive_distance(9); 
}

void go_to_red_mid_goal(){
  odom_constants();
  go_to_pos(-24,24,135);
  chassis.drive_distance(13);
}

void go_to_blue_mid_goal(){
  odom_constants();
  go_to_pos(24,-24,315);
  chassis.drive_distance(13);
}

void go_to_red_low_goal(){
  odom_constants();
  go_to_pos(-24,-24,45);
  chassis.drive_distance(13); //tested
}

void go_to_blue_low_goal(){
  odom_constants();
  go_to_pos(24,24,225);
  chassis.drive_distance(13);
}

void go_to_pos(float x, float y, float heading){
  chassis.turn_to_point(x,y);
  chassis.drive_distance(hypot(x-chassis.get_kalman_x_pos(),y-chassis.get_kalman_y_pos()));
  chassis.turn_to_angle(heading);
}

void go_to_pos_turn_slow(float x, float y){
  chassis.turn_to_point(x,y,0,5,1, 200, 3000);
  chassis.drive_distance(hypot(x-chassis.get_kalman_x_pos(),y-chassis.get_kalman_y_pos()));
}

void go_to_pos(float x, float y) {
  chassis.turn_to_point(x,y);
  chassis.drive_distance(hypot(x-chassis.get_kalman_x_pos(),y-chassis.get_kalman_y_pos()));
}

void go_to_pos_slow_wp_iso(float x, float y, float heading){
  odom_constants();
  chassis.turn_to_point(x,y);
  chassis.drive_distance(hypot(x-chassis.get_kalman_x_pos(),y-chassis.get_kalman_y_pos()));
  chassis.turn_to_angle(heading,5);
}

//--------------------------------------------------------------------------------------------------
// Color Sort Functions
//--------------------------------------------------------------------------------------------------

//auto intakes, make sure to not change intake during this. Red blocksTo Top, Blue to bottom
int color_sort(GGColor lb){
  VisionSensor.setLightPower(100, percent);
  intake_stop();
  bool lowBoxCheck = false;
  bool highBoxCheck = false;
  while(true){
  bool redCheck = (VisionSensor.hue() > 340 || VisionSensor.hue() < 10);
  bool blueCheck = (VisionSensor.hue() > 200 && VisionSensor.hue() < 240);
  if(lb == GGColor::Red){
    lowBoxCheck = redCheck;
    highBoxCheck = blueCheck;
  }
  if(lb == GGColor::Blue){
    lowBoxCheck = blueCheck;
    highBoxCheck = redCheck;
  }
  BackRoller.spin(forward,100,percent);
  FrontRoller.spin(forward,20,percent);
  HighBox.spin(forward);
  LoaderRoller.spin(forward,2,percent);
  //If low box block detected, move into low box
  if ((VisionSensor.isNearObject() && lowBoxCheck)){
    Intake.spin(forward,78,percent);
    LowBox.spin(forward,100,percent);
  }
  else if((VisionSensor.isNearObject() && highBoxCheck)){
    Intake.spin(forward,93,percent);
    LowBox.spin(reverse,80,percent);
  }
  else{
    Intake.spin(forward,93,percent);
    LowBox.spin(forward,80,percent);
  }
  wait(5,msec);
}
  return 0;
}

int color_sort_blue_bottom(){
  color_sort(GGColor::Blue);
  return 0;
}

int color_sort_skills(){
  VisionSensor.setLightPower(100, percent);
  intake_stop();
  bool lowBoxCheck = false;
  bool highBoxCheck = false;
  while(true){
    bool redCheck = (VisionSensor.hue() > 340 || VisionSensor.hue() < 10);
    bool blueCheck = (VisionSensor.hue() > 200 && VisionSensor.hue() < 240);
    
    lowBoxCheck = blueCheck;
    highBoxCheck = redCheck;
    
    BackRoller.spin(forward,100,percent);
    FrontRoller.spin(forward,20,percent);
    HighBox.spin(forward);
    LoaderRoller.spin(forward,2,percent);
    //If low box block detected, move into low box
    if ((VisionSensor.isNearObject() && lowBoxCheck)){
      Intake.spin(forward,78,percent);
      LowBox.spin(forward,100,percent);
    }
    else if((VisionSensor.isNearObject() && highBoxCheck)){
      Intake.spin(forward,93,percent);
      LowBox.spin(reverse,80,percent);
    }
    else{
      Intake.spin(forward,93,percent);
      LowBox.spin(forward,80,percent);
    }
    wait(5,msec);
}
  return 0;
}

int color_sort_red_bottom(){
  color_sort(GGColor::Red);
  return 0;
}

void drive_until_bump(float angle) { 
  chassis.drive_with_voltage(3,3);
  
  // Allow time for motors to spin up so we don't trigger false positives
  wait(200, msec);

  bool bumping = false;
  
  while (!bumping) {
    if (LeftFront.current(amp) >= 1 || RightFront.current(amp) >= 1) {
      chassis.drive_stop(brake);
      //RollerFrontBottom.spin(reverse);
      chassis.drive_distance(-5);
      //chassis.turn_to_angle(angle);
      chassis.drive_distance(5);
      //RollerFrontBottom.stop();
      bumping = true;
    }
    wait(20, msec);
  }
}

void set_robot_dist_pos_goal() {
    // --- CONSTANTS ---
    const double FIELD_RADIUS = 72.0;    // Distance from center to any wall (inches)
    const double MAX_DIST = 68.0;        // Ignore readings beyond this (inches)
    
    // --- VARIABLES FOR AVERAGING ---
    double sumX = 0, sumY = 0;
    int countX = 0, countY = 0;

    // 1. Get Robot Heading
    double robotHeading = chassis.get_absolute_heading(); // 0-360 degrees

    // 2. Define Sensors in a structure to loop through them easily
    // {Raw Distance, Relative Angle (deg), Distance from Center to Sensor}
    struct Sensor {
        double rawDist;
        double mountAngle;
        double offsetDist;
    };

    Sensor sensors[] = {
        {FrontDistance.objectDistance(inches),   0.0, FRONT_SENSOR_OFFSET}, // Front
        {LeftDistance.objectDistance(inches),  -90.0, LEFT_SENSOR_OFFSET},  // Left points -90 relative to front
        {RightDistance.objectDistance(inches),  90.0, RIGHT_SENSOR_OFFSET}  // Right points +90 relative to front
    };
    
    // 3. Process Each Sensor
    int cardinal;
    for (Sensor s : sensors) {
        // Skip invalid readings
        if (s.rawDist <= 0 || s.rawDist > MAX_DIST) continue;

        // A. Calculate Global Angle of this specific sensor
        double globalAngle = normalizeAngle(robotHeading + s.mountAngle);

        // B. Find which cardinal direction (0, 90, 180, 270) this sensor is closest to
        // 0=North, 90=East, 180=South, 270=West
        cardinal = (int)(round(globalAngle / 90.0) * 90) % 360;

        // C. Calculate Tilt (Error) for accurate distance
        // The difference between the actual angle and the perfect wall angle
        double tiltDeg = globalAngle - cardinal; 
        double tiltRad = toRadians(tiltDeg);

        // D. Calculate Perpendicular Distance to the wall
        double perpDist = s.rawDist * cos(tiltRad);
        double totalDistFromCenter = perpDist + s.offsetDist;

        // E. Update X or Y based on which wall we are hitting
        switch (cardinal) {
            case 0: // Facing NORTH Wall (+Y)
                // We are below the wall, so subtract distance from wall's Y
                sumY += (FIELD_RADIUS - totalDistFromCenter);
                countY++;
                break;

            case 90: // Facing EAST Wall (+X)
                // We are to the left of the wall
                sumX += (FIELD_RADIUS - totalDistFromCenter);
                countX++;
                break;

            case 180: // Facing SOUTH Wall (-Y)
                // We are above the wall, so add distance to wall's Y
                sumY += (-FIELD_RADIUS + totalDistFromCenter);
                countY++;
                break;

            case 270: // Facing WEST Wall (-X)
                // We are to the right of the wall
                sumX += (-FIELD_RADIUS + totalDistFromCenter);
                countX++;
                break;
        }
    }

    // 4. Apply Updates
    // Only update if we got valid readings for that axis
    //if (countX > 0) chassis.odom.X_position = sumX / countX;
    //if (countY > 0) chassis.odom.Y_position = sumY / countY;
    if(countX > 0 && sumX / countX > chassis.get_X_position()-7 && sumX / countX < chassis.get_X_position()+7) {
      chassis.set_coordinates(sumX / countX, chassis.get_Y_position(), chassis.get_absolute_heading());
    }
    if(countY > 0 && sumY / countY > chassis.get_Y_position()-7 && sumY / countY < chassis.get_Y_position()+7) {
      chassis.set_coordinates(chassis.get_X_position(), sumY / countY, chassis.get_absolute_heading());
    }
// Brain.Screen.clearScreen();
    Brain.Screen.printAt(5,20, "Odom x: %f", chassis.get_X_position());
    Brain.Screen.printAt(5,40, "Odom y: %f", chassis.get_Y_position());
    Brain.Screen.printAt(5,60, "Odom Heading: %f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5,80, "new x: %f", sumX / countX);
    Brain.Screen.printAt(5,100, "new y: %f", sumY / countY);
    Brain.Screen.printAt(5,120, "left dist: %f", LeftDistance.objectDistance(inches));
    Brain.Screen.printAt(5,140, "right dist: %f", RightDistance.objectDistance(inches));
    Brain.Screen.printAt(5,160, "front dist: %f",FrontDistance.objectDistance(inches));
}

void set_robot_dist_pos_low_range() {
    // --- CONSTANTS ---
    const double FIELD_RADIUS = 72.0;    // Distance from center to any wall (inches)
    const double MAX_DIST = 48.0;        // Ignore readings beyond this (inches)
    
    // --- VARIABLES FOR AVERAGING ---
    double sumX = 0, sumY = 0;
    int countX = 0, countY = 0;

    // 1. Get Robot Heading
    double robotHeading = chassis.get_absolute_heading(); // 0-360 degrees

    // 2. Define Sensors in a structure to loop through them easily
    // {Raw Distance, Relative Angle (deg), Distance from Center to Sensor}
    struct Sensor {
        double rawDist;
        double mountAngle;
        double offsetDist;
    };

    Sensor sensors[] = {
        {FrontDistance.objectDistance(inches),   0.0, FRONT_SENSOR_OFFSET}, // Front
        {LeftDistance.objectDistance(inches),  -90.0, LEFT_SENSOR_OFFSET},  // Left points -90 relative to front
        {RightDistance.objectDistance(inches),  90.0, RIGHT_SENSOR_OFFSET}  // Right points +90 relative to front
    };
    
    // 3. Process Each Sensor
    int cardinal;
    for (Sensor s : sensors) {
        // Skip invalid readings
        if (s.rawDist <= 0 || s.rawDist > MAX_DIST) continue;

        // A. Calculate Global Angle of this specific sensor
        double globalAngle = normalizeAngle(robotHeading + s.mountAngle);

        // B. Find which cardinal direction (0, 90, 180, 270) this sensor is closest to
        // 0=North, 90=East, 180=South, 270=West
        cardinal = (int)(round(globalAngle / 90.0) * 90) % 360;

        // C. Calculate Tilt (Error) for accurate distance
        // The difference between the actual angle and the perfect wall angle
        double tiltDeg = globalAngle - cardinal; 
        double tiltRad = toRadians(tiltDeg);

        // D. Calculate Perpendicular Distance to the wall
        double perpDist = s.rawDist * cos(tiltRad);
        double totalDistFromCenter = perpDist + s.offsetDist;

        // E. Update X or Y based on which wall we are hitting
        switch (cardinal) {
            case 0: // Facing NORTH Wall (+Y)
                // We are below the wall, so subtract distance from wall's Y
                sumY += (FIELD_RADIUS - totalDistFromCenter);
                countY++;
                break;

            case 90: // Facing EAST Wall (+X)
                // We are to the left of the wall
                sumX += (FIELD_RADIUS - totalDistFromCenter);
                countX++;
                break;

            case 180: // Facing SOUTH Wall (-Y)
                // We are above the wall, so add distance to wall's Y
                sumY += (-FIELD_RADIUS + totalDistFromCenter);
                countY++;
                break;

            case 270: // Facing WEST Wall (-X)
                // We are to the right of the wall
                sumX += (-FIELD_RADIUS + totalDistFromCenter);
                countX++;
                break;
        }
    }

    // 4. Apply Updates
    // Only update if we got valid readings for that axis
    //if (countX > 0) chassis.odom.X_position = sumX / countX;
    //if (countY > 0) chassis.odom.Y_position = sumY / countY;
    if(countX > 0 && sumX / countX > chassis.get_X_position()-5 && sumX / countX < chassis.get_X_position()+5) {
      chassis.set_coordinates(sumX / countX, chassis.get_Y_position(), chassis.get_absolute_heading());
    }
    if(countY > 0 && sumY / countY > chassis.get_Y_position()-5 && sumY / countY < chassis.get_Y_position()+5) {
      chassis.set_coordinates(chassis.get_X_position(), sumY / countY, chassis.get_absolute_heading());
    }
// Brain.Screen.clearScreen();
   Brain.Screen.printAt(5,20, "Odom x: %f", chassis.get_X_position());
   Brain.Screen.printAt(5,40, "Odom y: %f", chassis.get_Y_position());
    Brain.Screen.printAt(5,60, "Odom Heading: %f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5,80, "new x: %f", sumX / countX);
    Brain.Screen.printAt(5,100, "new y: %f", sumY / countY);
    Brain.Screen.printAt(5,120, "left dist: %f", LeftDistance.objectDistance(inches));
   Brain.Screen.printAt(5,140, "right dist: %f", RightDistance.objectDistance(inches));
   Brain.Screen.printAt(5,160, "front dist: %f",FrontDistance.objectDistance(inches));
}

void fix_roller_jam(int seconds){ 
  score_high_from_low_box(100);
  
  // Allow time for motors to spin up so we don't trigger false positives
  wait(200, msec);

  for(int i = 0; i < 10*seconds; i++){
    score_high_from_low_box(100);
    if(LowBox.current(amp) >= 2 || FrontRoller.current(amp) >= 1.8){
      LowBox.spin(forward, 100, percent);
      wait(0.6, sec);
      
      i = i + 6;
    }
    wait(0.1,sec);
  }
}

void drive_until_bump() {
  chassis.drive_with_voltage(3,3);
  
  // Allow time for motors to spin up so we don't trigger false positives
  wait(200, msec);

  bool bumping = false;
  
  while (!bumping) {
    // electric_current_units::amp
    Brain.Screen.clearScreen();
    Brain.Screen.print(LeftFront.current(amp));
    if (LeftFront.current(amp) >= 1 || RightFront.current(amp) >= 1) {
      chassis.drive_stop(brake);
      bumping = true;
      break;
    }
    wait(20, msec);
  }
}