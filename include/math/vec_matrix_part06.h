#ifndef MATH_VEC_MATRIX_PART06_H
#define MATH_VEC_MATRIX_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

/* 2D XZ bounding box associated with a scene region slot. */
typedef struct SceneRegionBounds2f {
    f32 min_x;
    f32 min_z;
    f32 max_x;
    f32 max_z;
} SceneRegionBounds2f;

STATIC_ASSERT(sizeof(SceneRegionBounds2f) == 0x10, "SceneRegionBounds2f size mismatch");
STATIC_ASSERT(offsetof(SceneRegionBounds2f, min_z) == 0x04, "SceneRegionBounds2f min_z mismatch");
STATIC_ASSERT(offsetof(SceneRegionBounds2f, max_x) == 0x08, "SceneRegionBounds2f max_x mismatch");
STATIC_ASSERT(offsetof(SceneRegionBounds2f, max_z) == 0x0C, "SceneRegionBounds2f max_z mismatch");

/* Entry in the scene registry pairing an offset-table handle with 2D XZ bounds. */
typedef struct SceneRegionSlot {
    SwarmOffsetTable **table_handle;
    const SceneRegionBounds2f *bounds;
} SceneRegionSlot;

/* Layout of gSceneRegistry starting at the region table header. */
typedef struct SceneRegistryData {
    u8 reserved_header[0x15E0]; /* TODO: map earlier gSceneRegistry fields */
    s32 region_count;
    SceneRegionSlot regions[];
} SceneRegistryData;

STATIC_ASSERT(offsetof(SceneRegistryData, region_count) == 0x15E0, "SceneRegistryData region_count mismatch");

/* Spatial entry stored inside offset-table sub-entry 2 of a scene region. */
typedef struct SceneSpatialEntry {
    u32 reserved_00[24]; /* TODO: map spatial entry payload */
    u32 key_words[16];
    BBox3f bounds;
    u8 reserved_b8[2]; /* TODO */
    u8 flag_ba;        /* TODO: non-zero marks query result as flagged */
    u8 reserved_bb[5]; /* TODO */
} SceneSpatialEntry;

STATIC_ASSERT(sizeof(SceneSpatialEntry) == 0xC0, "SceneSpatialEntry size mismatch");
STATIC_ASSERT(offsetof(SceneSpatialEntry, key_words) == 0x60, "SceneSpatialEntry key_words mismatch");
STATIC_ASSERT(offsetof(SceneSpatialEntry, bounds) == 0xA0, "SceneSpatialEntry bounds mismatch");
STATIC_ASSERT(offsetof(SceneSpatialEntry, flag_ba) == 0xBA, "SceneSpatialEntry flag_ba mismatch");

/* Header for offset-table sub-entry 2 containing spatial entries. */
typedef struct SceneSpatialTable {
    u32 reserved_00; /* TODO */
    u32 entry_count;
    SceneSpatialEntry entries[];
} SceneSpatialTable;

STATIC_ASSERT(offsetof(SceneSpatialTable, entry_count) == 0x04, "SceneSpatialTable entry_count mismatch");
STATIC_ASSERT(offsetof(SceneSpatialTable, entries) == 0x08, "SceneSpatialTable entries mismatch");

#endif /* MATH_VEC_MATRIX_PART06_H */
