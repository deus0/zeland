// The folk: chibi animals who live on the islands, each with its own look, name, voice and things to say
//  - one strolls by its home, and stands and faces a player that comes near (stroll.c, folk.c)
//  - what it says is in a bubble over its head, typed out in its voice: a line, the next if one stays to listen (bubble.c)
//  - who they are is people.c, what animals animals.c
zox_tag(ZelandBeast);       // one that lives on the islands and gets about: gone as it's far
zox_tag(Folk);              // one that talks
zoxc_int2(ZelandOf);        // on one that gets about or is carried, a rock too, all the land's children: the chunk it came with (wild/grow.c)
zoxc_byte(FolkWho);         // which of the people it is
zoxc_byte(FolkTold);        // how many of its lines it's said
zox_tag(FolkBubble);        // what one says, on a player's canvas
zox_tag(FolkBubbleLink);    // and who says it
zox_tag(FolkWords);         // its text
zox_tag(FolkTail);          // what points from it to who says it
zoxc_double(FolkSaid);      // when its line was all typed out, 0 not yet
static entity prefab_folk_words;

#include "stroll.c"
#include "animals.c"
#include "people.c"
#include "font.c"
#include "bubble.c"
#include "folk.c"

// a text typed out a letter at a time, in a box of its own size
static void spawn_prefabs_folk(ecs* world) {
    zox_prefab_child(prefab_text);
    zox_prefab_name("folk_words");
    zox_add(e, FolkWords);
    zox_setv(e, TargetText, 0);
    zox_setv(e, AnimateTextBegin, 0);
    zox_setv(e, AnimateTextTime, 0.03f);
    zox_setv(e, AnimateTextTimeLimits, ((float2) { 0.02f, 0.05f }));
    zox_setv(e, VoiceIndex, 0);
    zox_add(e, TextWrap);
    prefab_folk_words = e;
}

static void zox_folk_zeland(ecs* world) {
    zoxd_tag(ZelandBeast);
    zoxd_tag(Folk);
    zoxd_int2(ZelandOf);
    zoxd_byte(FolkWho);
    zoxd_byte(FolkTold);
    zoxd_tag(FolkBubble);
    zoxd_nf_link(FolkBubbleLink);
    zoxd_tag(FolkWords);
    zoxd_tag(FolkTail);
    zoxd_double(FolkSaid);
    spawn_prefabs_folk(world);
    zox_system(
        folk_stroll_system,
        zoxp_contacts,
        [in] core.Seed,
        [in] zoxgame.FolkWho,
        [in] transforms3.Position3D,
        [in] players.HomePosition,
        [out] characters3.MoveDirection,
        [out] characters3.FaceDirection,
        [none] zoxgame.Folk
    );
    zox_system_1(
        folk_talk_system,
        zoxp_spawn,
        [in] players.PlayerState,
        [none] players.Player
    );
    zox_on_add(folk_said_event, [none] zoxgame.FolkWords, [none] texts.AnimateTextEnded);
    // its letters said as they come, as a dialogue's
    zox_on_add(
        dialogue_sound_event,
        [in] texts.TargetText,
        [in] texts.TextData,
        [out] dialogues.VoiceIndex,
        [none] zoxgame.FolkWords,
        [none] texts.GlyphSpawnedDirty
    );
}
