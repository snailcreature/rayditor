#ifndef HIERARCHICAL_SPATIAL_HASH_H
#define HIERARCHICAL_SPATIAL_HASH_H
#include "spatial_hash.h"
#include <raylib.h>
#include <raymath.h>

#define SUB_HASH_COUNT 8
const unsigned int HASH_BUCKET_COUNT = 32;

typedef struct HierarchicalSpatialHash {
    SpatialHash                     spatial_hash;
    float                           half_unit_mag_sqr;
    struct HierarchicalSpatialHash *sub_hash;
} HierarchicalSpatialHash;

HierarchicalSpatialHash HierarchicalSpatialHash_new(float unit_size);

void HSH_free(HierarchicalSpatialHash *hsh);

void HSH_insertBB(HierarchicalSpatialHash *hsh, BoundingBox box, int value);

#endif
