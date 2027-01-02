// What grows and lives on the islands: trees, rocks, flowers, chickens and the folk, a chunk of the land at a time
zox_tag(ZelandTree);
zox_tag(ZelandFlower);
zox_tag(ZelandChicken);
zox_tag(ZelandApple);
zox_tag(ActionButt);        // a headbutt (butt.c)
zoxc_float(ZelandScared);   // seconds a chicken still runs
zoxc_byte(ZelandTreeKind);
zoxc_byte(ZelandApples);    // a tree's left to fall
zoxc_byte(ZelandGrown);     // a chunk's: what of it has grown (grow.c)

// a chunk of the land as what grows on it sees it
typedef struct {
    entity terrain, chunk;
    lint seed;
    int2 position;
    float2 from;        // its corner in the world, metres
    float wide;
    float3 start;       // where its player starts
} zeland_plot;

static uint zeland_plot_seed(const zeland_plot* plot, const char* what) {
    return seed_stream((uint) seed_of(plot->seed, what, 0), (uint) plot->position.x * 73856093u ^ (uint) plot->position.y * 19349663u);
}

// 0 to 1 over the land, the same on both sides of a chunk's edge
static float zeland_noise(float3 at, float frequency, uint seed) {
    const double off = 32000;       // perlin's for places over 0
    return (float) perlin_octaves(at.x + off, at.z + off, frequency, seed, 2);
}

#include "trees.c"
#include "rocks.c"
#include "flowers.c"
#include "chickens.c"

// a land's: the builds its trees and flowers are copies of
typedef struct {
    zeland_tree_kit trees;
    zeland_flower_kit flowers;
    float3 start;
} ZelandWild;
zoxc_custom(ZelandWild);

#include "grow.c"
#include "butt.c"

static void zox_wild_zeland(ecs* world) {
    zoxd_tag(ZelandTree);
    zoxd_tag(ZelandFlower);
    zoxd_tag(ZelandChicken);
    zoxd_tag(ZelandApple);
    zoxd_tag(ActionButt);
    zoxd_float(ZelandScared);
    zoxd_byte(ZelandTreeKind);
    zoxd_byte(ZelandApples);
    zoxd_byte(ZelandGrown);
    zoxd(ZelandWild);
    zox_on_add(zeland_chunk_event, [none] poly_chunks.PolyChunk);
    zox_observer(zeland_chunk_removed_event, EcsOnRemove, [in] zoxgame.ZelandGrown, [in] poly_chunks.PolyChunkPosition);
    zox_system_1(
        zeland_grow_system,
        zoxp_spawn,
        [in] poly_chunks.PolyChunkPosition,
        [in] poly_chunks.PolyChunkLod,
        [in] transforms3.Position3DBounds,
        [out] zoxgame.ZelandGrown,
        [none] poly_chunks.PolyChunk
    );
    zox_system(
        zeland_chicken_system,
        zoxp_contacts,
        [in] core.Seed,
        [in] transforms3.Position3D,
        [in] players.HomePosition,
        [out] zoxgame.ZelandScared,
        [out] characters3.MoveDirection,
        [out] characters3.FaceDirection,
        [none] zoxgame.ZelandChicken
    );
    add_input_action(world, zox_id(ActionButt), 1, 0);
    bind_key(world, zox_id(MapGameplay), zox_id(ActionButt), zox_key_f);
    bind_button(world, zox_id(MapGameplay), zox_id(ActionButt), zox_btn_b);
    zox_on_add(zeland_butt_pressed, [none] zoxgame.ActionButt, [none] inputs.KeyDown);
    zox_on_add(zeland_butt_event, [none] bones.HeadbuttHit);
}
