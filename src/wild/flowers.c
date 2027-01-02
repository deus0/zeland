// the islands' flowers: a field is one or two kinds, few between the fields, none on the sand, on the snow or on steep ground
#define zeland_flower_apart 3.2f        // metres: a place is tried each so far
#define zeland_flower_thinnest 3        // percent of the places grown, between the fields and in them
#define zeland_flower_thickest 72
#define zeland_flower_looks 3           // of each kind
enum { zeland_daisy, zeland_poppy, zeland_tulip, zeland_bluebell, zeland_flower_kinds };

typedef struct {
    entity looks[zeland_flower_kinds][zeland_flower_looks];
} zeland_flower_kit;

static zeland_flower_kit zeland_flower_kit_new(ecs* world, entity parent, uint seed) {
    // their petals' colours, a look each
    static const char* graphs[zeland_flower_kinds][zeland_flower_looks] = {
        { "daisy petal=250,246,236", "daisy petal=250,246,236", "daisy petal=250,214,226" },
        { "daisy petal=240,104,82 heart=92,60,62", "daisy petal=244,142,74 heart=92,60,62", "daisy petal=246,202,82 heart=180,110,50" },
        { "tulip petal=236,96,112", "tulip petal=250,206,92", "tulip petal=206,120,214" },
        { "bluebell petal=128,124,226", "bluebell petal=154,120,222", "bluebell petal=112,156,236" }
    };
    zeland_flower_kit kit;
    for (int kind = 0; kind < zeland_flower_kinds; kind++) {
        for (int i = 0; i < zeland_flower_looks; i++) {
            char name[64];
            snprintf(name, sizeof(name), "%s seed=%i", graphs[kind][i], (int) (seed % 97) + i + 1);
            kit.looks[kind][i] = spawn_build_copied(world, parent, name);
        }
    }
    return kit;
}

static entity zeland_flower_spawn(ecs* world, entity parent, const zeland_flower_kit* kit, byte kind, uint shape, float3 position, float3 normal) {
    const float4 turn = quaternion_rotate(quaternion_from_to(float3_up, normal), quaternion_from_axis_angle(float3_up, shape % 628 / 100.0f));
    const entity e = spawn_build_copy(world, parent, kit->looks[kind][shape / 628 % zeland_flower_looks], position, turn, 1.1f + shape / 2048 % 100 / 125.0f);
    zox_add(e, ZelandFlower);
    zox_setv(e, CopyWind, 5);
    return e;
}

static void zeland_flowers_grow(ecs* world, const zeland_plot* plot, const zeland_flower_kit* kit) {
    const uint field = (uint) seed_of(plot->seed, "field", 0);
    uint state = zeland_plot_seed(plot, "flowers");
    for (float x = 0; x < plot->wide; x += zeland_flower_apart) {
        for (float z = 0; z < plot->wide; z += zeland_flower_apart) {
            float3 normal, place = { plot->from.x + x + zeland_flower_apart * seed_next_range(&state, 0, 101) / 101.0f, 0,
                plot->from.y + z + zeland_flower_apart * seed_next_range(&state, 0, 101) / 101.0f };
            const uint shape = seed_next(&state);
            const int chance = seed_next_range(&state, 0, 100), other = seed_next_range(&state, 0, 100);
            const float thick = clampf((zeland_noise(place, 0.045f, field) - 0.43f) / 0.1f, 0, 1);
            if (chance >= float_lerp(zeland_flower_thinnest, zeland_flower_thickest, thick)) {
                continue;
            }
            place.y = poly_height_at(world, plot->terrain, place, &normal);
            if (normal.y < 0.86f || place.y < poly_terrain_sea + 1.6f || place.y > poly_terrain_height * 0.6f) {
                continue;
            }
            // whose field it is, by wider noise, with a few of any kind in it
            const int own = (int) (zeland_noise(place, 0.014f, field + 1) * 4 * zeland_flower_kinds) % zeland_flower_kinds;
            zeland_flower_spawn(world, plot->chunk, kit, other < 12 ? shape % zeland_flower_kinds : own, shape, place, normal);
        }
    }
}
