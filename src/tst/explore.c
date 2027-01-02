// tst: zeland_explore, W held over the island (round what's in the way) till the player has crossed two edges between chunks: at every step the
//  chunk it's on is whole, drawn and as high as what it stands on, it's never under the ground, and the land's lods follow it
#define zox_tst_explore_edges 2
static double zox_tst_explore_clock, zox_tst_explore_aside;     // simulated seconds, and till when it goes round something
static float3 zox_tst_explore_last;
static double zox_tst_explore_looked;
static int2 zox_tst_explore_on;
static int zox_tst_explore_steps, zox_tst_explore_crossed, zox_tst_explore_wrong, zox_tst_explore_under, zox_tst_explore_apart, zox_tst_explore_lods;
static byte zox_tst_explore_had[64];

static void zox_tst_explore_hold(ecs* world, byte forward, byte aside) {
    entity devices[zox_children_capacity];
    const uint length = zox_get_children_by_id(world, zox_players[0], devices, zox_children_capacity, zox_id(Device));
    for (uint i = 0; i < length; i++) {
        if (zox_has(devices[i], Keyboard)) {
            keyboard_set_key(world, keyboard_get_key(world, devices[i], zox_key_w), forward);
            keyboard_set_key(world, keyboard_get_key(world, devices[i], zox_key_d), aside);
        }
    }
}

// the drawn ground under a place: the height of the chunk's own triangle there, NAN if it has none
static float zox_tst_explore_drawn(ecs* world, entity chunk, float3 at) {
    const MeshVertices* vertices = zox_get(chunk, MeshVertices);
    const MeshIndicies* indices = zox_get(chunk, MeshIndicies);
    for (int i = 0; i + 2 < indices->length; i += 3) {
        const float3 a = vertices->value[indices->value[i]], b = vertices->value[indices->value[i + 1]], c = vertices->value[indices->value[i + 2]];
        const float whole = (b.x - a.x) * (c.z - a.z) - (c.x - a.x) * (b.z - a.z);
        const float u = ((at.x - a.x) * (c.z - a.z) - (c.x - a.x) * (at.z - a.z)) / whole, v = ((b.x - a.x) * (at.z - a.z) - (at.x - a.x) * (b.z - a.z)) / whole;
        if (u >= -1e-4f && v >= -1e-4f && u + v <= 1.0001f) {
            return a.y + u * (b.y - a.y) + v * (c.y - a.y);
        }
    }
    return NAN;
}

static byte zox_tst_zeland_explore_ready(ecs* world) {
    zox_tst_waiting = "the game to play";
    if (!zox_tst_zeland_boot_ready(world)) {
        return 0;
    }
    const entity character = zox_get_link(world, zox_players[0], CharacterLink);
    if (!zox_valid(character) || (!zox_tst_explore_steps && !zox_getv(character, Grounded))) {
        return 0;
    }
    zox_delta_time_override = 1.0 / 60;
    zox_delta_time_override_count = 2;
    zox_tst_explore_clock += 1.0 / 60;
    zox_tst_progress(zox_tst_explore_steps);
    zox_tst_waiting = "the player to cross the land";
    const entity terrain = zox_get_link(world, character, TerrainLink);
    const int length = zox_getv(terrain, PolyChunkLength);
    const float3 position = zox_getv(character, Position3D), at = float3_sub(position, zox_getv(terrain, Position3D));
    const int2 on = poly_chunk_under(at, length * zox_getv(terrain, PolyCellSize));
    const entity chunk = find_poly_chunk(world, terrain, on);
    const float ground = poly_height_at(world, terrain, position, NULL);
    // it walks to -z: a new row of chunks, as it starts on an edge of two and may wander over that one
    zox_tst_explore_crossed += zox_tst_explore_steps && on.y < zox_tst_explore_on.y;
    zox_tst_explore_on = (int2) { on.x, zox_tst_explore_steps ? int_min(on.y, zox_tst_explore_on.y) : on.y };
    zox_tst_explore_wrong += !chunk || zox_getv(chunk, PolyChunkLod) || !zox_getv(chunk, MeshRenderCount);
    zox_tst_explore_under += position.y < ground;
    if (chunk && zox_get(chunk, MeshVertices)->length) {
        zox_tst_explore_apart += !(fabsf(zox_tst_explore_drawn(world, chunk, at) - ground) < 0.01f);
    }
    for (int i = 0; i < 64; i++) {
        const entity other = find_poly_chunk(world, terrain, (int2) { i % 8 - 4, i / 8 - 4 });
        const byte lod = other ? zox_getv(other, PolyChunkLod) : poly_chunk_lod_none;
        zox_tst_explore_lods += zox_tst_explore_steps && lod != zox_tst_explore_had[i];
        zox_tst_explore_had[i] = lod;
    }
    // held up by a tree or a rock: aside for a second
    if (zox_tst_explore_clock - zox_tst_explore_looked > 1) {
        if (zox_tst_explore_steps && float3_distance(position, zox_tst_explore_last) < 1) {
            zox_tst_explore_aside = zox_tst_explore_clock + 1;
        }
        zox_tst_explore_looked = zox_tst_explore_clock;
        zox_tst_explore_last = position;
    }
    zox_tst_explore_steps++;
    const byte done = zox_tst_explore_crossed >= zox_tst_explore_edges || zox_tst_explore_clock > 120;
    zox_tst_explore_hold(world, !done, !done && zox_tst_explore_clock < zox_tst_explore_aside);
    return done;
}

static void zox_tst_zeland_explore_check(ecs* world) {
    (void) world;
    zox_log("[tst] explored for [%.1f] seconds, [%i] edges crossed, now on chunk [%i %i], [%i] lods changed", zox_tst_explore_clock, zox_tst_explore_crossed,
        zox_tst_explore_on.x, zox_tst_explore_on.y, zox_tst_explore_lods);
    zox_tst_check(zox_tst_explore_crossed >= zox_tst_explore_edges, "it crossed [%i] edges between chunks", zox_tst_explore_crossed);
    zox_tst_check(!zox_tst_explore_wrong, "for [%i] steps of [%i] the chunk it was on wasn't whole and drawn", zox_tst_explore_wrong, zox_tst_explore_steps);
    zox_tst_check(!zox_tst_explore_under, "it was under the ground for [%i] steps", zox_tst_explore_under);
    zox_tst_check(!zox_tst_explore_apart, "for [%i] steps what was drawn wasn't what it stood on", zox_tst_explore_apart);
    zox_tst_check(zox_tst_explore_lods > 0, "no chunk's lod changed on the way");
    zox_tst_check(zox_log_errors_count == zox_tst_errors_start, "errors were logged");
}
