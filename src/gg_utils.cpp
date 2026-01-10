#include "vex.h"
#include "ai_functions.h"
const float MAP_LOADER_Y_ABS = 48;
const float MAP_HG_Y_ABS = 48; //vex official value is 48
const float MAP_LOADER_x_ABS = 55;
const float MAP_HG_X_ABS = 40;
const float FRONT_SENSOR_OFFSET = 6; 
const float LEFT_SENSOR_OFFSET  = 4.25;
const float RIGHT_SENSOR_OFFSET = 4.25;
const double FIELD_WIDTH = 144;
const double WALL_TO_CENTER = FIELD_WIDTH / 2.0;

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

void grabber_up_isolation(){
  grabber.spin(reverse,15,percent); //for no wait time
}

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

void score_low_from_low_box(){
  Intake.spin(reverse, 100, percent); //used to have no percent
  LowBox.spin(reverse, 100, percent);
}

void score_mid_from_low_box(){
  Intake.spin(forward);
  LowBox.spin(reverse);
  BackRoller.spin(forward);
  FrontRoller.spin(reverse);
}

void score_high_from_low_box(){
  Intake.spin(forward,100,percent);
  LowBox.spin(reverse,100,percent); 
  FrontRoller.spin(forward,100,percent);
  LoaderRoller.spin(reverse,100,percent);
  BackRoller.spin(forward),100,percent;
  HighBox.spin(reverse,50,percent);
}

void score_high_from_low_box_interaction(){
  Intake.spin(forward,100,percent);
  LowBox.spin(reverse,100,percent); 
  FrontRoller.spin(forward,100,percent);
  LoaderRoller.spin(reverse,100,percent);
  BackRoller.spin(forward),100,percent;
  HighBox.spin(reverse,40,percent); //edited to not go into upper basket
}

void score_high_from_low_box_slow(){
  Intake.spin(forward, 40, percent);//slower version when on the way to goal
  LowBox.spin(reverse, 40, percent);
  FrontRoller.spin(forward,  40, percent);
  LoaderRoller.spin(reverse, 40, percent);
  BackRoller.spin(forward, 40, percent);
  HighBox.spin(reverse, 40, percent);
}

void score_loader_from_low_box(){
  Intake.spin(forward);
  LowBox.spin(reverse);
  BackRoller.spin(forward,80,percent);
  FrontRoller.spin(forward, 50, percent);
  LoaderRoller.spin(forward);
  HighBox.spin(reverse,50,percent);
}

void score_low_from_high_box(){
  Intake.spin(reverse);
  HighBox.spin(reverse);
  BackRoller.spin(reverse);
  FrontRoller.spin(reverse);
  
}

void score_low_from_high_box_slow(){
  Intake.spin(reverse, 50, percent);
  HighBox.spin(reverse, 50, percent);
  BackRoller.spin(reverse, 50, percent);
  FrontRoller.spin(reverse, 50, percent);
}

void score_mid_from_high_box(){
  Intake.spin(forward);
  HighBox.spin(reverse);
  BackRoller.spin(reverse);
  FrontRoller.spin(reverse);
}

void score_high_from_high_box(){
  Intake.spin(forward);
  HighBox.spin(reverse);
  FrontRoller.spin(forward);
  LoaderRoller.spin(reverse);
}

void score_loader_from_high_box(){
  Intake.spin(forward);
  HighBox.spin(reverse, 50, percent); 
  BackRoller.spin(reverse, 50, percent);
  FrontRoller.spin(forward, 50, percent);
  LoaderRoller.spin(forward);
}

void eject(){
  Intake.spin(forward);
  FrontRoller.spin(reverse);
  BackRoller.spin(forward);
}


//Go to location functions 

bool robot_in_range(float x, float y, float dist){
  if(chassis.get_X_position() > x - dist && chassis.get_X_position() < x + dist && chassis.get_Y_position() > y - dist && chassis.get_Y_position() < y + dist) {
    return true;
  }
  return false;
}

void park_in_red(){
  odom_constants();
  go_to_pos(-40,0,90);
  chassis.drive_distance(-35);
}

void park_in_blue(){
  odom_constants();
  go_to_pos(40,0,90);
  chassis.drive_distance(-35);
}

void go_to_BL_loader(){
  odom_constants();
  go_to_pos(MAP_LOADER_x_ABS,-MAP_LOADER_Y_ABS+0.5,90);
  chassis.drive_distance(4.5);
}

void go_to_RR_loader(){
  odom_constants();
  go_to_pos(-MAP_LOADER_x_ABS,-MAP_LOADER_Y_ABS+0.5,270);
  chassis.drive_distance(4.5);
}

void go_to_RL_loader(){
  odom_constants();
  go_to_pos(-MAP_LOADER_x_ABS, MAP_LOADER_Y_ABS-0.5,270);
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
  chassis.drive_distance(9); //used to be 2
}

void go_to_BL_high_goal(){
  odom_constants();
  go_to_pos(MAP_HG_X_ABS,-MAP_HG_Y_ABS,270);
  chassis.drive_distance(9); //used to be 3.5
}

//added 3 for skills offset
void go_to_RR_high_goal(){
  odom_constants();
  go_to_pos(-MAP_HG_X_ABS-0.5,-MAP_HG_Y_ABS+3.5,90);
  chassis.drive_distance(9); //used to be 2
}

void go_to_RR_high_goal_iso(){
  odom_constants();
  go_to_pos(-MAP_HG_X_ABS,-MAP_HG_Y_ABS-2,90);
  chassis.drive_distance(9, chassis.get_absolute_heading(), 11, 6); //used to be 2
}

void go_to_RR_high_goal_no_turn(){
  odom_constants();
  go_to_pos(-(MAP_HG_X_ABS-8),-MAP_HG_Y_ABS);
}

void go_to_RL_high_goal(){
  odom_constants();
  go_to_pos(-MAP_HG_X_ABS,MAP_HG_Y_ABS,90);
  chassis.drive_distance(9); //used to be 2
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

void go_to_red_low_goal_isolation(){
  odom_constants();
  go_to_pos(-24,-24,45);
  chassis.drive_distance(4); //tested
}

void go_to_blue_low_goal(){
  odom_constants();
  go_to_pos(24,24,225);
  chassis.drive_distance(13);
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

void go_to_pos(float x, float y, float heading){
  chassis.turn_to_point(x,y);
  chassis.drive_distance(hypot(x-chassis.get_kalman_x_pos(),y-chassis.get_kalman_y_pos()));
  chassis.turn_to_angle(heading);
}

void go_to_pos(float x, float y) {
  chassis.turn_to_point(x,y);
  chassis.drive_distance(hypot(x-chassis.get_kalman_x_pos(),y-chassis.get_kalman_y_pos()));
}

//auto intakes, make sure to not change intake during this. Red blocksTo Top, Blue to bottom
int color_sort(){
  while(true){
  //If blue block detected
  if ((VisionSensor.isNearObject() && VisionSensor.hue() > 200 && VisionSensor.hue() < 240)){
    //Stay in low box
    Intake.spin(forward,100,percent);
    LowBox.spin(forward,100,percent);
    BackRoller.spin(forward);
    FrontRoller.spin(forward);
    HighBox.spin(forward);
    LoaderRoller.spin(forward,2,percent);
    wait(0.2,sec);

  }
  else {
    Intake.spin(forward,100,percent);
    // if red block, move up fast
    if((VisionSensor.isNearObject() && VisionSensor.hue() > 350 || VisionSensor.hue() < 20)){
      LowBox.spin(reverse,100,percent);
    } 
    else{
      LowBox.spin(forward,50,percent);
    }
    BackRoller.spin(forward);
    FrontRoller.spin(forward);
    HighBox.spin(forward);
    LoaderRoller.spin(forward,2,percent);
  }
  wait(5,msec);
}
  return 0;
}


//auto intakes, make sure to not change intake during this. Red blocksTo Bottom, Blue to Top.
// To be used for red isolation as we score Red in bottom first.
int color_sort_blue_top(){
  while(true){
  //If red block detected
   if((VisionSensor.isNearObject() && VisionSensor.hue() > 350 || VisionSensor.hue() < 20)){
    //Stay in low box
    Intake.spin(forward,100,percent);
    LowBox.spin(forward,100,percent);
    BackRoller.spin(forward);
    FrontRoller.spin(forward);
    HighBox.spin(forward);
    LoaderRoller.spin(forward,2,percent);
    wait(0.2,sec);

  }
  else {
    Intake.spin(forward,100,percent);
    // if blue block, move up fast
    
  if ((VisionSensor.isNearObject() && VisionSensor.hue() > 200 && VisionSensor.hue() < 240)){
      LowBox.spin(reverse,100,percent);
    } 
    else{
      LowBox.spin(forward,50,percent);
    }
    BackRoller.spin(forward);
    FrontRoller.spin(forward);
    HighBox.spin(forward);
    LoaderRoller.spin(forward,2,percent);
  }
  wait(5,msec);
}
  return 0;
}
  
void pick_up_stack(){
  //intake_block_low_box();
  grab_stack();
  //vex:: task color_sort= task(color_sort);
  chassis.drive_distance(2);
}

/**
 * Distance sensor position related methods
 */

double toRadians(double degrees) {
  return degrees * (M_PI / 180.0);
}

// Helper to normalize angles to [0, 360)
double normalizeAngle(double angle) {
    while (angle < 0) angle += 360;
    while (angle >= 360) angle -= 360;
    return angle;
}

void set_robot_dist_pos() {
    // --- CONSTANTS ---
    const double FIELD_RADIUS = 72.0;    // Distance from center to any wall (inches)
    const double MAX_DIST = 72.0;        // Ignore readings beyond this (inches)
    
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
   // Brain.Screen.printAt(5,20, "Odom x: %f", chassis.get_X_position());
   // Brain.Screen.printAt(5,40, "Odom y: %f", chassis.get_Y_position());
    Brain.Screen.printAt(5,60, "Odom Heading: %f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5,80, "new x: %f", sumX / countX);
    Brain.Screen.printAt(5,100, "new y: %f", sumY / countY);
    //Brain.Screen.printAt(5,120, "left dist: %f", LeftDistance.objectDistance(inches));
   // Brain.Screen.printAt(5,140, "right dist: %f", RightDistance.objectDistance(inches));
   // Brain.Screen.printAt(5,160, "front dist: %f",FrontDistance.objectDistance(inches));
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

void pick_stack_red() {
  odom_constants();
  chassis.drive_distance(10);
  //go_to_pos(-36,-36,45);
  chassis.drive_distance(4.7,chassis.get_absolute_heading(),6,6);
  pick_up_stack();
  chassis.drive_distance(1);
 // chassis.turn_to_angle(315); //turn back to not drive into goal and score wrong color + not cross line
}

void pick_stack_blue() {
  odom_constants();
  go_to_pos(36,36,225);
  chassis.drive_distance(4.7,chassis.get_absolute_heading(),5,6);
  pick_up_stack();
  // chassis.turn_to_angle(135); //turn back to not drive into goal and score wrong color + not cross line
  // chassis.drive_distance(7);
  // chassis.drive_distance(-1);
}