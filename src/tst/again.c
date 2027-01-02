// tst: zeland_again, chunks that go and come back have on them what they had: all those close to the player deleted at once, as a land
//  streamed away or given another rule does, whatever their lods were
//  - its rocks are counted: they stay where they're put, the chickens and folk don't
//  - deleted twice, and the first time back is what the second's held to: at first there are more, as one stays grown till it's well away
static int zox_tst_again_stage, zox_tst_again_chunks, zox_tst_again_back, zox_tst_again_before, zox_tst_again_after;

static int zox_tst_again_grown(ecs* world, byte cut) {
    int count = 0;
    zox_each_begin(ZelandGrown);
        if (zox_getv(e, ZelandGrown) & zeland_grew_close) {
            count++;
            if (cut) {
                zox_delete(e);
            }
        }
    zox_each_end();
    return count;
}

static int zox_tst_again_rocks(ecs* world) {
    int count = 0;
    zox_each_begin(ZelandOf);
        count += !zox_has(e, ZelandBeast);
    zox_each_end();
    return count;
}

static byte zox_tst_zeland_again_ready(ecs* world) {
    zox_tst_step(1.0 / 60);
    if (!zox_tst_zeland_boot_ready(world)) {
        return 0;
    }
    static int grown, same;
    const int now = zox_tst_again_grown(world, 0);
    same = now && now == grown ? same + 1 : 0;
    grown = now;
    zox_tst_waiting = "the chunks by the player to have all that's theirs";
    zox_tst_progress(zox_tst_again_stage * 1000 + now);
    // (it does zeland_grow_most a frame, so none for a while: that's all)
    if (same < 30) {
        return 0;
    }
    if (zox_tst_again_stage < 2) {
        zox_tst_again_before = zox_tst_again_rocks(world);
        zox_tst_again_chunks = zox_tst_again_grown(world, 1);
        zox_tst_again_stage++;
        same = grown = 0;
        return 0;
    }
    zox_tst_again_back = now;
    zox_tst_again_after = zox_tst_again_rocks(world);
    return 1;
}

static void zox_tst_zeland_again_check(ecs* world) {
    (void) world;
    zox_log("[tst] [metric] zeland_again: [%i] chunks gone and [%i] back, [%i] rocks before, [%i] after", zox_tst_again_chunks, zox_tst_again_back, zox_tst_again_before, zox_tst_again_after);
    zox_tst_check(zox_tst_again_chunks > 0 && zox_tst_again_before > 0, "no chunk had any");
    zox_tst_check(zox_tst_again_back == zox_tst_again_chunks && zox_tst_again_after == zox_tst_again_before, "[%i] chunks had [%i] rocks, back again [%i] have [%i]",
        zox_tst_again_chunks, zox_tst_again_before, zox_tst_again_back, zox_tst_again_after);
}
