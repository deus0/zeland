// What's on a chunk of the land comes with it, by the land's seed and where it is, so it's the same when it's come back to
//  - its trees once it's near enough to make them out, kept till it goes. They're solid only while it's close
//  - its rocks, flowers, chickens and folk once it's close, gone again once it's far or it goes itself, however that comes about. One
//    that's moved off by then, or is held, stays: it's the chunk's it's on now, as long as that one has its own
//  - trees and flowers are its children, what moves the land's: a chunk's own were a table each, all that bodies cost once for each
#define zeland_grow_most 2          // chunks a frame
#define zeland_woods_lod 2          // the coarsest a chunk's drawn with trees on it
#define zeland_close_lod 0
#define zeland_folk_chance 22       // percent of the chunks with somewhere for one
enum { zeland_grew_woods = 1, zeland_grew_close = 2 };

// one of the folk, if a chunk has a home for it
static void zeland_folk_grow(ecs* world, const zeland_plot* plot) {
    uint state = zeland_plot_seed(plot, "folk");
    float3 normal, foot = { plot->from.x + plot->wide * seed_next_range(&state, 15, 86) / 100.0f, 0, plot->from.y + plot->wide * seed_next_range(&state, 15, 86) / 100.0f };
    if (seed_next_range(&state, 0, 100) >= zeland_folk_chance) {
        return;
    }
    foot.y = poly_height_at(world, plot->terrain, foot, &normal);
    if (normal.y > 0.9f && foot.y > poly_terrain_sea + 1.2f) {
        // never one beside itself
        const int who = plot->position.x + plot->position.y * 4 + (int) ((ulong) plot->seed % folk_count);
        spawn_folk(world, plot->terrain, plot->position, plot->seed + plot->position.x * 7919 + plot->position.y, (byte) (who - floor_div(who, folk_count) * folk_count), foot);
    }
}

// by the start, whatever the chunks have: a rock of each size, one of the folk to be met first, and a flock
static void zeland_start_grow(ecs* world, const zeland_plot* plot) {
    if (!int2_equals(poly_chunk_under(plot->start, plot->wide), plot->position)) {
        return;
    }
    zeland_rocks_by_start(world, plot);
    float3 normal;
    for (int k = 0; k < 40; k++) {
        const float way = k * 2.4f, off = 5 + k * 0.1f;
        float3 foot = { plot->start.x + sinf(way) * off, 0, plot->start.z + cosf(way) * off };
        foot.y = poly_height_at(world, plot->terrain, foot, &normal);
        if (normal.y > 0.92f) {
            spawn_folk(world, plot->terrain, plot->position, plot->seed, (byte) ((ulong) plot->seed % folk_count), foot);
            break;
        }
    }
    zeland_flock_grow(world, plot, (float2) { plot->start.x + 4.5f, plot->start.z - 5 }, 4);
}

static void zeland_trees_solid(ecs* world, entity chunk, byte solid) {
    zox_each_child(world, chunk, zox_id(ZelandTree), tree) {
        zox_set_tag(tree, SolidBox, solid);
    }
}

// what came with a chunk goes, but what's on another by now
//  - given to that one there and then, not once the frame's changes are made: it may be gone in the same ones, and takes this with it
static void zeland_movers_cut(ecs* world, entity terrain, int2 position) {
    const float wide = zox_getv(terrain, StreamChunkSize);
    zox_each_begin(ZelandOf);
        if (zox_get_parent(world, e) != terrain || !int2_equals(zox_getv(e, ZelandOf), position)) {
            continue;
        }
        const int2 on = poly_chunk_under(zox_getv(e, Position3D), wide);
        const entity chunk = int2_equals(on, position) ? 0 : find_poly_chunk(world, terrain, on);
        if (zox_valid(chunk) && zox_has(chunk, ZelandGrown) && zox_getv(chunk, ZelandGrown) & zeland_grew_close) {
            zox_getm(e, ZelandOf)->value = on;
        } else {
            zox_delete(e);
        }
    zox_each_end();
}

static void zeland_close_cut(ecs* world, entity terrain, entity chunk, int2 position) {
    zox_each_child(world, chunk, zox_id(ZelandFlower), flower) {
        zox_delete(flower);
    }
    zeland_trees_solid(world, chunk, 0);
    zeland_movers_cut(world, terrain, position);
}

void zeland_grow_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(PolyChunkPosition);
    zox_sys_in(PolyChunkLod);
    zox_sys_in(Position3DBounds);
    zox_sys_out(ZelandGrown);
    int count = 0;
    for (int i = 0; i < it->count && count < zeland_grow_most; i++) {
        zox_sys_e();
        zox_sys_i(PolyChunkPosition, position);
        zox_sys_i(PolyChunkLod, lod);
        zox_sys_i(Position3DBounds, box);
        zox_sys_o(ZelandGrown, grown);
        const entity terrain = zox_get_parent(world, e);
        if (lod->value > zeland_close_lod + 1 && grown->value & zeland_grew_close) {
            zeland_close_cut(world, terrain, e, position->value);
            grown->value &= ~zeland_grew_close;
        }
        const byte wants = (lod->value <= zeland_woods_lod ? zeland_grew_woods : 0) | (lod->value <= zeland_close_lod ? zeland_grew_close : 0);
        const byte grows = wants & ~grown->value;
        if (!grows || !zox_has(terrain, ZelandWild)) {
            continue;
        }
        if (box->value.w < poly_terrain_sea + 1) {
            grown->value |= wants;
            continue;       // all of it's sand or sea
        }
        const ZelandWild* wild = zox_get(terrain, ZelandWild);
        const float wide = zox_getv(terrain, StreamChunkSize);
        const zeland_plot plot = { terrain, e, zox_getv(terrain, Seed), position->value, { position->value.x * wide, position->value.y * wide }, wide, wild->start };
        count++;
        if (grows & zeland_grew_woods) {
            zeland_trees_grow(world, &plot, &wild->trees);
            grown->value |= zeland_grew_woods;
            continue;       // the rest of it on another frame, its trees there by then
        }
        grown->value |= zeland_grew_close;
        zeland_trees_solid(world, e, 1);
        zeland_flowers_grow(world, &plot, &wild->flowers);
        zeland_rocks_grow(world, &plot);
        zeland_chickens_grow(world, &plot);
        zeland_folk_grow(world, &plot);
        zeland_start_grow(world, &plot);
    }
    zox_sys_on_end();
} zoxd_system(zeland_grow_system);

// a chunk's nothing on it yet
static void zeland_chunk_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_setv(e, ZelandGrown, 0);
    }
}

// a chunk goes, close or not: what came with it and isn't its child goes too, or it would be there twice once it's back
static void zeland_chunk_removed_event(iter* it) {
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(ZelandGrown);
    zox_sys_in(PolyChunkPosition);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(ZelandGrown, grown);
        zox_sys_i(PolyChunkPosition, position);
        const entity terrain = zox_get_parent(world, e);
        if (grown->value & zeland_grew_close && zox_valid(terrain) && zox_has(terrain, ZelandWild)) {
            zeland_movers_cut(world, terrain, position->value);
        }
    }
}

// the land's looks made, and where its player starts kept clear
static void zeland_wild_begin(ecs* world, entity terrain, float3 start) {
    const uint seed = (uint) seed_of(zox_getv(terrain, Seed), "looks", 0);
    const ZelandWild wild = { zeland_tree_kit_new(world, terrain, seed), zeland_flower_kit_new(world, terrain, seed), start };
    zox_set_ptr(terrain, ZelandWild, wild);
}
