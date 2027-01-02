// --zeland-life <folder>: pictures of who lives on the islands, then quits (bsh/life.sh, with --autostart)
//  - all the folk in a row, chickens up close, a headbutt: drawn back, its head down at the tree, its leaves and apples falling,
//    and one of the folk talking
#define zeland_life_shots 7
#define zeland_life_wait 120.0      // seconds, then it gives up

typedef struct {
    char out[200];
    int shot;
    double begun, since;        // it began, and this picture did
    entity tree;
} ZelandLife;
zoxc_custom(ZelandLife);

// a row along x in front of a place, facing its south
static void zeland_life_row(ecs* world, entity terrain, float3 at, byte chickens) {
    const int count = chickens ? 7 : folk_count;
    for (int i = 0; i < count; i++) {
        float3 foot = { at.x + (i - (count - 1) / 2.0f) * (chickens ? 0.5f : 0.95f), 0, at.z + (chickens ? (i % 3) * 0.45f : 0) };
        foot.y = poly_height_at(world, terrain, foot, NULL);
        const entity e = chickens ? zeland_chicken_spawn(world, terrain, int2_zero, i * 77 + 3, foot) : spawn_folk(world, terrain, int2_zero, 7, (byte) i, foot);
        zox_add(e, ZelandTreeShown);
        if (chickens) {
            zox_setv(e, Rotation3D, quaternion_from_axis_angle(float3_up, i * 1.3f));
        } else {
            zox_remove(e, Folk);        // stood for its picture
            zox_setv(e, Rotation3D, quaternion_identity);
        }
    }
}

// the nearest of a kind of tree to a place
static entity zeland_life_tree(ecs* world, float3 from, byte kind) {
    entity found = 0;
    float nearest = 200;
    zox_each_begin(ZelandTree);
        const float away = float3_distance(zox_getv(e, Position3D), from);
        if (zox_getv(e, ZelandTreeKind) == kind && zox_getv(e, ZelandApples) && zox_has(e, CameraBlock) && away < nearest) {
            nearest = away;
            found = e;
        }
    zox_each_end();
    return found;
}

static void zeland_life_stand(ecs* world, entity character, float3 foot, float yaw) {
    foot.y = poly_height_at(world, zox_get_link(world, character, TerrainLink), foot, NULL) + 0.52f;
    zox_setv(character, Position3D, foot);
    zox_setv(character, Velocity3D, float3_zero);
    zox_setv(character, Rotation3D, quaternion_from_axis_angle(float3_up, yaw));
}

void zeland_life_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(ZelandLife);
    static const char* names[zeland_life_shots] = { "1_folk", "2_chickens", "3_drawn", "4_butt", "5_leaves", "6_apples", "7_talk" };
    static const float waits[zeland_life_shots] = { 2, 2.3f, 1.1f, 1.2f, 1.6f, 2.2f, 5 };      // the butt's three are one after another
    for (int i = 0; i < it->count; i++) {
        zox_sys_o(ZelandLife, life);
        const double now = zox_current_time;
        life->begun = life->begun ? life->begun : now;
        if (zox_screenshot_request[0]) {
            continue;
        }
        if (life->shot == zeland_life_shots || now - life->begun > zeland_life_wait) {
            if (life->shot < zeland_life_shots) {
                zox_loge("[life] gave up at picture [%i]", life->shot);
            }
            engine_end();
            continue;
        }
        const entity player = zox_players[0];
        const entity character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
        const entity camera = zox_valid(player) ? zox_get_link(world, player, CameraLink) : 0;
        if (!zox_valid(character) || !zox_valid(camera) || zox_getv(player, PlayerState) != zox_player_state_playing ||
            zox_getv(camera, CameraState) != zox_camera_state_third_person || zox_getv(camera, CameraLids) > 0) {
            continue;
        }
        const entity terrain = zox_get_link(world, character, TerrainLink);
        const float3 stands = zox_getv(character, Position3D);
        if (!life->since) {
            life->since = now;
            zox_each_begin(ZelandTreeShown);
                zox_delete(e);
            zox_each_end();
            if (life->shot < 2) {
                zeland_life_row(world, terrain, (float3) { stands.x, 0, stands.z + 9 }, life->shot == 1);
            } else if (life->shot == 2) {
                life->tree = zeland_life_tree(world, stands, tree_broad);
                if (!life->tree) {
                    zox_loge("[life] no tree with apples");
                    continue;
                }
                const float3 at = zox_getv(life->tree, Position3D);
                zeland_life_stand(world, character, (float3) { at.x, 0, at.z + zox_getv(life->tree, Bounds3D).z + 0.65f }, (float) M_PI);
            } else if (life->shot == 6) {
                zox_each_begin(Folk);
                    const float3 at = zox_getv(e, Position3D);
                    zeland_life_stand(world, character, (float3) { at.x + 1, 0, at.z + 1 }, (float) M_PI * 1.25f);
                    zox_log("[life] talks to [%s]", zox_getn(e));
                    break;
                zox_each_end();
            }
        }
        if (zox_get_link(world, camera, CameraTarget)) {
            zox_unlink(world, camera, CameraTarget, character);
        }
        const double at = now - life->since;
        float3 eye = float3_add(stands, (float3) { 2.6f, 0.9f, -0.4f }), to = float3_add(stands, (float3) { 0, 0.4f, -0.5f });
        if (life->shot < 2) {
            const float away = life->shot ? 2.4f : 5.5f;
            to = (float3) { stands.x, 0, stands.z + 9 };
            to.y = poly_height_at(world, terrain, to, NULL) + (life->shot ? 0.2f : 0.5f);
            eye = float3_add(to, (float3) { 0, life->shot ? 0.9f : 1.1f, away });
            eye.y = fmaxf(eye.y, poly_height_at(world, terrain, eye, NULL) + 0.5f);
        } else if (life->shot == 4 || life->shot == 5) {
            eye = float3_add(stands, (float3) { 4.5f, 1.2f, 3.5f });
            to = float3_add(stands, (float3) { 0, 0.9f, -0.6f });
        } else if (life->shot == 6) {
            nohud = 0;      // its bubble's on the hud
            eye = float3_add(stands, (float3) { -2.6f, 1.1f, 2.4f });
            to = float3_add(stands, (float3) { -0.5f, 0.5f, -0.5f });
        }
        zox_setv(camera, Position3D, eye);
        zox_setv(camera, Rotation3D, camera_look_at(eye, to));
        if (life->shot == 2 && at > 1 && !zox_has(get_skeleton(world, character), Headbutt)) {
            body_headbutt(world, character);
        }
        if (at > waits[life->shot]) {
            snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s/%s.bmp", life->out, names[life->shot]);
            life->shot++;
            life->since = life->shot >= 3 && life->shot <= 5 ? life->since : 0;
        }
    }
    zox_sys_on_end();
} zoxd_system(zeland_life_system);
