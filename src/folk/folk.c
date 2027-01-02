#define folk_near 3.0f          // metres, a player this close is faced and talked to
#define folk_leaves 4.5f        // and this far away it's left
#define folk_listens 2.5        // seconds after a line, one still there hears the next
#define folk_reach 5.0f         // metres from home it strolls

// one of the people at its home
static entity spawn_folk(ecs* world, entity terrain, int2 chunk, lint seed, byte who, float3 foot) {
    const folk_person* person = &folk_people[who];
    const float height = person->size;
    const entity e = spawn_zeland_walker(world, terrain, chunk, seed_of(seed, person->name, 0), foot, 0.24f * height, height, person->name);
    zox_add(e, Folk);
    zox_setv(e, FolkWho, who);
    zox_setv(e, FolkTold, 0);
    spawn_folk_body(world, e, person, height);
    return e;
}

// one strolls by its home, a player near it's stood for, faced and looked at
void folk_stroll_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(Seed);
    zox_sys_in(FolkWho);
    zox_sys_in(Position3D);
    zox_sys_in(HomePosition);
    zox_sys_out(MoveDirection);
    zox_sys_out(FaceDirection);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(Seed, seed);
        zox_sys_i(FolkWho, who);
        zox_sys_i(Position3D, position);
        zox_sys_i(HomePosition, home);
        zox_sys_o(MoveDirection, move);
        zox_sys_o(FaceDirection, face);
        float distance;
        float2 off;
        const entity visitor = zeland_visitor(world, position->value, &distance);
        const byte meets = visitor && distance < folk_near;
        float3 way = float3_zero;
        if (!meets && stroll_goes(seed->value, zox_current_time, folk_reach, 55, &off)) {
            const float3 to = { home->value.x + off.x, 0, home->value.z + off.y };
            way = stroll_way(world, zox_get_link(world, e, TerrainLink), position->value, to, home->value);
        }
        move->value = float3_scale(way, folk_people[who->value].pace);
        if (meets) {
            const float3 to = float3_sub(zox_getv(visitor, Position3D), position->value);
            face->value = (float3) { to.x, 0, to.z };
        } else {
            face->value = way;
        }
        const entity skeleton = get_skeleton(world, e);
        if (zox_valid(skeleton)) {
            zox_setm(skeleton, LookAround, meets ? float2_zero : npc_look_around((uint) seed->value, zox_current_time));
            zox_setm(skeleton, LookTarget, meets ? visitor : 0);
        }
    }
    zox_sys_on_end();
} zoxd_system(folk_stroll_system);

// who a character is by: who it's talked with till it leaves, else the nearest near enough
static entity folk_beside(ecs* world, float3 at, entity talks) {
    if (zox_valid(talks) && float3_distance(at, zox_getv(talks, Position3D)) < folk_leaves) {
        return talks;
    }
    entity nearest = 0;
    float closest = folk_near;
    zox_each_begin(Folk);
        const float distance = float3_distance(at, zox_getv(e, Position3D));
        if (distance < closest) {
            closest = distance;
            nearest = e;
        }
    zox_each_end();
    return nearest;
}

// each player's bubble: who it's by says a line, the next as one stays, till all are said. Left, it's gone
void folk_talk_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(PlayerState);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(PlayerState, state);
        const entity canvas = player_own_canvas(world, e), camera = zox_get_link(world, e, CameraLink);
        if (!zox_valid(canvas) || !zox_valid(camera)) {
            continue;
        }
        entity bubble = 0;
        zox_each_child(world, canvas, zox_id(FolkBubble), shown) {
            bubble = zox_has(shown, UIClosing) ? bubble : shown;
        }
        const entity talks = bubble ? zox_get_link(world, bubble, FolkBubbleLink) : 0;
        const entity character = zox_get_link(world, e, CharacterLink);
        const entity folk = state->value == zox_player_state_playing && zox_valid(character) ? folk_beside(world, zox_getv(character, Position3D), talks) : 0;
        if (bubble && (folk != talks || !folk)) {
            ui_pop_out(world, bubble);
            continue;       // the next one's once this one's closing
        }
        if (!folk) {
            continue;
        }
        if (!bubble) {
            spawn_folk_bubble(world, canvas, camera, folk);
            continue;
        }
        int to;
        zox_setv(bubble, LayoutPosition, folk_bubble_place(world, canvas, camera, folk, zox_getv(bubble, LayoutSize), &to));
        const entity tail = zox_get_child_by_id(world, bubble, zox_id(FolkTail));
        if (zox_valid(tail)) {
            zox_setv(tail, LayoutPosition, folk_tail_place(to));
        }
        const double said = zox_getv(bubble, FolkSaid);
        if (said && zox_getv(folk, FolkTold) % folk_lines && zox_current_time - said > folk_listens) {
            ui_pop_out(world, bubble);
        }
    }
    zox_sys_on_end();
} zoxd_system(folk_talk_system);

// a line is all typed out: it's said, the next time is the next
static void folk_said_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_remove(e, AnimateTextEnded);
        const entity bubble = zox_get_parent(world, e), folk = zox_valid(bubble) ? zox_get_link(world, bubble, FolkBubbleLink) : 0;
        if (zox_valid(folk)) {
            zox_setv(bubble, FolkSaid, zox_current_time);
            zox_setv(folk, FolkTold, (zox_getv(folk, FolkTold) + 1) % folk_lines);
        }
    }
}
