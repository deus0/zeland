// how zeland's character moves and its camera follows it: the engine's own mechanics, this game's numbers (doc in each one's set/)
//  - a small one (a metre): quick to its speed, quicker to stop, light on its feet, loose in its body
static void set_zeland_feel(void) {
    // its walk, 3.2 metres a second any way, and its run
    max_velocity3D = (float2) { 3.2f, 3.2f };
    run_speed = 1.7;
    move_quick = 26;
    move_brake = 40;
    move_ease = 14;
    move_air = 0.4f;
    move_climb = 0.8f;
    capsule_walkable_y = 0.5736f;       // up to 55 degrees: its island is triangles, many of them just past 45
    backwards_multiplier = 1;
    third_person_faces_travel = 1;
    // its jump: a metre and a half held, about half that tapped, down faster than up
    zox_jump_power = 7.6f;
    zox_jump_crouch_time = 0.05;
    zox_jump_rise_weight = 0.9f;
    zox_jump_let_go_weight = 3;
    zox_jump_fall_weight = 1.6f;
    zox_jump_late = 0.1;
    // its body
    walk_steps_most = 5.5f;
    walk_run_lean = 18 * degrees_to_radians;
    walk_land_dip_most = 0.9f;
    walk_land_dip_speed = 7;
    walk_land_dip_rate = 3;
    walk_takeoff_dip = 0.7f;
    motion_lean_share = 0.3f;
    motion_lean_most = 0.35f;
    motion_lean_spring = 14;
    motion_lean_damp = 0.4f;
    head_trail = 0.6f;
    head_loll = 0.5f;
    walk_waddle = 0.13f;
    walk_twist = 0.28f;
    walk_hips_turn = 0.2f;
    walk_hips_drop = 0.08f;
    hips_ground = 0.6f;
    walk_climb_lean = 0.35f;
    walk_dip_bow = 0.6f;
    idle_shift = 0.09f;
    idle_breathe = 0.05f;
    limb_loose = 0.5f;
    limb_loose_hold = 3;
    head_loose_share = 1;
    // its camera, for one a metre tall
    orbit_distance = 4.6f;
    orbit_height = 0.6f;
}
