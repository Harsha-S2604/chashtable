#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ht.h"

#define INITIAL_CAPACITY 16
#define FNV_OFFSET 14695981039346656037UL
#define FNV_PRIME 99991

static uint64_t hash(const char* key) {
    uint64_t hash = FNV_OFFSET;
    for (const char* p = key; *p; p++) {
        hash ^= (uint64_t)(unsigned char)(*p);
        hash *= FNV_PRIME;
    }

    return hash;
}

ht* ht_create(void) {
    ht* hash_table = (ht*)malloc(sizeof(ht));
    if (hash_table == NULL) {
        printf("Failed to create a table");
        return NULL;
    }

    hash_table -> length = 0;
    hash_table -> capacity = INITIAL_CAPACITY;
    hash_table -> nodes = calloc(hash_table -> capacity, sizeof(ht_node));
    if (hash_table -> nodes == NULL) {
        printf("Failed to create a entries");
        free(hash_table);
        return NULL;
    }

    return hash_table;
}

void ht_destroy(ht* hash_table) {
    for (size_t idx = 0; idx < hash_table -> capacity; idx++) {
        free((void*)hash_table -> nodes[idx].key); // we are using void* because free expects modifiable variable and key is const char*
    }

    free(hash_table -> nodes);
    free(hash_table);
}

void* ht_get_value(ht* hash_table, const char* key) {
    uint64_t hashedKey = hash(key);
    ht_node* nodes = hash_table -> nodes;
    size_t capacity = hash_table -> capacity;
    size_t index = (size_t)(hashedKey & (uint64_t)(capacity - 1));

    while(nodes[index].key != NULL) {
        int matching_string = strcmp(nodes[index].key, key);
        if (matching_string == 0) {
            return nodes[index].value;
        }

        index++; // move to next (linear probing)
        if (index >= capacity) {
            index = 0;
        }
    }

    return NULL;
}

int ht_set(ht* hash_table, const char* key, void* value) {
    uint64_t hashedKey = hash(key);
    size_t capacity = hash_table -> capacity;
    size_t index = (size_t)(hashedKey & (uint64_t)(capacity - 1));

    // Expand hash table to twice its current size. Return true on success, false if out of memory.
    if (hash_table -> length >= hash_table -> capacity) {
        size_t new_capacity = hash_table -> capacity * 2;
        if (new_capacity < hash_table -> capacity) {
            return 0;
        }

        ht_node* new_nodes = calloc(new_capacity, sizeof(ht_node));

        for (size_t idx = 0; idx < new_capacity; idx++) {
            new_nodes[idx].key = hash_table -> nodes[idx].key;
            new_nodes[idx].value = hash_table -> nodes[idx].value;
        }

        free(hash_table -> nodes);

        hash_table -> nodes = new_nodes;
        hash_table -> capacity = new_capacity;
    }

    while (hash_table -> nodes[index].key != NULL) {
        index++;
        if (index >= capacity) {
            index = 0;
        }
    }

    key = strdup(key);
    if (key == NULL) {
        printf("Failed to duplicate the value\n");
        return 0;
    }

    hash_table -> nodes[index].key = (char*)key;
    hash_table -> nodes[index].value = value;
    hash_table -> length++;

    return 1;
}

void ht_display(ht* hash_table) {
    size_t capacity = hash_table -> capacity;
    ht_node* nodes = hash_table -> nodes;
    printf("{\n");
    for (size_t idx = 0; idx < capacity; idx++) {
        const char* key = nodes[idx].key;
        if (key != NULL) {
            printf("    %s: %s,\n", key, nodes[idx].value);
        }
    }
    printf("}\n");
}