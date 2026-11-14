#ifndef HIERARCHICAL_SPATIAL_HASH_C
#define HIERARCHICAL_SPATIAL_HASH_C
#include "spatial_hash.c"
#include <raylib.h>
#include <raymath.h>

#define SUB_HASH_COUNT 8
const unsigned int HASH_BUCKET_COUNT = 32;

typedef struct HierarchicalSpatialHash {
    SpatialHash                     spatial_hash;
    float                           half_unit_mag_sqr;
    struct HierarchicalSpatialHash *sub_hash;
} HierarchicalSpatialHash;

HierarchicalSpatialHash HierarchicalSpatialHash_new(float unit_size) {
    HierarchicalSpatialHash sub_hash[SUB_HASH_COUNT] = {0};
    float                   hu                       = unit_size / 2;

    if (unit_size > 1) {
        for (int i = 0; i < SUB_HASH_COUNT; i++) {
            sub_hash[i] = HierarchicalSpatialHash_new(hu);
        }
    }

    float hums = 3 * (hu * hu);

    return (HierarchicalSpatialHash){
        .spatial_hash      = SpatialHash_new(HASH_BUCKET_COUNT, unit_size),
        .half_unit_mag_sqr = hums,
        .sub_hash          = unit_size > 1 ? sub_hash : NULL,
    };
}

void HSH_free(HierarchicalSpatialHash *hsh) {
    hsh->half_unit_mag_sqr = 0;
    SpatialHash_free(&hsh->spatial_hash);
    if (hsh->sub_hash != NULL) {
        for (int i = 0; i < SUB_HASH_COUNT; i++) {
            HSH_free(&hsh->sub_hash[i]);
        }
    }
}

void HSH_insertBB(HierarchicalSpatialHash *hsh, BoundingBox box, int value) {
    if (hsh->sub_hash != NULL) {
        float box_mag = Vector3DistanceSqr(box.min, box.max);
        if (box_mag <= hsh->half_unit_mag_sqr) {
            int min_hash =
                hashVector3(box.min, hsh->spatial_hash.unit_size / 2);
            int max_hash =
                hashVector3(box.max, hsh->spatial_hash.unit_size / 2);

            if (min_hash == max_hash) {
                int index = min_hash % SUB_HASH_COUNT;
                HSH_insertBB(&hsh->sub_hash[index], box, value);
                return;
            }

            Vector3 half_vec =
                Vector3Scale(Vector3Subtract(box.max, box.min), 0.5f);
            BoundingBox half_bb = {box.min, Vector3Add(box.min, half_vec)};
            HSH_insertBB(hsh, half_bb, value);

            translateBB(&half_bb, (Vector3){half_vec.x, 0, 0});
            HSH_insertBB(hsh, half_bb, value);

            translateBB(&half_bb, (Vector3){0, half_vec.y, 0});
            HSH_insertBB(hsh, half_bb, value);

            translateBB(&half_bb, (Vector3){0, 0, half_vec.z});
            HSH_insertBB(hsh, half_bb, value);

            translateBB(&half_bb, (Vector3){-half_vec.x, 0, 0});
            HSH_insertBB(hsh, half_bb, value);

            translateBB(&half_bb, (Vector3){0, -half_vec.y, 0});
            HSH_insertBB(hsh, half_bb, value);

            translateBB(&half_bb, (Vector3){half_vec.x, 0, 0});
            HSH_insertBB(hsh, half_bb, value);

            translateBB(&half_bb,
                        (Vector3){-half_vec.x, half_vec.y, -half_vec.z});
            HSH_insertBB(hsh, half_bb, value);
            return;
        }
    }

    SpatialHash_insertBB(&hsh->spatial_hash, box, value);
}

#endif /* ifndef HIERARCHICAL_SPATIAL_HASH_C */
