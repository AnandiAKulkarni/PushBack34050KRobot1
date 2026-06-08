//color sort stuff
enum class GGColor {
            Unknown   = 0,
            Red = 1,
            Blue = 2
        };

int color_sort_blue_bottom();
int color_sort_red_bottom();
int color_sort_skills();

//Accessor_functions
float get_MAP_LOADER_Y_ABS();
float get_MAP_LOADER_X_ABS();
float get_MAP_HG_Y_ABS();
float get_MAP_HG_X_ABS();


// Intake methods
void intake_block_low_box();
void intake_block_high_box();
void intake_stop();

// Scoring methods
void score_low_from_low_box(float p);
void score_mid_from_low_box(float p);
void score_high_from_low_box(float p);
void score_high_from_high_box_isolation(float p);
void score_loader_from_low_box(float p);
void score_low_from_high_box(float p);
void score_mid_from_high_box(float p);
void score_high_from_high_box(float p);
void score_loader_from_high_box(float p);

void score_low_from_low_box();
void score_mid_from_low_box();
void score_high_from_low_box();
void score_loader_from_low_box();
void score_low_from_high_box();
void score_mid_from_high_box();
void score_high_from_high_box();
void score_high_from_high_box_isolation();
void score_loader_from_high_box();


// Location specific methods
void go_to_red_low_goal();//
void go_to_blue_low_goal();//
void go_to_blue_mid_goal();//
void go_to_red_mid_goal();//
void go_to_RL_high_goal();//
void go_to_BR_high_goal();//
void go_to_BL_high_goal();//
void go_to_RR_high_goal();//
void go_to_RL_loader();//
void go_to_BR_loader();//
void go_to_BL_loader();//
void go_to_RR_loader();//
void go_to_pos(float x, float y, float heading);
void go_to_pos(float x, float y);
void go_to_pos_turn_slow(float x, float y);
void go_to_pos_slow_wp_iso(float x, float y, float heading);
void drive_until_bump(float angle);

// Stack grabber methods
void grab_stack();
void grabber_up();
void pick_up_stack();

//Helper / Testing methods
void set_robot_dist_pos(float maxDist, float xRange, float yRange);
void set_robot_dist_pos(float maxFDist, float maxLDist, float maxRDist, float xRange, float yRange);
void odom_constants();
bool robot_in_range(float x, float y, float dist);
void grabber_test();
void printPosition(float newX, float newY);
void fix_roller_jam(int seconds);
void drive_until_bump();