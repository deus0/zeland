// --zeland-trees <folder>: pictures of its trees (models/poly/fun/tree.c), then quits (bsh/trees.sh, with --autostart)
//  - each kind, then all, small to tall and a seed each, over the sea in the sun; then the forest as it's played and from above, its flowers,
//    a field of them, the shore, and out to sea from up the mountain
#define zeland_trees_wait 240.0     // seconds, then it gives up
#define zeland_trees_shots 10
#define zeland_trees_row 6

typedef struct {
    char out[200];
    int shot, frames;
    double begun;
} ZelandTrees;
zoxc_custom(ZelandTrees);
zox_tag(ZelandTreeShown);

static void zeland_trees_show(ecs* world, int shot, float3 at) {
    const zeland_tree_kit kit = zeland_tree_kit_new(world, 0, 1);
    for (int i = 0; i < tree_kinds * zeland_tree_looks; i++) {
        zox_add(kit.looks[i / zeland_tree_looks][i % zeland_tree_looks], ZelandTreeShown);
    }
    for (int row = 0; row < tree_kinds; row++) {
        for (int i = 0; i < zeland_trees_row && (shot == tree_kinds || shot == row); i++) {
            const float3 off = { (i - (zeland_trees_row - 1) * 0.5f) * 3, 0, shot == tree_kinds ? (1 - row) * 4 : 0 };
            const entity e = zeland_tree_spawn(world, 0, &kit, row, (i % zeland_tree_looks) * 628 + i * 50, float3_add(at, off), 1.5f + i * 0.7f);
            zox_add(e, ZelandTreeShown);
        }
    }
}

static void zeland_flowers_show(ecs* world, float3 at) {
    const zeland_flower_kit kit = zeland_flower_kit_new(world, 0, 1);
    for (int i = 0; i < zeland_flower_kinds * zeland_flower_looks; i++) {
        const int kind = i / zeland_flower_looks, look = i % zeland_flower_looks;
        zox_add(kit.looks[kind][look], ZelandTreeShown);
        const float3 off = { (kind - 1.5f) * 1.1f, 0, (1 - look) * 1.0f };
        zox_add(zeland_flower_spawn(world, 0, &kit, kind, look * 628, float3_add(at, off), float3_up), ZelandTreeShown);
    }
}

// the flower nearest a place with many round it
static float3 zeland_field_find(ecs* world, float3 near_to) {
    float3 places[512];
    int count = 0;
    zox_each_begin(ZelandFlower);
        if (count < 512) {
            places[count++] = zox_getv(e, Position3D);
        }
    zox_each_end();
    float3 best = near_to;
    float most = -INFINITY;
    for (int i = 0; i < count; i++) {
        int round = 0;
        for (int j = 0; j < count; j++) {
            round += float3_distance(places[i], places[j]) < 8;
        }
        const float worth = round - float3_distance(places[i], near_to) * 0.1f;
        if (worth > most) {
            most = worth;
            best = places[i];
        }
    }
    return best;
}

void zeland_trees_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(ZelandTrees);
    static const char* names[zeland_trees_shots] = { "1_fir", "2_broad", "3_tall", "4_all", "5_forest", "6_island", "7_flowers", "8_field", "9_shore", "10_far" };
    for (int i = 0; i < it->count; i++) {
        zox_sys_o(ZelandTrees, trees);
        const double now = zox_current_time;
        trees->begun = trees->begun ? trees->begun : now;
        if (zox_screenshot_request[0]) {
            continue;
        }
        if (trees->shot == zeland_trees_shots || now - trees->begun > zeland_trees_wait) {
            if (trees->shot < zeland_trees_shots) {
                zox_loge("[trees] gave up at picture [%i]", trees->shot);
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
        const float3 high = { 0, 200, 0 };
        if (!trees->frames++) {
            zox_each_begin(ZelandTreeShown);
                zox_delete(e);
            zox_each_end();
            if (trees->shot <= tree_kinds) {
                zeland_trees_show(world, trees->shot, high);
            } else if (trees->shot == 6) {
                zeland_flowers_show(world, high);
            }
        }
        // the camera let go of its character, where each picture's taken from
        if (zox_get_link(world, camera, CameraTarget)) {
            zox_unlink(world, camera, CameraTarget, character);
        }
        const float3 stands = zox_getv(character, Position3D);
        float3 eye = float3_add(high, (float3) { 0, 3.2f, 13 }), to = float3_add(high, (float3) { 0, 1.9f, 0 });
        if (trees->shot == tree_kinds) {
            eye = float3_add(high, (float3) { 0, 9, 17 });
        } else if (trees->shot == 4) {
            eye = float3_add(stands, (float3) { 2, 2.5f, 8 });
            to = float3_add(stands, (float3) { 0, 1.5f, -4 });
        } else if (trees->shot == 5) {
            eye = float3_add(stands, (float3) { 20, 45, 60 });
            to = float3_add(stands, (float3) { 0, 5, -20 });
        } else if (trees->shot == 6) {
            eye = float3_add(high, (float3) { 0, 1.5f, 3.4f });
            to = float3_add(high, (float3) { 0, 0.1f, 0 });
        } else if (trees->shot == 7) {
            to = zeland_field_find(world, stands);
            eye = float3_add(to, (float3) { 1, 1.6f, 5 });
            eye.y = fmaxf(eye.y, poly_height_at(world, zox_get_link(world, character, TerrainLink), eye, NULL) + 1);
        } else if (trees->shot >= 8) {
            // where the land south of the start goes under the sea, or its mountain's top
            const entity terrain = zox_get_link(world, character, TerrainLink);
            float3 at = float3_zero;
            while (trees->shot == 8 && at.z < 400 && poly_height_at(world, terrain, at, NULL) > poly_terrain_sea) {
                at.z += 1;
            }
            at.y = poly_height_at(world, terrain, at, NULL);
            eye = float3_add(at, trees->shot == 8 ? (float3) { -14, 6, -4 } : (float3) { 0, 8, 0 });
            to = float3_add(at, trees->shot == 8 ? (float3) { 4, 0, 4 } : (float3) { 60, -4, 100 });
        }
        zox_setv(camera, Position3D, eye);
        zox_setv(camera, Rotation3D, camera_look_at(eye, to));
        if (trees->frames == (trees->shot == 9 ? 90 : 40)) {
            snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s/%s.bmp", trees->out, names[trees->shot]);
            trees->shot++;
            trees->frames = 0;
        }
    }
    zox_sys_on_end();
} zoxd_system(zeland_trees_system);
