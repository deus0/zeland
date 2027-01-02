#define folk_lines 3

// who they are: what animal, how large (of a player), how fast they stroll (of a walk), their colours, and what they say, in turn
typedef struct {
    const char* name;
    byte animal;
    float size, pace;
    color_rgb fur, scarf, limb;
    const char* lines[folk_lines];
} folk_person;

static const folk_person folk_people[] = {
    { "Ember", animal_fox, 1, 0.3f, { 226, 112, 58 }, { 74, 128, 150 }, { 92, 58, 54 }, {
        "You look like someone who headbutts trees. Go on. Nobody's watching.",
        "The round ones drop apples. The pointy ones just drop hints.",
        "I planted that forest! Well. I stood near it while it grew." } },
    { "Juniper", animal_rabbit, 0.9f, 0.36f, { 214, 196, 176 }, { 196, 92, 104 }, { 214, 196, 176 }, {
        "Shh, I'm counting daisies. Seven thousand and... oh no.",
        "One. Two. This is your fault, you know.",
        "The tulips don't count. They know what they did." } },
    { "Moss", animal_frog, 0.86f, 0.24f, { 122, 176, 84 }, { 232, 178, 76 }, { 122, 176, 84 }, {
        "The sea's moving again. It does that. I've complained.",
        "I can see three other islands from the beach. They never wave back.",
        "Waves, though. Plenty of waves. Heh. Heh." } },
    { "Pip", animal_mouse, 0.74f, 0.44f, { 172, 160, 164 }, { 238, 206, 96 }, { 172, 160, 164 }, {
        "I'm not small! You're just standing very close to yourself.",
        "I lifted a rock once. It was a pebble. It was a BIG pebble.",
        "One day I'll ride a chicken over those hills. Don't tell them." } },
    { "Clove", animal_cat, 0.94f, 0.26f, { 108, 110, 132 }, { 224, 128, 92 }, { 108, 110, 132 }, {
        "I don't chase the chickens. We have an understanding.",
        "They understand that I could.",
        "You may go now. Or stay. I've stopped paying attention." } },
    { "Dumpling", animal_panda, 1.12f, 0.18f, { 240, 236, 228 }, { 110, 158, 104 }, { 62, 58, 70 }, {
        "I was going to climb the mountain today. Then I saw it.",
        "It's very high, isn't it? You can enjoy that from here.",
        "If you go up, say hello to the top for me." } },
    { "Waddles", animal_duck, 0.82f, 0.34f, { 244, 222, 128 }, { 92, 140, 190 }, { 236, 142, 60 }, {
        "People keep asking if I'm a chicken. ME. Look at this scarf!",
        "Chickens wander about all day pecking at nothing. I stroll.",
        "...There's a good patch of nothing over there, actually." } },
    { "Saffron", animal_fox, 0.96f, 0.28f, { 236, 190, 120 }, { 150, 104, 168 }, { 150, 104, 84 }, {
        "Fell over again? That's not falling, that's lying down quickly.",
        "I do all my best thinking halfway down a hill.",
        "The trick is to look like you meant it." } },
    { "Bao", animal_panda, 1.04f, 0.2f, { 236, 226, 214 }, { 206, 96, 84 }, { 104, 78, 70 }, {
        "Every island has a different shape. I asked for a round one.",
        "Some are all meadow, some are all mountain. This one's mostly here.",
        "If you walk far enough you'd need to swim. So don't." } },
};
#define folk_count (int) (sizeof(folk_people) / sizeof(*folk_people))

// its body, by who it is
static entity spawn_folk_body(ecs* world, entity character, const folk_person* person, float height) {
    const color_rgb tints[capsule_tints] = { [capsule_fur] = person->fur, [capsule_pale] = { 250, 238, 218 }, [capsule_dark] = { 46, 36, 48 },
        [capsule_blush] = { 240, 150, 146 }, [capsule_leaf] = person->scarf, [capsule_limb] = person->limb };
    const folk_animal* animal = &folk_animals[person->animal];
    const capsule_design design = capsule_chibi(animal->looks, animal->count, tints);
    return spawn_capsule_body_design(world, character, height, 30 * person->size * person->size, &design, 0);
}
