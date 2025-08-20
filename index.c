#include <stdio.h>
#include "ht.h"

int main(void) {
    ht* hash_table = ht_create();
    int arr[] = {1, 2, 3, 4};
    int numSizes = 4;
    const char* key = "hello";
    char* value = "world";

    ht_set(hash_table, key, (void*)value);
    ht_set(hash_table, key, (void*)value);

    ht_display(hash_table);
    ht_destroy(hash_table);
    return 0;
}