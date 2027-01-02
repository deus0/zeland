// tst: zeland_life, who lives on the islands, at a fixed step on one land (zox_tst_seed: another)
//  - its start has one of the folk and a flock by it. One walked up to faces who comes, says its first line in a bubble, and its next as
//    they stay; walked away from, the bubble goes
//  - chickens get about, and one walked up to runs
//  - the headbutt's button pressed at a tree with apples: it sways, an apple comes down and lies on the ground. At a chicken: it's off
//  - run: cd zox && bash bsh/tst.sh zeland_life --game zeland
enum { life_meets, life_listens, life_leaves, life_chickens, life_shy, life_butts, life_falls, life_done };
static int zox_tst_life_stage, zox_tst_life_frame;
static entity zox_tst_life_folk, zox_tst_life_tree, zox_tst_life_chicken;
static float zox_tst_life_faced, zox_tst_life_went, zox_tst_life_ran, zox_tst_life_swayed, zox_tst_life_apple;
static int zox_tst_life_lines, zox_tst_life_flock, zox_tst_life_bubbles, zox_tst_life_apples;
static byte zox_tst_life_had;
static float3 zox_tst_life_from[16];
static entity zox_tst_life_ones[16];

static entity zox_tst_life_nearest(ecs* world, entity tag, float3 at) {
    entity found = 0;
    float nearest = 40;
    zox_each_begin(ZelandBeast);
        const float away = float3_distance(zox_getv(e, Position3D), at);
        if (zox_has_id(e, tag) && away < nearest) {
            nearest = away;
            found = e;
        }
    zox_each_end();
    return found;
}

static entity zox_tst_life_bubble(ecs* world) {
    const entity canvas = player_own_canvas(world, zox_players[0]);
    zox_each_child(world, canvas, zox_id(FolkBubble), bubble) {
        if (!zox_has(bubble, UIClosing)) {
            return bubble;
        }
    }
    return 0;
}

static void zox_tst_life_go(int stage) {
    zox_tst_life_stage = stage;
    zox_tst_life_frame = 0;
}

static byte zox_tst_zeland_life_ready(ecs* world) {
    setenv("zox_tst_seed", "4", 0);
    zox_tst_step(1.0 / 60);
    zox_tst_waiting = "the game to play, its character on the ground";
    if (!zox_tst_zeland_boot_ready(world)) {
        return 0;
    }
    const entity character = zox_get_link(world, zox_players[0], CharacterLink);
    if (!zox_valid(character) || !zox_getv(character, Grounded)) {
        return 0;
    }
    const int f = ++zox_tst_life_frame;
    const float3 at = zox_getv(character, Position3D);
    zox_tst_progress(zox_tst_life_stage * 10000 + f);
    switch (zox_tst_life_stage) {
    case life_meets:
        zox_tst_waiting = "one of the folk by the start";
        zox_tst_life_folk = zox_tst_life_nearest(world, zox_id(Folk), at);
        if (zox_tst_life_folk) {
            const float3 stands = zox_getv(zox_tst_life_folk, Position3D);
            zeland_life_stand(world, character, (float3) { stands.x + 1, 0, stands.z + 1 }, (float) M_PI * 1.25f);
            zox_tst_life_go(life_listens);
        } else if (f > 300) {
            return 1;
        }
        break;
    case life_listens: {
        zox_tst_waiting = "its lines";
        const entity bubble = zox_tst_life_bubble(world), words = bubble ? zox_get_child_by_id(world, bubble, zox_id(FolkWords)) : 0;
        zox_tst_life_bubbles += bubble && !zox_tst_life_had;
        zox_tst_life_had = bubble != 0;
        if (words && zox_get(words, TextData)->length) {
            zox_tst_life_lines = int_max(zox_tst_life_lines, zox_getv(zox_tst_life_folk, FolkTold));
        }
        if (f == 150) {
            snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s", zox_tst_path("zeland_talk.bmp"));
        }
        if (zox_tst_life_lines == 2 || f > 1800) {
            const float3 to = float3_normalize(physics3_flatten(float3_sub(at, zox_getv(zox_tst_life_folk, Position3D)), float3_up));
            zox_tst_life_faced = float3_dot(float4_rotate_float3(zox_getv(zox_tst_life_folk, Rotation3D), float3_forward), to);
            zeland_life_stand(world, character, (float3) { at.x + 9, 0, at.z + 9 }, 0);
            zox_tst_life_go(life_leaves);
        }
        break;
    }
    case life_leaves:
        zox_tst_waiting = "the bubble to go";
        if (!zox_tst_life_bubble(world) || f > 200) {
            zox_tst_life_go(life_chickens);
        }
        break;
    case life_chickens:
        zox_tst_waiting = "chickens about";
        if (f == 1) {
            zox_each_begin(ZelandChicken);
                if (zox_tst_life_flock < 16) {
                    zox_tst_life_ones[zox_tst_life_flock] = e;
                    zox_tst_life_from[zox_tst_life_flock++] = zox_getv(e, Position3D);
                }
            zox_each_end();
        } else if (f == 600) {
            for (int i = 0; i < zox_tst_life_flock; i++) {
                zox_tst_life_went = fmaxf(zox_tst_life_went, zox_valid(zox_tst_life_ones[i]) ? float3_distance(zox_getv(zox_tst_life_ones[i], Position3D), zox_tst_life_from[i]) : 0);
            }
            zox_tst_life_chicken = zox_tst_life_nearest(world, zox_id(ZelandChicken), at);
            zox_tst_life_go(zox_tst_life_chicken ? life_shy : life_done);
        }
        break;
    case life_shy: {
        zox_tst_waiting = "one to run";
        const float3 is = zox_getv(zox_tst_life_chicken, Position3D);
        if (f == 1) {
            zeland_life_stand(world, character, (float3) { is.x + 0.7f, 0, is.z }, (float) -M_PI / 2);
        } else if (f == 90) {
            zox_tst_life_ran = float3_distance(is, at);
            zox_tst_life_tree = zeland_life_tree(world, at, tree_broad);
            zox_tst_life_go(zox_tst_life_tree ? life_butts : life_done);
        }
        break;
    }
    case life_butts:
        zox_tst_waiting = "a tree headbutted";
        if (f == 1) {
            const float3 is = zox_getv(zox_tst_life_tree, Position3D);
            zox_tst_life_apples = zox_getv(zox_tst_life_tree, ZelandApples);
            zeland_life_stand(world, character, (float3) { is.x, 0, is.z + zox_getv(zox_tst_life_tree, Bounds3D).z + 0.6f }, (float) M_PI);
        } else if (f == 60) {
            button_event_butt(world, (ClickEventData) { .clicker = zox_players[0] });
        } else if (f == 64 || f == 76 || f == 100) {
            char file[32];
            snprintf(file, sizeof(file), "zeland_butt_%i.bmp", f);
            snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s", zox_tst_path(file));
        }
        if (zox_has(zox_tst_life_tree, CopySway)) {
            const float4 sway = zox_getv(zox_tst_life_tree, CopySway);
            zox_tst_life_swayed = fmaxf(zox_tst_life_swayed, fabsf(sway.x) + fabsf(sway.y));
        }
        if (f > 180) {
            zox_tst_life_apples -= zox_getv(zox_tst_life_tree, ZelandApples);
            zox_tst_life_go(life_falls);
        }
        break;
    case life_falls:
        zox_tst_waiting = "its apple to lie";
        if (f > 120) {
            zox_tst_life_apple = 100;
            zox_each_begin(ZelandApple);
                const float3 lies = zox_getv(e, Position3D);
                zox_tst_life_apple = fminf(zox_tst_life_apple, fabsf(lies.y - poly_height_at(world, zox_get_link(world, e, TerrainLink), lies, NULL)));
            zox_each_end();
            zox_tst_life_go(life_done);
        }
        break;
    default:
        return !zox_screenshot_request[0];
    }
    return 0;
}

static void zox_tst_zeland_life_check(ecs* world) {
    zox_tst_check(zox_valid(zox_tst_life_folk), "none of the folk by the start");
    zox_tst_check(zox_tst_life_bubbles >= 2 && zox_tst_life_lines == 2, "it said [%i] lines in [%i] bubbles", zox_tst_life_lines, zox_tst_life_bubbles);
    zox_tst_check(zox_tst_life_faced > 0.9f, "it faces [%.2f] of the way to who's there", zox_tst_life_faced);
    zox_tst_check(!zox_tst_life_bubble(world), "left, its bubble's still there");
    zox_tst_check(zox_tst_life_flock >= 3, "[%i] chickens", zox_tst_life_flock);
    zox_tst_check(zox_tst_life_went > 0.8f, "in 10 seconds no chicken went further than [%.2f] metres", zox_tst_life_went);
    zox_tst_check(zox_tst_life_ran > 1.6f, "walked up to, a chicken's [%.2f] metres off after", zox_tst_life_ran);
    zox_tst_check(zox_tst_life_swayed > 0.01f, "the tree swayed [%.3f]", zox_tst_life_swayed);
    zox_tst_check(zox_tst_life_apples == 1, "[%i] apples fell", zox_tst_life_apples);
    zox_tst_check(zox_tst_life_apple < 0.15f, "the apple's [%.2f] metres off the ground", zox_tst_life_apple);
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(errors == 0, "[%u] errors logged", errors);
}

static void zox_tsts_zeland_life(void) {
    zox_tst_add("zeland_life", zox_tst_zeland_life_ready, zox_tst_zeland_life_check, 90);
}
