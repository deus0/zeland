// the islands' rocks, by the land's seed: one of each size by the start, the rest on land that isn't steep
//  - pebbles for one hand, boulders for two arms, and some too heavy to lift; their mass from their size
#define zeland_rocks_tried 16       // places in a chunk: those in the sea or too steep get none
#define zeland_rocks_clear 5        // metres round the start with only its own
#define zeland_rock_density 700.0f  // kg a cubic metre of its box: stone's 2600, light to carry
#define zeland_rock_sizes 3
static const float2 zeland_rock_size[zeland_rock_sizes] = { { 0.04f, 0.048f }, { 0.11f, 0.15f }, { 0.3f, 0.55f } };  // half, metres

// 0: no rock, it's too steep or under the sea there
static byte zeland_rock_spawn(ecs* world, const zeland_plot* plot, uint* state, int size, float x, float z) {
    float3 normal;
    const float height = poly_height_at(world, plot->terrain, (float3) { x, 0, z }, &normal);
    const float least = zeland_rock_size[size].x, more = zeland_rock_size[size].y - least;
    float3 half;
    half.x = least + more * seed_next_range(state, 0, 101) / 100.0f;
    half.y = (least + more * seed_next_range(state, 0, 101) / 100.0f) * 0.85f;
    half.z = least + more * seed_next_range(state, 0, 101) / 100.0f;
    const uint shape = seed_next(state);
    const float turn = seed_next_range(state, 0, 628) / 100.0f;
    if (normal.y < 0.94f || height < poly_terrain_sea + 1) {
        return 0;
    }
    const entity e = spawn_rock_mesh(world, plot->terrain, float3_zero, shape, half);
    loose_body_add(world, e, (float3) { x, height + half.y, z }, half, 8 * half.x * half.y * half.z * zeland_rock_density);
    zox_setv(e, Rotation3D, quaternion_rotate(quaternion_from_to(float3_up, normal), quaternion_from_axis_angle(float3_up, turn)));
    zox_link(world, e, TerrainLink, plot->terrain);
    zox_add(e, DisableParentTransform);     // its own place, not its parent's
    zox_setv(e, ZelandOf, plot->position);
    return 1;
}

// a third of the way round the start each, then spiralling out till it's gentle enough and off those before it: each can be walked up to
static void zeland_rocks_by_start(ecs* world, const zeland_plot* plot) {
    uint state = seed_stream((uint) seed_of(plot->seed, "rock", 0), 0);
    float2 taken[zeland_rock_sizes];
    for (int i = 0, count = 0; i < zeland_rock_sizes; i++) {
        for (int k = 0; k < 60; k++) {
            const float way = (i / (float) zeland_rock_sizes + k * 0.382f) * 2 * (float) M_PI, off = 1.6f + k * 0.1f;
            const float2 at = { plot->start.x + off * sinf(way), plot->start.z - off * cosf(way) };
            byte clear = 1;
            for (int j = 0; j < count; j++) {
                clear &= fabsf(at.x - taken[j].x) + fabsf(at.y - taken[j].y) > 2;
            }
            if (clear && zeland_rock_spawn(world, plot, &state, i, at.x, at.y)) {
                taken[count++] = at;
                break;
            }
        }
    }
}

static void zeland_rocks_grow(ecs* world, const zeland_plot* plot) {
    uint state = zeland_plot_seed(plot, "rocks");
    for (int i = 0; i < zeland_rocks_tried; i++) {
        const float x = plot->from.x + seed_next_range(&state, 0, 1001) / 1000.0f * plot->wide;
        const float z = plot->from.y + seed_next_range(&state, 0, 1001) / 1000.0f * plot->wide;
        if (fabsf(x - plot->start.x) > zeland_rocks_clear || fabsf(z - plot->start.z) > zeland_rocks_clear) {
            zeland_rock_spawn(world, plot, &state, i % zeland_rock_sizes, x, z);
        }
    }
}
