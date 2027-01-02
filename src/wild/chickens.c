// Chickens: a few to a flock here and there on the grass, each wanders about by its home and pecks at the ground, and runs from
//  who comes too close. A body of capsules on the engine's skeleton (bones/ins/capsule_body.c), two legs and no arms
#define zeland_chicken_tall 0.46f       // metres, a cock a little more
#define zeland_chicken_shy 1.5f         // metres, it runs from a player this close
#define zeland_chicken_runs 1.1f        // seconds after it
#define zeland_chicken_reach 6.0f       // metres from home

static const capsule_bone zeland_chicken_bones[] = {
    { &zox_id(BodyChestNode), 0, { 0, 0.4f, 0 }, { 0, 0.5f, 0.02f }, { 0.19f, 0.15f, 0.24f } },
    { &zox_id(BodyHipsNode), 0, { 0, 0.36f, 0 }, { 0, 0.42f, -0.06f }, { 0.15f, 0.08f, 0.16f } },
    { &zox_id(BodyHeadNode), 0, { 0, 0.6f, 0.17f }, { 0, 0.82f, 0.22f }, { 0.11f, 0.12f, 0.12f } },
    { &zox_id(BodyThighNode), 1, { 0.1f, 0.32f, 0 }, { 0.1f, 0.26f, 0 }, { 0.05f, 0.06f, 0.05f } },
    { &zox_id(BodyCalfNode), 1, { 0.1f, 0.19f, 0 }, { 0.1f, 0.115f, 0 }, { 0.025f, 0.07f, 0.025f } },
    { &zox_id(BodyFootNode), 1, { 0.1f, 0.045f, 0 }, { 0.1f, 0.025f, 0.04f }, { 0.05f, 0.025f, 0.08f } },
};
// its feathers, a darker tint of them, its eyes, its comb, nothing, its beak and legs
static const capsule_look zeland_chicken_looks[] = {
    { &zox_id(BodyChestNode), 0, capsule_fur, 1, { 0, 0.49f, -0.02f }, 0.205f, 0.56f, { 0.12f } },
    { &zox_id(BodyChestNode), 1, capsule_pale, 1, { 0.185f, 0.51f, -0.05f }, 0.075f, 0.32f, { 0.2f } },        // wings
    { &zox_id(BodyChestNode), 0, capsule_pale, 0, { 0, 0.69f, -0.28f }, 0.055f, 0.27f, { -0.45f } },           // its tail
    { &zox_id(BodyChestNode), 1, capsule_fur, 0, { 0.055f, 0.65f, -0.27f }, 0.05f, 0.24f, { -0.6f, 0.25f } },
    { &zox_id(BodyChestNode), 0, capsule_fur, 0, { 0, 0.65f, 0.17f }, 0.11f, 0.34f, { 0.2f } },                // its neck
    { &zox_id(BodyHeadNode), 0, capsule_fur, 0, { 0, 0.83f, 0.22f }, 0.118f, 0.24f },
    { &zox_id(BodyHeadNode), 1, capsule_dark, 0, { 0.085f, 0.855f, 0.29f }, 0.021f, 0.055f },
    { &zox_id(BodyHeadNode), 0, capsule_limb, 1, { 0, 0.815f, 0.345f }, 0.035f, 0.11f },
    { &zox_id(BodyHeadNode), 0, capsule_blush, 0, { 0, 0.96f, 0.26f }, 0.032f, 0.08f },                        // its comb
    { &zox_id(BodyHeadNode), 0, capsule_blush, 0, { 0, 0.975f, 0.205f }, 0.035f, 0.1f },
    { &zox_id(BodyHeadNode), 0, capsule_blush, 0, { 0, 0.945f, 0.15f }, 0.03f, 0.08f },
    { &zox_id(BodyHeadNode), 1, capsule_blush, 0, { 0.02f, 0.725f, 0.315f }, 0.027f, 0.07f },
    { &zox_id(BodyThighNode), 1, capsule_fur, 0, { 0.1f, 0.265f, 0 }, 0.062f, 0.15f },
    { &zox_id(BodyCalfNode), 1, capsule_limb, 0, { 0.1f, 0.115f, 0 }, 0.022f, 0.18f },
    { &zox_id(BodyFootNode), 1, capsule_limb, 1, { 0.1f, 0.025f, 0.045f }, 0.022f, 0.15f },
    { &zox_id(BodyFootNode), 1, capsule_limb, 1, { 0.13f, 0.025f, 0.035f }, 0.018f, 0.1f },
    { &zox_id(BodyFootNode), 1, capsule_limb, 1, { 0.07f, 0.025f, 0.035f }, 0.018f, 0.1f },
};

static entity zeland_chicken_spawn(ecs* world, entity terrain, int2 chunk, lint seed, float3 foot) {
    static const color_rgb feathers[][2] = {
        { { 250, 246, 236 }, { 226, 216, 204 } }, { { 198, 124, 72 }, { 150, 86, 56 } }, { { 236, 192, 120 }, { 206, 152, 88 } }, { { 96, 84, 96 }, { 66, 58, 74 } }
    };
    uint state = seed_stream((uint) seed, 1);
    const int kind = seed_next_range(&state, 0, 4);
    const float height = zeland_chicken_tall * (0.85f + 0.3f * seed_next_range(&state, 0, 101) / 100.0f);
    const entity e = spawn_zeland_walker(world, terrain, chunk, seed, foot, 0.22f * height, height, "chicken");
    zox_add(e, ZelandChicken);
    zox_setv(e, ZelandScared, 0);
    capsule_design design = { zeland_chicken_bones, sizeof(zeland_chicken_bones) / sizeof(*zeland_chicken_bones), { zeland_chicken_looks, NULL },
        { sizeof(zeland_chicken_looks) / sizeof(*zeland_chicken_looks), 0 },
        { [capsule_fur] = feathers[kind][0], [capsule_pale] = feathers[kind][1], [capsule_dark] = { 40, 32, 42 }, [capsule_blush] = { 222, 70, 64 }, [capsule_limb] = { 240, 168, 64 } } };
    const entity skeleton = spawn_capsule_body_design(world, e, height, 3, &design, 0);
    zox_setv(skeleton, SpineStoop, 0);
    return e;
}

// a flock on a chunk, or none: more on the plains
#define zeland_flock_chance 45      // percent of the chunks with somewhere for one
static void zeland_flock_grow(ecs* world, const zeland_plot* plot, float2 at, int count) {
    for (int i = 0; i < count; i++) {
        uint state = seed_stream(zeland_plot_seed(plot, "chicken"), i);
        float3 normal, foot = { at.x + seed_next_range(&state, -250, 251) / 100.0f, 0, at.y + seed_next_range(&state, -250, 251) / 100.0f };
        foot.y = poly_height_at(world, plot->terrain, foot, &normal);
        if (normal.y > 0.88f && foot.y > poly_terrain_sea + 1.2f && foot.y < poly_terrain_height * 0.6f) {
            zeland_chicken_spawn(world, plot->terrain, plot->position, (lint) seed_next(&state), foot);
        }
    }
}

static void zeland_chickens_grow(ecs* world, const zeland_plot* plot) {
    uint state = zeland_plot_seed(plot, "flock");
    const int chance = seed_next_range(&state, 0, 100), count = seed_next_range(&state, 2, 5);
    const float2 at = { plot->from.x + plot->wide * seed_next_range(&state, 10, 91) / 100.0f, plot->from.y + plot->wide * seed_next_range(&state, 10, 91) / 100.0f };
    if (chance < zeland_flock_chance) {
        zeland_flock_grow(world, plot, at, count);
    }
}

// how far its body's down at a time, 0 to 1: a few quick pecks, then it looks up
static float zeland_chicken_peck(lint seed, double time) {
    const double at = time * 0.45 + (seed & 127) / 128.0;
    const float t = (float) (at - floor(at));
    const float down = float_smoothstep(t / 0.12f) * (1 - float_smoothstep((t - 0.55f) / 0.12f));
    return down * (0.82f + 0.18f * cosf(t * 70));
}

void zeland_chicken_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(Seed);
    zox_sys_in(Position3D);
    zox_sys_in(HomePosition);
    zox_sys_out(ZelandScared);
    zox_sys_out(MoveDirection);
    zox_sys_out(FaceDirection);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(Seed, seed);
        zox_sys_i(Position3D, position);
        zox_sys_i(HomePosition, home);
        zox_sys_o(ZelandScared, scared);
        zox_sys_o(MoveDirection, move);
        zox_sys_o(FaceDirection, face);
        const entity terrain = zox_get_link(world, e, TerrainLink), skeleton = get_skeleton(world, e);
        float distance;
        float2 off;
        const entity visitor = zeland_visitor(world, position->value, &distance);
        scared->value = visitor && distance < zeland_chicken_shy ? zeland_chicken_runs : fmaxf(0, scared->value - (float) zox_delta_time);
        float peck = 0;
        if (scared->value > 0 && visitor) {
            const float3 from = zox_getv(visitor, Position3D), away = { position->value.x - from.x, 0, position->value.z - from.z };
            const float3 to = float3_add(position->value, float3_scale(float3_normalize(away), 3));
            move->value = float3_scale(stroll_way(world, terrain, position->value, to, from), 0.85f);
        } else if (stroll_goes(seed->value, zox_current_time, zeland_chicken_reach, 50, &off)) {
            const float3 to = { home->value.x + off.x, 0, home->value.z + off.y };
            move->value = float3_scale(stroll_way(world, terrain, position->value, to, home->value), 0.24f);
        } else {
            move->value = float3_zero;
        }
        if (float3_length(move->value) < 0.01f) {
            peck = zeland_chicken_peck(seed->value, zox_current_time);
        }
        face->value = move->value;
        if (zox_valid(skeleton)) {
            zox_setm(skeleton, SpineStoop, peck * 1.05f);
            zox_setm(skeleton, LookAround, peck > 0.05f ? ((float2) { 0, -peck * 0.9f }) : npc_look_around((uint) seed->value, zox_current_time * 2));
        }
    }
    zox_sys_on_end();
} zoxd_system(zeland_chicken_system);
