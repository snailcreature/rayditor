#ifndef TERRAIN_H
#define TERRAIN_H
#include <raylib.h>
#include <raymath.h>

#define GRID_COUNT     128.0f
#define VERTEX_COUNT   ((GRID_COUNT + 1) * (GRID_COUNT + 1))
#define TRIANGLE_COUNT ((GRID_COUNT * GRID_COUNT) * 2)

extern const float spacing;
extern const float half_count;

typedef struct Vertex {
    Vector3 position;
    Vector2 texcoord;
} Vertex;

typedef struct VertexArray {
    int     capacity;
    int     length;
    Vertex *elements;
} VertexArray;

typedef struct Triangle {
    int vertex1;
    int vertex2;
    int vertex3;
    int visible;
} Triangle;

typedef struct TriangleArray {
    int       length;
    int       capacity;
    Triangle *elements;
} TriangleArray;

typedef struct Terrain {
    VertexArray   vertices;
    TriangleArray triangles;
} Terrain;

typedef struct ControlPoint {
    Vector3     position;
    BoundingBox bounding_box;
    int         vertex;
} ControlPoint;

typedef struct ControlPointArray {
    int           capacity;
    int           length;
    ControlPoint *elements;
} ControlPointArray;

Vertex VertexArray_Get(VertexArray *array, int index);

Terrain NewTerrain();

Mesh GenMeshTerrain(Terrain *terrain);

ControlPointArray NewControlPointArray(int capacity);

ControlPoint ControlPointArray_Get(ControlPointArray *array, int index);

int ControlPointArray_Push(ControlPointArray *array, ControlPoint point);

#endif // !TERRAIN_H
