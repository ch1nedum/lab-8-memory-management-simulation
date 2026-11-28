
// list/list.c
//
// Implementation for linked list.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

// Create an empty list.
list_t *list_alloc() {
    list_t *list = malloc(sizeof(list_t));

    if (list == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    list->head = NULL;
    return list;
}

// Create a node containing a block.
node_t *node_alloc(block_t *blk) {
    node_t *node = malloc(sizeof(node_t));

    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    node->next = NULL;
    node->blk = blk;
    return node;
}

// Free a node.
void node_free(node_t *node) {
    free(node);
}

// Free every node and block, then the list itself.
void list_free(list_t *l) {
    if (l == NULL)
        return;

    node_t *current = l->head;

    while (current != NULL) {
        node_t *next = current->next;

        free(current->blk);
        free(current);

        current = next;
    }

    free(l);
}

// Print the contents of a list.
void list_print(list_t *l) {
    if (l == NULL || l->head == NULL) {
        printf("list is empty\n");
        return;
    }

    node_t *current = l->head;

    while (current != NULL) {
        block_t *b = current->blk;
        printf("PID=%d START:%d END:%d", b->pid, b->start, b->end);
        current = current->next;
    }
}

// Return the number of nodes in a list.
int list_length(list_t *l) {
    int i = 0;
    node_t *current = l->head;

    while (current != NULL) {
        i++;
        current = current->next;
    }

    return i;
}

// Add a block to the back of the list.
void list_add_to_back(list_t *l, block_t *blk) {
    node_t *newNode = node_alloc(blk);

    if (l->head == NULL) {
        l->head = newNode;
        return;
    }

    node_t *current = l->head;

    while (current->next != NULL)
        current = current->next;

    current->next = newNode;
}

// Add a block to the front of the list.
void list_add_to_front(list_t *l, block_t *blk) {
    node_t *newNode = node_alloc(blk);

    newNode->next = l->head;
    l->head = newNode;
}

// Add a block at a specified index.
void list_add_at_index(list_t *l, block_t *blk, int index) {
    if (index <= 0 || l->head == NULL) {
        list_add_to_front(l, blk);
        return;
    }

    node_t *current = l->head;
    int i = 0;

    while (current->next != NULL && i < index - 1) {
        current = current->next;
        i++;
    }

    node_t *newNode = node_alloc(blk);
    newNode->next = current->next;
    current->next = newNode;
}

// Insert a block in ascending order by starting address.
void list_add_ascending_by_address(list_t *l, block_t *newblk) {
    node_t *newNode = node_alloc(newblk);

    if (l->head == NULL ||
        newblk->start < l->head->blk->start) {
        newNode->next = l->head;
        l->head = newNode;
        return;
    }

    node_t *current = l->head;

    while (current->next != NULL &&
           current->next->blk->start <= newblk->start) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

// Insert a block in ascending order by block size.
void list_add_ascending_by_blocksize(list_t *l, block_t *newblk) {
    node_t *newNode = node_alloc(newblk);
    int newSize = newblk->end - newblk->start + 1;

    if (l->head == NULL) {
        l->head = newNode;
        return;
    }

    int headSize = l->head->blk->end -
                   l->head->blk->start + 1;

    if (newSize < headSize) {
        newNode->next = l->head;
        l->head = newNode;
        return;
    }

    node_t *current = l->head;

    while (current->next != NULL) {
        int nextSize = current->next->blk->end -
                       current->next->blk->start + 1;

        if (newSize < nextSize)
            break;

        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

// Insert a block in descending order by block size.
void list_add_descending_by_blocksize(list_t *l, block_t *blk) {
    node_t *newNode = node_alloc(blk);
    int newSize = blk->end - blk->start + 1;

    if (l->head == NULL) {
        l->head = newNode;
        return;
    }

    int headSize = l->head->blk->end -
                   l->head->blk->start + 1;

    if (newSize > headSize) {
        newNode->next = l->head;
        l->head = newNode;
        return;
    }

    node_t *current = l->head;

    while (current->next != NULL) {
        int nextSize = current->next->blk->end -
                       current->next->blk->start + 1;

        if (newSize > nextSize)
            break;

        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

// Merge adjacent blocks in an address-sorted list.
void list_coalese_nodes(list_t *l) {
    if (l == NULL || l->head == NULL)
        return;

    node_t *current = l->head;

    while (current != NULL && current->next != NULL) {
        node_t *next = current->next;

        if (current->blk->end + 1 == next->blk->start) {
            current->blk->end = next->blk->end;
            current->blk->pid = 0;

            current->next = next->next;

            free(next->blk);
            free(next);
        }
        else {
            current = current->next;
        }
    }
}

// Remove and return the block at the back of the list.
block_t *list_remove_from_back(list_t *l) {
    if (l == NULL || l->head == NULL)
        return NULL;

    node_t *current = l->head;
    block_t *value;

    // Only one node.
    if (current->next == NULL) {
        value = current->blk;
        l->head = NULL;
        node_free(current);
        return value;
    }

    // Find the last node and its predecessor.
    while (current->next->next != NULL)
        current = current->next;

    node_t *last = current->next;
    value = last->blk;

    current->next = NULL;
    node_free(last);

    return value;
}

// Return the block at the front without removing it.
block_t *list_get_from_front(list_t *l) {
    if (l == NULL || l->head == NULL)
        return NULL;

    return l->head->blk;
}

// Remove and return the block at the front.
block_t *list_remove_from_front(list_t *l) {
    if (l == NULL || l->head == NULL)
        return NULL;

    node_t *current = l->head;
    block_t *value = current->blk;

    l->head = current->next;
    node_free(current);

    return value;
}

// Remove and return the block at a specified index.
block_t *list_remove_at_index(list_t *l, int index) {
    if (l == NULL || l->head == NULL || index < 0)
        return NULL;

    if (index == 0)
        return list_remove_from_front(l);

    node_t *current = l->head;
    int i = 0;

    while (current->next != NULL && i < index - 1) {
        current = current->next;
        i++;
    }

    if (current->next == NULL)
        return NULL;

    node_t *target = current->next;
    block_t *value = target->blk;

    current->next = target->next;
    node_free(target);

    return value;
}

// Compare two blocks.
bool compareBlks(block_t *a, block_t *b) {
    return a->pid == b->pid &&
           a->start == b->start &&
           a->end == b->end;
}

// Check whether a requested size fits in a block.
bool compareSize(int a, block_t *b) {
    return a <= (b->end - b->start + 1);
}

// Compare a PID with a block's PID.
bool comparePid(int a, block_t *b) {
    return a == b->pid;
}

// Check whether a block exists in the list.
bool list_is_in(list_t *l, block_t *value) {
    node_t *current = l->head;

    while (current != NULL) {
        if (compareBlks(value, current->blk))
            return true;

        current = current->next;
    }

    return false;
}

// Return the block at a specified index without removing it.
block_t *list_get_elem_at(list_t *l, int index) {
    if (l == NULL || l->head == NULL || index < 0)
        return NULL;

    node_t *current = l->head;
    int i = 0;

    while (current != NULL) {
        if (i == index)
            return current->blk;

        current = current->next;
        i++;
    }

    return NULL;
}

// Return the index of a specified block.
int list_get_index_of(list_t *l, block_t *value) {
    int i = 0;
    node_t *current = l->head;

    while (current != NULL) {
        if (compareBlks(value, current->blk))
            return i;

        current = current->next;
        i++;
    }

    return -1;
}

// Check whether a block of the requested size or larger exists.
bool list_is_in_by_size(list_t *l, int Size) {
    node_t *current = l->head;

    while (current != NULL) {
        if (compareSize(Size, current->blk))
            return true;

        current = current->next;
    }

    return false;
}

// Check whether a PID exists in the list.
bool list_is_in_by_pid(list_t *l, int pid) {
    node_t *current = l->head;

    while (current != NULL) {
        if (comparePid(pid, current->blk))
            return true;

        current = current->next;
    }

    return false;
}

// Return the index of the first block large enough for the requested size.
int list_get_index_of_by_Size(list_t *l, int Size) {
    int i = 0;
    node_t *current = l->head;

    while (current != NULL) {
        if (compareSize(Size, current->blk))
            return i;

        current = current->next;
        i++;
    }

    return -1;
}

// Return the index of the block belonging to a PID.
int list_get_index_of_by_Pid(list_t *l, int pid) {
    int i = 0;
    node_t *current = l->head;

    while (current != NULL) {
        if (comparePid(pid, current->blk))
            return i;

        current = current->next;
        i++;
    }

    return -1;
}
