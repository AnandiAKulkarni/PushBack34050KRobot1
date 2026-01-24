enum class GGColor {
            Unknown   = 0,
            Red = 1,
            Blue = 2
        };

int color_sort_blue_bottom();
int color_sort_red_bottom();

// Intake methods
void intake_block_low_box();
void intake_block_high_box();
void intake_stop();

// Scoring methods
void score_low_from_low_box();
void score_mid_from_low_box();
void score_high_from_low_box();
void score_high_from_low_box_slow();
void score_loader_from_low_box();
void score_low_from_high_box();
void score_mid_from_high_box();
void score_high_from_high_box();
void score_loader_from_high_box();
void score_low_from_high_box_slow();

// Location specific methods
void go_to_red_low_goal();//
void go_to_blue_low_goal();//
void go_to_blue_mid_goal();//
void go_to_red_mid_goal();//
void park_in_red();//
void park_in_blue();//
void park_in_middle();
void go_to_RL_high_goal();//
void go_to_BR_high_goal();//
void go_to_BL_high_goal();//
void go_to_RR_high_goal();//
void go_to_RR_high_goal_no_turn();
void go_to_RL_loader();//
void go_to_BR_loader();//
void go_to_BL_loader();//
void go_to_RR_loader();//
void go_to_pos(float x, float y, float heading);
void go_to_pos(float x, float y);
void go_to_RR_high_goal_iso();
void go_to_red_low_goal_isolation();
// Stack grabber methods
void grab_stack();
void grabber_up();
void grab_stack_testing();
void pick_up_stack();
void grabber_test();
void set_robot_dist_pos();
void set_robot_dist_pos_goal();
void set_robot_dist_pos_low_range();
void odom_constants();
bool robot_in_range(float x, float y, float dist);
void pick_stack_red();
void pick_stack_blue();
void grabber_up_isolation();