typedef struct {
    const char* key;
    void* value;
} ht_node;

typedef struct {
    ht_node* nodes;
    size_t capacity;
    size_t length;
} ht;

ht* ht_create(void); // do not pass any args -> will throw error if u pass any args

void ht_destroy(ht* table);

int ht_set(ht* table, const char* key, void* value);

void* ht_get_value(ht* table, const char* key);

void ht_display(ht* table);