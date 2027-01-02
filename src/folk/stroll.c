// How those who live on the islands get about: each has a home, and strolls to somewhere by it or stands a while, in turn, by its
//  seed and the time. A player near is turned to, as far as its land is dry
#define stroll_thinks 5.0       // seconds it goes one way, or stands
#define stroll_there 0.35f      // metres, close enough to where it goes

// the nearest player's character to a place, 0 none plays
static entity zeland_visitor(ecs* world, float3 at, float* distance) {
    entity nearest = 0;
    *distance = INFINITY;
    for (int i = 0; i < players_playing; i++) {
        const entity player = zox_players[i], character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
        if (zox_valid(character) && zox_has(character, Position3D) && zox_getv(player, PlayerState) == zox_player_state_playing) {
            const float away = float3_distance(at, zox_getv(character, Position3D));
            if (away < *distance) {
                *distance = away;
                nearest = character;
            }
        }
    }
    return nearest;
}

// where one goes at a time, off its home: 0 it stands where it is. share: percent of its time it's on its way
static byte stroll_goes(lint seed, double time, float reach, int share, float2* off) {
    const double at = time / stroll_thinks + (seed & 255) / 256.0;
    uint state = seed_stream((uint) seed, (uint) at);
    const int way = seed_next_range(&state, 0, 628), far = seed_next_range(&state, 30, 101), goes = seed_next_range(&state, 0, 100);
    *off = (float2) { sinf(way / 100.0f) * reach * far / 100.0f, cosf(way / 100.0f) * reach * far / 100.0f };
    return goes < share;
}

// its way to a place, flat, shorter as it's there. Not into the sea or off a steep side: it turns for home
static float3 stroll_way(ecs* world, entity terrain, float3 from, float3 to, float3 home) {
    float3 way = { to.x - from.x, 0, to.z - from.z };
    const float length = float3_length(way);
    if (length < stroll_there) {
        return float3_zero;
    }
    way = float3_scale(way, 1 / length);
    float3 normal;
    const float ahead = poly_height_at(world, terrain, float3_add(from, float3_scale(way, 1.2f)), &normal);
    if (ahead < poly_terrain_sea + 0.5f || normal.y < 0.75f) {
        const float3 back = { home.x - from.x, 0, home.z - from.z };
        return float3_length(back) < stroll_there ? float3_zero : float3_normalize(back);
    }
    return float3_scale(way, clampf(length, 0, 1));
}

// one of them made: walked by its own system, not the engine's ai. It goes as the chunk its home's on is far
static entity spawn_zeland_walker(ecs* world, entity terrain, int2 chunk, lint seed, float3 foot, float radius, float height, const char* name) {
    const entity e = spawn_walker(world, 0, zox_get_parent(world, terrain), terrain, (float3) { foot.x, foot.y + height / 2 + 0.02f, foot.z }, radius, height);
    set_character3_npc(world, e, 0);
    zox_remove(e, Npc);
    zox_remove(e, Jumper);
    set_ZoxName(world, e, name);
    zox_setv(e, Seed, seed);
    zox_setv(e, HomePosition, foot);
    zox_setv(e, Rotation3D, quaternion_from_axis_angle(float3_up, seed % 628 / 100.0f));
    zox_add(e, ZelandBeast);
    zox_add(e, DisableParentTransform);
    zox_setv(e, ZelandOf, chunk);
    zox_set_parent(world, e, terrain);
    return e;
}
