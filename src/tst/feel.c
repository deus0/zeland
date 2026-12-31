// tst: zeland_feel, how the player's walking, turning, jumping and camera feel, in numbers, played by the keys as a player would
//  - zeland's own character, body and orbit camera, on ground laid by hand (its heights made planes and bumps): nothing in the way
//  - each case starts standing, the camera behind it; keys held, maybe changed half way, then let go. Every frame a row in
//    feel.csv: place, velocity, move, facing, ground, camera
//  - checks what a player sees: it gets going and stops soon, goes the way it's asked on any slope, stays on the ground, turns to
//    where it goes, jumps and lands; the camera never jumps, and nothing is between it and the player
//  - its body shows it: leans speeding up and stopping, bends its knees landing, gives way to a shove and keeps its feet
//  - in four parts, on the flat, on slopes (zeland_feel_slopes), jumping (zeland_feel_jumps) and shoved (zeland_feel_shoves)
//  - every frame 1/60s, and again at 1/30 and 1/15 (each part's _30fps, _15fps): the same answers
//  - run: cd zox && bash bsh/tst.sh zeland_feel --game zeland

enum { feel_w = 1, feel_a = 2, feel_s = 4, feel_d = 8, feel_run = 16, feel_jump = 32 };
enum { feel_plane, feel_bumps };
enum { feel_flat, feel_slopes, feel_jumps, feel_shoves };
typedef struct {
    const char* name;
    byte part, ground;
    float slope;        // degrees
    float heading;      // degrees off uphill the camera looks
    byte keys, then;    // held, and from half way
    float jump;         // seconds jump is held, from half a second in
    float shove;        // metres a second it's shoved from its left, half way
} feel_case;

static const feel_case feel_cases[] = {
    { "walk", feel_flat, feel_plane, 0, 0, feel_w, feel_w, 0 },
    { "back", feel_flat, feel_plane, 0, 0, feel_s, feel_s, 0 },
    { "side", feel_flat, feel_plane, 0, 0, feel_d, feel_d, 0 },
    { "diagonal", feel_flat, feel_plane, 0, 0, feel_w | feel_d, feel_w | feel_d, 0 },
    { "run", feel_flat, feel_plane, 0, 0, feel_w | feel_run, feel_w | feel_run, 0 },
    { "turn 90", feel_flat, feel_plane, 0, 0, feel_w, feel_d, 0 },
    { "turn 180", feel_flat, feel_plane, 0, 0, feel_w, feel_s, 0 },
    { "run turn 90", feel_flat, feel_plane, 0, 0, feel_w | feel_run, feel_a | feel_run, 0 },
    { "run turn 180", feel_flat, feel_plane, 0, 0, feel_w | feel_run, feel_s | feel_run, 0 },
    { "slope up", feel_slopes, feel_plane, 25, 0, feel_w, feel_w, 0 },
    { "slope half up", feel_slopes, feel_plane, 25, 45, feel_w, feel_w, 0 },
    { "slope across", feel_slopes, feel_plane, 25, 90, feel_w, feel_w, 0 },
    { "slope half down", feel_slopes, feel_plane, 25, 135, feel_w, feel_w, 0 },
    { "slope down", feel_slopes, feel_plane, 25, 180, feel_w, feel_w, 0 },
    { "slope run half up", feel_slopes, feel_plane, 25, 45, feel_w | feel_run, feel_w | feel_run, 0 },
    { "slope run across", feel_slopes, feel_plane, 25, 90, feel_w | feel_run, feel_w | feel_run, 0 },
    { "slope run down", feel_slopes, feel_plane, 25, 180, feel_w | feel_run, feel_w | feel_run, 0 },
    { "steep up", feel_slopes, feel_plane, 50, 0, feel_w, feel_w, 0 },
    { "steep across", feel_slopes, feel_plane, 50, 90, feel_w, feel_w, 0 },
    { "bumps walk", feel_slopes, feel_bumps, 0, 30, feel_w, feel_w, 0 },
    { "bumps run", feel_slopes, feel_bumps, 0, 30, feel_w | feel_run, feel_w | feel_run, 0 },
    { "jump tap", feel_jumps, feel_plane, 0, 0, 0, 0, 0.05f },
    { "jump held", feel_jumps, feel_plane, 0, 0, 0, 0, 0.6f },
    { "jump walk", feel_jumps, feel_plane, 0, 0, feel_w, feel_w, 0.6f },
    { "jump run", feel_jumps, feel_plane, 0, 0, feel_w | feel_run, feel_w | feel_run, 0.6f },
    { "shoved", feel_shoves, feel_plane, 0, 0, 0, 0, 0, 2.5f },
    { "shoved hard", feel_shoves, feel_plane, 0, 0, 0, 0, 0, 3.5f },
    { "shoved walking", feel_shoves, feel_plane, 0, 0, feel_w, feel_w, 0, 2.5f },
    { "shoved running", feel_shoves, feel_plane, 0, 0, feel_w | feel_run, feel_w | feel_run, 0, 2.5f },
};
#define feel_count ((int) (sizeof(feel_cases) / sizeof(*feel_cases)))
#define feel_hold 2.0       // seconds its keys are held
#define feel_after 0.8      // and watched once let go

typedef struct {
    float top;          // metres a second across the ground, the most of its last half second held
    float gets;         // seconds to 90% of it
    float slid;         // metres on once let go
    float stops;        // seconds till it's still
    float turns;        // seconds from its keys changing to going the new way at speed
    float off;          // degrees, the most its way was off the one asked for, once going
    float faces;        // degrees its front was off its way as its keys were let go
    float air;          // share of its frames held off the ground
    float high;         // metres its feet rose over the ground
    float aloft;        // seconds off the ground
    float jumps;        // seconds from the key to off the ground
    float camera_turn;  // degrees a second, the fastest its camera turned
    float camera_jolt;  // and that changed in a frame, degrees a second
    float camera_low;   // metres, the least it was over the ground
    float shake;        // degrees a second, the fastest the player went across the screen
    float leans;        // its upper body's most lean, speeding up and turning (1 is 45 degrees)
    float sways;        // and stopping, back past upright
    float trails;       // degrees its head was off its body's front, the most
    float limbs;        // radians its arm swung off its pose
    float dips;         // of a crouch, its knees' most bend
    float aside;        // metres a shove took it aside
    float tips;         // of a leg, its middle was off its feet
    float still;        // metres a second it still went aside in the end
    byte fell;
    byte landed;
} feel_result;

static feel_result feel_results[sizeof(feel_cases) / sizeof(*feel_cases)];
static double feel_dt = 1.0 / 60;
static byte feel_part;
static int feel_at = -1;            // the case, -1 none yet
static double feel_time;            // seconds in it
static float feel_speeds[512];      // each frame's while held
static int feel_frames;
static float3 feel_let_go, feel_seen, feel_forward;
static float feel_turned;
static float3 feel_from;             // where it was as it was shoved
static double feel_jump_key;        // when it went down
static FILE* feel_file;

static void feel_key(ecs* world, uint key, byte held) {
    entity devices[zox_children_capacity];
    const uint length = zox_get_children_by_id(world, zox_players[0], devices, zox_children_capacity, zox_id(Device));
    for (uint i = 0; i < length; i++) {
        const entity k = zox_has(devices[i], Keyboard) ? keyboard_get_key(world, devices[i], key) : 0;
        if (zox_valid(k)) {
            keyboard_set_key(world, k, held);
        }
    }
}

static void feel_keys(ecs* world, byte keys) {
    feel_key(world, zox_key_w, !!(keys & feel_w));
    feel_key(world, zox_key_a, !!(keys & feel_a));
    feel_key(world, zox_key_s, !!(keys & feel_s));
    feel_key(world, zox_key_d, !!(keys & feel_d));
    feel_key(world, zox_key_left_shift, !!(keys & feel_run));
    feel_key(world, zox_key_space, !!(keys & feel_jump));
}

// the terrain's heights made a case's ground, up its +z as steep as it says
static void feel_ground(ecs* world, entity terrain, const feel_case* c) {
    PolyHeights* heights = zox_getm(terrain, PolyHeights);
    const int2 cells = zox_getv(terrain, PolyCells);
    const float2 size = zox_getv(terrain, Size2);
    for (int z = 0; z <= cells.y; z++) {
        for (int x = 0; x <= cells.x; x++) {
            const float px = size.x * x / cells.x, pz = size.y * z / cells.y;
            heights->value[x + z * (cells.x + 1)] = 100 + (c->ground == feel_bumps ?
                0.7f * sinf(px * 0.7f) * cosf(pz * 0.55f) : (pz - size.y / 2) * tanf(c->slope * degreesToRadians));
        }
    }
}

static float feel_height(ecs* world, entity terrain, float3 at) {
    const float3 local = float3_sub(at, zox_getv(terrain, Position3D));
    return zox_getv(terrain, Position3D).y + collider_height_at(zox_get(terrain, PolyHeights)->value, zox_getv(terrain, PolyCells), zox_getv(terrain, Size2), local.x, local.z);
}

static float feel_angle(float3 a, float3 b) {
    a.y = b.y = 0;
    return float3_length(a) < 1e-4f || float3_length(b) < 1e-4f ? 0 :
        acosf(clampf(float3_dot(float3_normalize(a), float3_normalize(b)), -1, 1)) * radians_to_degrees;
}

// put on the case's ground, still, its camera settled behind it
static void feel_begin(ecs* world, entity character, entity camera, entity terrain, const feel_case* c) {
    feel_ground(world, terrain, c);
    const float3 middle = zox_getv(terrain, Position3D);
    const float2 size = zox_getv(terrain, Size2);
    float3 at = { middle.x + size.x / 2, 0, middle.z + size.y / 2 };
    const float slope = c->slope * degreesToRadians;
    // (a round end on a slope touches with its side)
    at.y = feel_height(world, terrain, at) + 0.5f + 0.25f * (1 / cosf(slope) - 1) + 0.01f;
    const float heading = c->heading * degreesToRadians;
    const float3 way = { sinf(heading), 0, cosf(heading) };
    zox_setv(character, Position3D, at);
    zox_setv(character, Velocity3D, float3_zero);
    zox_setv(character, Omega3D, float3_zero);
    zox_setv(character, Rotation3D, quaternion_from_axis_angle(float3_up, atan2f(way.x, way.z)));
    zox_setv(character, FaceDirection, way);
    zox_setv(camera, Euler, ((float3) { 0.35f, atan2f(-way.x, -way.z), 0 }));
    zox_setv(camera, Position3D, float3_add(at, float3_add(float3_scale(way, -5.6f), (float3) { 0, 3.2f, 0 })));
}

static void feel_measure(ecs* world, entity character, entity camera, entity terrain, const feel_case* c, feel_result* r) {
    const float3 at = zox_getv(character, Position3D), velocity = zox_getv(character, Velocity3D), move = zox_getv(character, MoveDirection);
    const float3 front = float4_rotate_float3(zox_getv(character, Rotation3D), float3_forward);
    const byte grounded = zox_getv(character, Grounded) == ground_state_grounded;
    const float speed = sqrtf(velocity.x * velocity.x + velocity.z * velocity.z);
    const float3 eye = zox_getv(camera, Position3D);
    const float3 forward = float4_rotate_float3(zox_getv(camera, Rotation3D), (float3) { 0, 0, -1 });
    const float3 seen = float4_rotate_float3(float4_inverse(zox_getv(camera, Rotation3D)), float3_normalize(float3_sub(at, eye)));
    if (feel_file) {
        fprintf(feel_file, "%s,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.3f,%.3f,%.3f,%.3f,%i,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n", c->name, feel_time,
            at.x, at.y, at.z, velocity.x, velocity.y, velocity.z, move.x, move.z, front.x, front.z, grounded,
            eye.x, eye.y, eye.z, forward.x, forward.y, forward.z);
    }
    if (feel_time < 0) {
        feel_seen = seen;
        feel_forward = forward;
        feel_turned = 0;
        return;
    }
    // the camera
    const float turned = acosf(clampf(float3_dot(forward, feel_forward), -1, 1)) * radians_to_degrees / (float) feel_dt;
    r->camera_turn = fmaxf(r->camera_turn, turned);
    r->camera_jolt = fmaxf(r->camera_jolt, fabsf(turned - feel_turned));
    r->shake = fmaxf(r->shake, acosf(clampf(float3_dot(seen, feel_seen), -1, 1)) * radians_to_degrees / (float) feel_dt);
    r->camera_low = fminf(r->camera_low, eye.y - feel_height(world, terrain, eye));
    feel_turned = turned;
    feel_forward = forward;
    feel_seen = seen;
    // its body
    const entity skeleton = get_skeleton(world, character), head = zox_get_link(world, skeleton, HeadBoneLink);
    const float lean = float3_length(zox_getv(skeleton, MotionLean));
    if (feel_time < feel_hold) {
        r->leans = fmaxf(r->leans, lean);
    } else {
        r->sways = fmaxf(r->sways, lean);
    }
    const entity arm = zox_get_link(world, skeleton, ShoulderBoneLink);
    r->limbs = zox_valid(arm) && zox_has(arm, JointDrive) ? fmaxf(r->limbs, float3_length(zox_get(arm, JointDrive)->value.loose)) : 0;
    r->dips = fmaxf(r->dips, zox_getv(skeleton, LandDip));
    r->trails = zox_valid(head) ? fmaxf(r->trails, feel_angle(float4_rotate_float3(zox_getv(head, Rotation3D), float3_forward), front)) : 0;
    const body_balance* balance = &zox_get(skeleton, Balance)->value;
    r->tips = fmaxf(r->tips, float3_length(balance->tip));
    r->fell |= balance->state >= balance_falling;
    if (c->shove > 0 && feel_time >= feel_hold / 2) {
        r->aside = fmaxf(r->aside, fabsf(at.x - feel_from.x));
        r->still = fabsf(velocity.x);
    } else {
        feel_from = at;
    }
    // off the ground
    const float lift = at.y - 0.5f - feel_height(world, terrain, at);
    r->high = fmaxf(r->high, lift);
    if (c->jump > 0) {
        if (!grounded) {
            r->jumps = r->aloft ? r->jumps : (float) (feel_time - feel_jump_key);
            r->aloft += (float) feel_dt;
        }
        r->landed |= grounded && r->aloft > 0;
    }
    if (feel_time < feel_hold) {
        if (feel_frames < 512) {
            feel_speeds[feel_frames] = speed;
        }
        feel_frames++;
        r->air += !grounded;
        const double since = c->keys == c->then ? feel_time : feel_time - feel_hold / 2;
        const float off = feel_angle(velocity, move);
        if (since > 0.6) {
            r->off = fmaxf(r->off, off);
        }
        if (feel_time > feel_hold - 0.5) {
            r->top = fmaxf(r->top, speed);
        }
        if (c->keys != c->then && since > feel_dt * 1.5 && !r->turns && off < 10 && speed > 0.85f * feel_speeds[(int) (1.0 / feel_dt)]) {
            r->turns = (float) since;
        }
        r->faces = feel_angle(front, velocity);
        feel_let_go = at;
        return;
    }
    if (speed > 0.1f) {
        r->stops = (float) (feel_time - feel_hold + feel_dt);
    }
    r->slid = sqrtf((at.x - feel_let_go.x) * (at.x - feel_let_go.x) + (at.z - feel_let_go.z) * (at.z - feel_let_go.z));
}

static void feel_finish(feel_result* r) {
    const int frames = int_min(feel_frames, 512);
    for (int i = 0; i < frames; i++) {
        if (feel_speeds[i] >= r->top * 0.9f) {
            r->gets = (i + 1) * (float) feel_dt;
            break;
        }
    }
    r->air /= int_max(1, feel_frames);
}

static byte zox_tst_zeland_feel_ready(ecs* world) {
    if (!zox_tst_zeland_boot_ready(world)) {
        return 0;
    }
    const entity character = zox_get_link(world, zox_players[0], CharacterLink);
    const entity camera = zox_get_link(world, zox_players[0], CameraLink);
    if (!zox_valid(character) || (feel_at < 0 && (zox_getv(camera, CameraState) != zox_camera_state_third_person || !zox_getv(character, Grounded)))) {
        zox_tst_waiting = "the player on the ground, its camera behind it";
        return 0;
    }
    const entity terrain = zox_get_link(world, character, TerrainLink);
    zox_tst_step(feel_dt);
    zox_tst_waiting = "the cases to be walked";
    if (feel_at >= 0) {
        feel_time += feel_dt;
        feel_measure(world, character, camera, terrain, &feel_cases[feel_at], &feel_results[feel_at]);
    } else {
        feel_file = fopen(zox_tst_path("feel.csv"), "w");
        if (feel_file) {
            fprintf(feel_file, "case,time,x,y,z,vx,vy,vz,move_x,move_z,front_x,front_z,grounded,eye_x,eye_y,eye_z,look_x,look_y,look_z\n");
        }
        // nothing in its way
        zox_each_begin(Loose3D);
        zox_delete(e);
        zox_each_end();
    }
    if (feel_at < 0 || feel_time >= feel_hold + feel_after) {
        if (feel_at >= 0) {
            feel_finish(&feel_results[feel_at]);
        }
        do {
            feel_at++;
        } while (feel_at < feel_count && feel_cases[feel_at].part != feel_part);
        feel_keys(world, 0);
        if (feel_at == feel_count) {
            if (feel_file) {
                fclose(feel_file);
            }
            return 1;
        }
        feel_time = -0.8;      // to settle
        feel_frames = 0;
        feel_jump_key = -1;
        feel_results[feel_at] = (feel_result) { .camera_low = 1000 };
        feel_begin(world, character, camera, terrain, &feel_cases[feel_at]);
    }
    const feel_case* c = &feel_cases[feel_at];
    zox_tst_progress(feel_at * 1000 + feel_time * 10);
    byte keys = 0;
    if (feel_time + feel_dt * 0.5 >= 0 && feel_time < feel_hold) {
        keys = feel_time < feel_hold / 2 ? c->keys : c->then;
        // (two frames at least: a key down for less than one is another test's)
        if (c->jump > 0 && feel_time >= 0.5 - feel_dt * 0.5 && feel_time < 0.5 + fmax(c->jump, feel_dt * 1.75)) {
            keys |= feel_jump;
            feel_jump_key = feel_jump_key < 0 ? feel_time : feel_jump_key;
        }
    }
    if (c->shove > 0 && feel_time >= feel_hold / 2 - feel_dt * 0.5 && feel_time < feel_hold / 2 + feel_dt * 0.5) {
        physics3_kick(world, character, (float3) { c->shove, 0, 0 });
    }
    feel_keys(world, keys);
    return 0;
}

static void zox_tst_zeland_feel_check(ecs* world) {
    (void) world;
    const uint errors = zox_log_errors_count - zox_tst_errors_start;     // before its own are logged
    const float frame = (float) feel_dt;
    for (int i = 0; i < feel_count; i++) {
        const feel_case* c = &feel_cases[i];
        const feel_result* r = &feel_results[i];
        if (c->part != feel_part) {
            continue;
        }
        zox_log("[tst] [metric] zeland_feel [%s]: top [%.2f] in [%.2f]s, stops [%.2f]s [%.2f]m, turns [%.2f]s, off [%.1f] faces [%.0f], "
            "air [%.2f] high [%.2f] aloft [%.2f] jumps [%.2f], camera turns [%.0f] jolts [%.0f] shakes [%.0f] low [%.2f]", c->name, r->top, r->gets, r->stops,
            r->slid, r->turns, r->off, r->faces, r->air, r->high, r->aloft, r->jumps, r->camera_turn, r->camera_jolt, r->shake, r->camera_low);
        zox_log("[tst] [metric] zeland_feel [%s] body: leans [%.2f], stopping [%.2f], its head trails [%.0f] degrees, arms swing [%.2f], dips [%.2f], shoved aside [%.2f]m, tips [%.2f]m, fell [%i]",
            c->name, r->leans, r->sways, r->trails, r->limbs, r->dips, r->aside, r->tips, r->fell);
        zox_tst_check(!r->fell, "[%s] fell over", c->name);
        const byte moves = !!(c->then & (feel_w | feel_a | feel_s | feel_d));
        if (c->shove > 0) {
            zox_tst_check(r->aside > 0.2f && r->aside < 1.5f, "[%s] went [%.2f]m aside", c->name, r->aside);
            zox_tst_check(r->leans > 0.05f && r->tips > 0.01f, "[%s] didn't show it: leant [%.2f], tipped [%.2f]m", c->name, r->leans, r->tips);
            zox_tst_check(r->still < 0.1f, "[%s] still went aside at [%.2f]", c->name, r->still);
            continue;
        }
        if (moves) {
            zox_tst_check(r->leans > 0.1f && r->sways > 0.1f, "[%s] stood stiff: leant [%.2f], stopping [%.2f]", c->name, r->leans, r->sways);
            zox_tst_check(r->limbs > 0.05f, "[%s] its arms hung stiff [%.2f]", c->name, r->limbs);
            zox_tst_check(r->gets < 0.45f + 2 * frame, "[%s] took [%.2f]s to get going", c->name, r->gets);
            zox_tst_check(r->stops < 0.6f + 2 * frame, "[%s] took [%.2f]s to stop", c->name, r->stops);
            zox_tst_check(r->off < (c->part == feel_slopes ? 2 : 6), "[%s] went [%.1f] degrees off the way it was asked", c->name, r->off);
            zox_tst_check(r->faces < 15, "[%s] faced [%.0f] degrees off the way it went", c->name, r->faces);
        }
        if (c->keys != c->then) {
            zox_tst_check(r->turns > 0 && r->turns < 0.6f + 2 * frame, "[%s] took [%.2f]s", c->name, r->turns);
        }
        if (c->jump > 0) {
            zox_tst_check(r->dips > 0.2f, "[%s] landed on straight legs, bent [%.2f]", c->name, r->dips);
            zox_tst_check(r->aloft > 0.25f && r->landed, "[%s] was off the ground [%.2f]s, landed [%i]", c->name, r->aloft, r->landed);
            // a frame each for its key, its crouch and its push
            zox_tst_check(r->jumps < 0.08f + 3 * frame, "[%s] left the ground [%.2f]s after its key", c->name, r->jumps);
        } else {
            zox_tst_check(r->air < 0.02f, "[%s] was off the ground [%.0f]%% of the time", c->name, r->air * 100);
        }
        zox_tst_check(r->camera_low > 0.25f, "[%s] its camera was [%.2f]m over the ground", c->name, r->camera_low);
        zox_tst_check(r->camera_turn < 150, "[%s] its camera turned at [%.0f] degrees a second by itself", c->name, r->camera_turn);
        zox_tst_check(r->camera_jolt < 20 + 600 * frame, "[%s] its camera's turn jumped by [%.0f] degrees a second", c->name, r->camera_jolt);
    }
    if (feel_part == feel_jumps) {
        const float tap = feel_results[feel_count - 8].high, held = feel_results[feel_count - 7].high;
        zox_tst_check(held > tap * 1.25f, "held, a jump went [%.2f]m, tapped [%.2f]m", held, tap);
    }
    zox_tst_check(errors == 0, "[%u] errors logged", errors);
}

#define feel_test(name, part, fps)\
    static byte zox_tst_zeland_##name##_ready(ecs* world) {\
        feel_part = part;\
        feel_dt = 1.0 / fps;\
        return zox_tst_zeland_feel_ready(world);\
    }
feel_test(feel_60, feel_flat, 60)
feel_test(feel_30, feel_flat, 30)
feel_test(feel_15, feel_flat, 15)
feel_test(slopes_60, feel_slopes, 60)
feel_test(slopes_30, feel_slopes, 30)
feel_test(slopes_15, feel_slopes, 15)
feel_test(jumps_60, feel_jumps, 60)
feel_test(jumps_30, feel_jumps, 30)
feel_test(jumps_15, feel_jumps, 15)
feel_test(shoves_60, feel_shoves, 60)
feel_test(shoves_15, feel_shoves, 15)

void zox_tsts_zeland_feel() {
    zox_tst_add("zeland_feel", zox_tst_zeland_feel_60_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_30fps", zox_tst_zeland_feel_30_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_15fps", zox_tst_zeland_feel_15_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_slopes", zox_tst_zeland_slopes_60_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_slopes_30fps", zox_tst_zeland_slopes_30_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_slopes_15fps", zox_tst_zeland_slopes_15_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_jumps", zox_tst_zeland_jumps_60_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_jumps_30fps", zox_tst_zeland_jumps_30_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_jumps_15fps", zox_tst_zeland_jumps_15_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_shoves", zox_tst_zeland_shoves_60_ready, zox_tst_zeland_feel_check, 120);
    zox_tst_add("zeland_feel_shoves_15fps", zox_tst_zeland_shoves_15_ready, zox_tst_zeland_feel_check, 120);
    // (its ground's laid by hand, all that's the island's is where it starts)
    static const char* names[] = { "zeland_feel", "zeland_feel_30fps", "zeland_feel_15fps", "zeland_feel_slopes", "zeland_feel_slopes_30fps",
        "zeland_feel_slopes_15fps", "zeland_feel_jumps", "zeland_feel_jumps_30fps", "zeland_feel_jumps_15fps", "zeland_feel_shoves", "zeland_feel_shoves_15fps" };
    for (byte i = 0; i < 11; i++) {
        zox_tst_set_seed(names[i], 7);
    }
}
