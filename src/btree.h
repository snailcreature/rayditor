#ifndef BTREE_H
#define BTREE_H
#include <raylib.h>

typedef struct IntBTreeNode {
    int data;
    int parentIndex;
    int leftIndex;
    int rightIndex;
} IntBTreeNode;

/*
 * Create a new BTreeNode holding `data`, not connected to any other nodes.

 */
IntBTreeNode newIntBTreeNode(int data);

/*
 * Array of BTreeNodes.
 * 
 * Keeps the nodes tightly-packed in memory for
 * efficiency.
 */
typedef struct IntBTreeNodeArray {
    unsigned int  length;
    unsigned int  capacity;
    IntBTreeNode *nodes;
} IntBTreeNodeArray;

/*
 * Create a new array of BTreeNodes
 */
IntBTreeNodeArray newIntBTreeNodeArray();

/*
 * Remove the nodes from an array.
 */
void clearIntBTreeNodeArray(IntBTreeNodeArray *array);

/*
 * Free the dynamic memory held by an array, destroying it.
 */
void freeIntBTreeNodeArray(IntBTreeNodeArray *array);

/*
 * Push a node onto the back of the array, resizing its allocated memory if
 * needed.
 */
void pushIntBTreeNodeArray(IntBTreeNodeArray *array, IntBTreeNode node);

/*
 * Set the value of an element in the array.
 */
void setIntBTreeNodeArray(IntBTreeNodeArray *array,
                          unsigned int       index,
                          IntBTreeNode       node);

/*
 * Get a copy of a node in the array.
 */
IntBTreeNode getIntBTreeNodeArray(IntBTreeNodeArray *array, unsigned int index);

/*
 * Get a reference to a node in the array.
 */
IntBTreeNode *getRefIntBTreeNodeArray(IntBTreeNodeArray *array,
                                      unsigned int       index);

/*
 * Swap the node at `index` with the last node in the array and then drop
 * the last element.
 *
 * Automatically re-connects the swapped node to its parent and children.
 */
void swapDeleteBTreeNodeArray(IntBTreeNodeArray *array, unsigned int index);

/*
* A self balancing BTree set for storing integers.
 */
typedef struct IntBTree {
    unsigned int      depth;
    unsigned int      splitLength;
    int               rootIndex;
    IntBTreeNodeArray nodes;
} IntBTree;

/*
 * Create a new, empty BTree
 */
IntBTree newIntBTree();

/*
 * Free the dynamic memory held by the BTree, destroying it.
 */
void freeIntBTree(IntBTree *btree);

/*
 * Clear all nodes from the BTree.
 */
void resetIntBTree(IntBTree *btree);

/*
 * Find the index of the node in `btree->nodes` holding `value`.
 *
 *
 * Returns `-1` if no matching node found.
 */
int findIntBTree(IntBTree *btree, int value);

/*
 * Insert `data` into the BTree, returning early if it already exists in the
 * set.
 */
void insertIntBTree(IntBTree *btree, int data);

/*
 * Remove `value` from the set, if it is in there.
 */
void removeIntBtree(IntBTree *btree, int value);

#endif // !BTREE_H
