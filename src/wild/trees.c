// the islands' forests, by the land's seed: thick groves with a few trees between them, firs up high, broad and tall ones lower down
//  - none on the sand, in the sea, on steep ground, on the snow, or right by the start
#define zeland_tree_apart 3.0f          // metres: a place is tried each so far
#define zeland_tree_thinnest 14         // percent of the places grown, between the groves and in them
#define zeland_tree_thickest 80
#define zeland_tree_clear 5.0f          // metres round the start
#define zeland_tree_looks 5             // of each kind: a tree's one of them, turned and sized its own way
#define zeland_tree_graph_tall 3.0f     // metres its graphs are drawn
#define zeland_tree_apples 3            // at most on one, a headbutt each (butt.c)

// each kind's looks, built of its nodegraph (res/graphs) by a seed each: every tree is a copy of one (the engine's builder/copies)
typedef struct {
    entity looks[tree_kinds][zeland_tree_looks];
} zeland_tree_kit;

static zeland_tree_kit zeland_tree_kit_new(ecs* world, entity parent, uint seed) {
    static const char* graphs[tree_kinds] = { [tree_fir] = "fir", [tree_broad] = "broadleaf", [tree_tall] = "birch" };
    zeland_tree_kit kit;
    for (int kind = 0; kind < tree_kinds; kind++) {
        for (int i = 0; i < zeland_tree_looks; i++) {
            char name[48];
            snprintf(name, sizeof(name), "%s seed=%i", graphs[kind], (int) (seed % 997) + i + 1);
            kit.looks[kind][i] = spawn_build_copied(world, parent, name);
        }
    }
    return kit;
}

// a tree, its foot at a place
static entity zeland_tree_spawn(ecs* world, entity parent, const zeland_tree_kit* kit, byte kind, uint shape, float3 position, float tall) {
    const float4 turn = quaternion_from_axis_angle(float3_up, shape % 628 / 100.0f);
    const entity e = spawn_build_copy(world, parent, kit->looks[kind][shape / 628 % zeland_tree_looks], position, turn, tall / zeland_tree_graph_tall);
    zox_add(e, ZelandTree);
    zox_setv(e, ZelandTreeKind, kind);
    zox_setv(e, ZelandApples, shape % (zeland_tree_apples + 1));
    zox_setv(e, CopyWind, 1);
    return e;
}

// a chunk's trees, its children: they go with it
static void zeland_trees_grow(ecs* world, const zeland_plot* plot, const zeland_tree_kit* kit) {
    const uint forest = (uint) seed_of(plot->seed, "forest", 0);
    uint state = zeland_plot_seed(plot, "trees");
    for (float x = 0; x < plot->wide; x += zeland_tree_apart) {
        for (float z = 0; z < plot->wide; z += zeland_tree_apart) {
            float3 normal, place = { plot->from.x + x + zeland_tree_apart * 0.8f * seed_next_range(&state, 0, 101) / 100.0f, 0,
                plot->from.y + z + zeland_tree_apart * 0.8f * seed_next_range(&state, 0, 101) / 100.0f };
            const uint shape = seed_next(&state);
            const int chance = seed_next_range(&state, 0, 100), size = seed_next_range(&state, 0, 101), pick = seed_next_range(&state, 0, 100);
            const float thick = clampf((zeland_noise(place, 0.03f, forest) - 0.38f) / 0.2f, 0, 1);
            if (chance >= float_lerp(zeland_tree_thinnest, zeland_tree_thickest, thick)) {
                continue;       // its height isn't asked for
            }
            place.y = poly_height_at(world, plot->terrain, place, &normal);
            const float2 off = { place.x - plot->start.x, place.z - plot->start.z };
            if (normal.y < 0.75f || place.y < poly_terrain_sea + 1 || place.y > poly_terrain_height * 0.75f ||
                off.x * off.x + off.y * off.y < zeland_tree_clear * zeland_tree_clear) {
                continue;
            }
            // the higher up, the more firs
            const byte kind = pick < 30 + 80 * place.y / poly_terrain_height ? tree_fir : (pick % 3 ? tree_broad : tree_tall);
            const float tall = (kind == tree_broad ? 2.6f : 3.4f) * (0.7f + 0.8f * size / 100.0f);
            const tree_form form = tree_form_new(kind, tall);
            // its foot down in the slope, so none of it's off the ground
            place.y -= form.trunk * sqrtf(1 - normal.y * normal.y) / normal.y + 0.02f;
            const entity e = zeland_tree_spawn(world, plot->chunk, kit, kind, shape, place, tall);
            zox_setv(e, CameraBlock, ((float3) { form.crown * 0.8f, tall * form.bare, tall }));     // its leaves
            zox_setv(e, Bounds3D, ((float3) { form.trunk * 0.8f, tall * 0.5f, form.trunk * 0.8f }));    // its trunk, solid as it's close (grow.c)
            zox_setv(e, ColliderOffset, ((float3) { 0, tall * 0.5f, 0 }));
        }
    }
}
