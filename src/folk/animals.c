// The animals the folk are: a chibi body (the engine's capsule_chibi) with each its own face, ears and tail. In heights
typedef struct {
    const capsule_look* looks;
    int count;
} folk_animal;

// what all wear: a scarf
#define folk_scarf { &zox_id(BodyChestNode), 0, capsule_leaf, 0, { 0, 0.455f, 0 }, 0.145f, 0.29f }, \
    { &zox_id(BodyChestNode), 0, capsule_leaf, 0, { 0.05f, 0.37f, 0.13f }, 0.032f, 0.16f, { -0.15f, 0.12f } }

static const capsule_look folk_fox[] = {
    folk_scarf,
    { &zox_id(BodyHeadNode), 0, capsule_pale, 1, { 0, 0.64f, 0.25f }, 0.085f, 0.25f },
    { &zox_id(BodyHeadNode), 0, capsule_dark, 0, { 0, 0.67f, 0.37f }, 0.03f, 0.06f },
    { &zox_id(BodyHeadNode), 1, capsule_fur, 0, { 0.17f, 0.99f, 0 }, 0.065f, 0.27f, { 0, 0.25f } },
    { &zox_id(BodyHeadNode), 1, capsule_dark, 0, { 0.175f, 1, 0.035f }, 0.04f, 0.19f, { 0, 0.25f } },
    { &zox_id(BodyHipsNode), 0, capsule_fur, 1, { 0, 0.27f, -0.25f }, 0.085f, 0.34f, { 0.35f } },
    { &zox_id(BodyHipsNode), 0, capsule_pale, 1, { 0, 0.34f, -0.41f }, 0.07f, 0.17f, { 0.35f } },
};
static const capsule_look folk_rabbit[] = {
    folk_scarf,
    { &zox_id(BodyHeadNode), 1, capsule_pale, 0, { 0.04f, 0.63f, 0.225f }, 0.06f, 0.12f },
    { &zox_id(BodyHeadNode), 0, capsule_blush, 0, { 0, 0.68f, 0.275f }, 0.026f, 0.052f },
    { &zox_id(BodyHeadNode), 1, capsule_fur, 0, { 0.1f, 1.15f, -0.03f }, 0.058f, 0.46f, { -0.12f, 0.16f } },
    { &zox_id(BodyHeadNode), 1, capsule_blush, 0, { 0.1f, 1.15f, 0.003f }, 0.036f, 0.34f, { -0.12f, 0.16f } },
    { &zox_id(BodyHipsNode), 0, capsule_pale, 0, { 0, 0.25f, -0.16f }, 0.07f, 0.14f },
};
static const capsule_look folk_cat[] = {
    folk_scarf,
    { &zox_id(BodyHeadNode), 1, capsule_pale, 0, { 0.045f, 0.635f, 0.22f }, 0.062f, 0.124f },
    { &zox_id(BodyHeadNode), 0, capsule_blush, 0, { 0, 0.675f, 0.27f }, 0.022f, 0.044f },
    { &zox_id(BodyHeadNode), 1, capsule_fur, 0, { 0.165f, 0.95f, 0 }, 0.07f, 0.2f, { 0, 0.3f } },
    { &zox_id(BodyHeadNode), 1, capsule_blush, 0, { 0.168f, 0.955f, 0.035f }, 0.044f, 0.14f, { 0, 0.3f } },
    { &zox_id(BodyHipsNode), 0, capsule_fur, 0, { 0, 0.34f, -0.24f }, 0.035f, 0.42f, { -0.45f } },
    { &zox_id(BodyHipsNode), 0, capsule_pale, 0, { 0, 0.52f, -0.325f }, 0.037f, 0.1f, { -0.45f } },
};
static const capsule_look folk_frog[] = {
    folk_scarf,
    { &zox_id(BodyHeadNode), 1, capsule_fur, 0, { 0.14f, 0.95f, 0.07f }, 0.095f, 0.19f },
    { &zox_id(BodyHeadNode), 1, capsule_pale, 0, { 0.142f, 0.965f, 0.105f }, 0.074f, 0.148f },
    { &zox_id(BodyHeadNode), 1, capsule_dark, 0, { 0.142f, 0.97f, 0.16f }, 0.034f, 0.068f },
    { &zox_id(BodyHeadNode), 0, capsule_dark, 0, { 0, 0.63f, 0.245f }, 0.011f, 0.2f, { 0, 1.5708f } },     // a wide mouth
    { &zox_id(BodyHeadNode), 0, capsule_pale, 0, { 0, 0.57f, 0.12f }, 0.15f, 0.3f },
};
static const capsule_look folk_mouse[] = {
    folk_scarf,
    { &zox_id(BodyHeadNode), 0, capsule_pale, 1, { 0, 0.64f, 0.24f }, 0.07f, 0.2f },
    { &zox_id(BodyHeadNode), 0, capsule_blush, 0, { 0, 0.655f, 0.345f }, 0.03f, 0.06f },
    { &zox_id(BodyHeadNode), 1, capsule_fur, 0, { 0.24f, 0.95f, -0.02f }, 0.135f, 0.27f },
    { &zox_id(BodyHeadNode), 1, capsule_blush, 0, { 0.245f, 0.95f, 0.04f }, 0.1f, 0.2f },
    { &zox_id(BodyHipsNode), 0, capsule_blush, 1, { 0, 0.24f, -0.27f }, 0.018f, 0.36f, { 0.3f } },
};
static const capsule_look folk_panda[] = {
    folk_scarf,
    { &zox_id(BodyHeadNode), 1, capsule_dark, 0, { 0.12f, 0.725f, 0.19f }, 0.065f, 0.16f, { 0, -0.35f } },
    { &zox_id(BodyHeadNode), 1, capsule_pale, 0, { 0.11f, 0.75f, 0.25f }, 0.016f, 0.032f },
    { &zox_id(BodyHeadNode), 0, capsule_pale, 0, { 0, 0.64f, 0.2f }, 0.095f, 0.19f },
    { &zox_id(BodyHeadNode), 0, capsule_dark, 0, { 0, 0.68f, 0.29f }, 0.03f, 0.06f },
    { &zox_id(BodyHeadNode), 1, capsule_dark, 0, { 0.19f, 0.93f, 0 }, 0.085f, 0.17f },
    { &zox_id(BodyHipsNode), 0, capsule_dark, 0, { 0, 0.24f, -0.14f }, 0.055f, 0.11f },
};
static const capsule_look folk_duck[] = {
    folk_scarf,
    { &zox_id(BodyHeadNode), 0, capsule_limb, 1, { 0, 0.64f, 0.29f }, 0.055f, 0.2f },
    { &zox_id(BodyHeadNode), 1, capsule_limb, 1, { 0.04f, 0.635f, 0.3f }, 0.05f, 0.18f },
    { &zox_id(BodyHeadNode), 0, capsule_fur, 0, { 0, 1, -0.02f }, 0.03f, 0.13f, { -0.5f } },
    { &zox_id(BodyHeadNode), 0, capsule_fur, 0, { 0, 0.99f, 0.03f }, 0.025f, 0.1f, { 0.3f } },
    { &zox_id(BodyHipsNode), 0, capsule_fur, 1, { 0, 0.3f, -0.17f }, 0.06f, 0.2f, { 0.7f } },
};
#define folk_looks(looks) { looks, sizeof(looks) / sizeof(*looks) }
enum { animal_fox, animal_rabbit, animal_cat, animal_frog, animal_mouse, animal_panda, animal_duck, folk_animals_count };
static const folk_animal folk_animals[folk_animals_count] = {
    folk_looks(folk_fox), folk_looks(folk_rabbit), folk_looks(folk_cat), folk_looks(folk_frog), folk_looks(folk_mouse), folk_looks(folk_panda), folk_looks(folk_duck)
};
