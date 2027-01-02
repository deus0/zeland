// What a headbutt does (the engine's bones/sys/headbutt.c): the nearest thing ahead takes it
//  - a tree shakes, those beside it a little, leaves come down, and off the round ones apples too, a few till there are no more
//  - a rock or an apple's knocked away, one of the folk or a chicken hops back
#define zeland_butt_reach 0.55f         // metres from its middle past its own half width to what it hits
#define zeland_butt_kick 110.0f         // kg metres a second
static const SoundEffect zeland_sound_thud = { "headbutt", instrument_knock, 38, 42, 0.16f, 0.2f, 2.6f, 2.9f };
static const SoundEffect zeland_sound_cluck = { "cluck", instrument_tock, 68, 76, 0.07f, 0.1f, 1.8f, 2.1f };

typedef struct {
    entity hit;
    float away;         // metres to its side
} zeland_butted;

// one at a place with a half width, if it's nearer ahead than what's found
static void zeland_butt_try(zeland_butted* found, entity e, float3 from, float3 front, float3 at, float half) {
    const float3 to = { at.x - from.x, 0, at.z - from.z };
    const float length = float3_length(to), away = length - half;
    if (fabsf(at.y - from.y) < 1.2f && away < found->away && (length < half || float3_dot(front, to) > 0.6f * length)) {
        *found = (zeland_butted) { e, away };
    }
}

static zeland_butted zeland_butt_ahead(ecs* world, entity character, float3 from, float3 front) {
    zeland_butted found = { 0, zeland_butt_reach };
    zox_each_begin(ZelandTree);
        float3 at = zox_getv(e, Position3D);
        at.y = from.y;      // its trunk, however tall
        zeland_butt_try(&found, e, from, front, at, zox_has(e, Bounds3D) ? zox_getv(e, Bounds3D).x : 0);
    zox_each_end();
    zox_each_begin(Loose3D);
        zeland_butt_try(&found, e, from, front, zox_getv(e, Position3D), zox_getv(e, Bounds3D).x);
    zox_each_end();
    zox_each_begin(ZelandBeast);
        if (e != character) {
            zeland_butt_try(&found, e, from, front, zox_getv(e, Position3D), zox_getv(e, Bounds3D).x);
        }
    zox_each_end();
    return found;
}

static void zeland_apple_drop(ecs* world, entity tree, uint* state) {
    const float3 foot = zox_getv(tree, Position3D), leaves = zox_getv(tree, CameraBlock);
    const float way = seed_next_range(state, 0, 628) / 100.0f, off = leaves.x * 0.7f + 0.1f, radius = 0.075f;
    const float3 at = { foot.x + sinf(way) * off, foot.y + leaves.y + 0.15f, foot.z + cosf(way) * off };
    const color_rgb skins[] = { { 214, 62, 56 }, { 232, 148, 60 }, { 168, 190, 70 } };
    const entity e = spawn_capsule_mesh(world, zox_get_parent(world, zox_get_parent(world, tree)), radius, radius * 2, skins[seed_next_range(state, 0, 3)]);
    zox_add(e, DisableParentTransform);
    zox_add(e, ZelandApple);
    loose_body_add(world, e, at, float3_single(radius * 0.8f), 0.2f);
    zox_setv(e, Velocity3D, ((float3) { sinf(way) * 0.6f, 0, cosf(way) * 0.6f }));
    zox_link(world, e, TerrainLink, zox_get_parent(world, zox_get_parent(world, tree)));
    zox_setv(e, ZelandOf, zox_getv(zox_get_parent(world, tree), PolyChunkPosition));
}

static void zeland_tree_butted(ecs* world, entity tree, float3 front, uint* state) {
    const float3 foot = zox_getv(tree, Position3D), leaves = zox_getv(tree, CameraBlock);
    const byte kind = zox_getv(tree, ZelandTreeKind);
    zox_each_begin(ZelandTree);
        const float away = float3_distance(zox_getv(e, Position3D), foot);
        if (e == tree || away < 3.5f) {
            const float push = e == tree ? 1.5f : 0.35f * (1 - away / 3.5f);
            build_copy_shake(world, e, (float2) { front.x * push, front.z * push });
        }
    zox_each_end();
    static const color looks[tree_kinds] = { [tree_fir] = { 62, 112, 72, 255 }, [tree_broad] = { 120, 156, 62, 255 }, [tree_tall] = { 206, 160, 62, 255 } };
    const float middle = (leaves.y + leaves.z) / 2, high = (leaves.z - leaves.y) / 2;
    const particle3_burst fall = {
        .position = { foot.x, foot.y + middle, foot.z },
        .velocity = { 0, -0.3f, 0 }, .spread = { 0.7f, 0.5f, 0.7f }, .gravity = { 0, -1.1f, 0 },
        .life = 1.9f, .fallback = looks[kind], .count = 36, .prefab = prefab_particle3_cube,
        .jitter = { leaves.x, high * 0.7f, leaves.x }, .size = 3.2f };
    spawn_particle3_burst(world, 0, &fall, seed_next(state));
    const byte had = zox_getv(tree, ZelandApples);
    if (kind == tree_broad && had) {
        zox_setv(tree, ZelandApples, had - 1);
        zeland_apple_drop(world, tree, state);
    }
}

static void zeland_butt_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        const float3 from = zox_getv(e, Position3D), front = float4_rotate_float3(zox_getv(e, Rotation3D), float3_forward);
        const zeland_butted found = zeland_butt_ahead(world, e, from, front);
        if (!found.hit) {
            continue;
        }
        uint state = seed_stream((uint) found.hit, (uint) (zox_current_time * 1000));
        set_sound_source(world, spawn_sound_effect_data(world, &zeland_sound_thud), e);
        if (zox_has(found.hit, ZelandTree)) {
            zeland_tree_butted(world, found.hit, front, &state);
            continue;
        }
        if (zox_has(found.hit, ZelandChicken)) {
            set_sound_source(world, spawn_sound_effect_data(world, &zeland_sound_cluck), found.hit);
            zox_setv(found.hit, ZelandScared, 3);
        }
        const float speed = fminf(4, zeland_butt_kick / fmaxf(1, zox_getv(found.hit, Mass)));
        physics3_kick(world, found.hit, (float3) { front.x * speed, speed * 0.6f, front.z * speed });
    }
}

// pressed: its player's character does it
static void zeland_butt(ecs* world, entity player) {
    body_headbutt(world, zox_get_link(world, player, CharacterLink));
}

static void zeland_butt_pressed(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zeland_butt(world, get_input_action_player(world, it->entities[i]));
    }
}

static void button_event_butt(ecs* world, ClickEventData event) {
    zeland_butt(world, event.clicker);
}
