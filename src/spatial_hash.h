#ifndef SPATIAL_HASH_H
#define SPATIAL_HASH_H
#include <raylib.h>
#include <raymath.h>
#include <sys/types.h>

#include "btree.h"

int hashVector3(Vector3 vec, float spacial_unit);

void translateBB(BoundingBox *bb, Vector3 translation);

extern const Vector3 SPATIAL_HASH_OFFSET;

typedef struct SpatialHash {
    unsigned int bucket_count;
    unsigned int live_buckets;
    float        unit_size;
    float        unit_mag_sqr;
    int         *sparse;
    IntBTree    *buckets;
} SpatialHash;

SpatialHash SpatialHash_new(unsigned int bucket_count, float unit_size);

void SpatialHash_insertBB(SpatialHash *hash, BoundingBox box, int value);

IntBTree *SpatialHash_hashGet(SpatialHash *hash, Vector3 vec);

void SpatialHash_free(SpatialHash *hash);

#endif // !SPATIAL_HASH_H
