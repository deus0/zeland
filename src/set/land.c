// its land: an island half a kilometre wide, a mountain in its middle, in a sea of others for ever, in the engine's chunks (src/terrains/poly/meshing), its ground blended from four
//  textures (res/graphs/textures)
#define zeland_far 1100      // metres its camera sees: as far as its chunks are (the engine's Far RD)
#define zeland_near 0.1f     // and from: the engine's few millimetres leave depth too coarse to tell sea from its bed out there

static void set_zeland_land(void) {
    poly_terrain_rule = poly_islands_height;
    poly_terrain_cells = int2_zero;
    poly_terrain_cell = 2;
    poly_terrain_islands = 620;
    fog_density = 0.0026f;      // the next islands seen through haze (the engine's 0.03 is gone in 70 metres)
    const float top = 1000, shore = poly_terrain_sea + 1, snow = 0.78f * poly_terrain_height;
    const PolySurface surfaces[] = {
        { .texture = "meadow", .metres = 5 },
        { .texture = "beach", .metres = 6, .heights = { -top, shore }, .slopes = { 0, 90 }, .fade_height = 1.2f },
        { .texture = "crag", .metres = 7, .heights = { -top, top }, .slopes = { 38, 90 }, .fade_slope = 10 },
        { .texture = "firn", .metres = 6, .heights = { snow, top }, .slopes = { 0, 50 }, .fade_height = 8, .fade_slope = 10 }
    };
    poly_terrain_surfaces_count = sizeof(surfaces) / sizeof(surfaces[0]);
    memcpy(poly_terrain_surfaces, surfaces, sizeof(surfaces));
}
