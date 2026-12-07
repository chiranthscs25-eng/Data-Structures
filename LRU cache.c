#include <stdio.h>
#include <stdlib.h>


typedef struct Node {
    int key;
    int val;
    struct Node* prev;
    struct Node* next;
    struct Node* hash_next;
} Node;

typedef struct {
    int capacity;
    int size;
    int bucket_count;
    Node** buckets;
    Node* head;
    Node* tail;
} LRUCache;


static int hashKey(int key, int bucket_count) {
    int h = key % bucket_count;
    return h < 0 ? h + bucket_count : h;
}


static Node* createNode(int key, int val) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->key = key;
    node->val = val;
    node->prev = NULL;
    node->next = NULL;
    node->hash_next = NULL;
    return node;
}


static void removeNode(Node* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}


static void addToFront(LRUCache* obj, Node* node) {
    node->prev = obj->head;
    node->next = obj->head->next;
    obj->head->next->prev = node;
    obj->head->next = node;
}


static Node* hashGet(LRUCache* obj, int key) {
    int idx = hashKey(key, obj->bucket_count);
    Node* curr = obj->buckets[idx];
    while (curr != NULL) {
        if (curr->key == key) {
            return curr;
        }
        curr = curr->hash_next;
    }
    return NULL;
}


static void hashPut(LRUCache* obj, Node* node) {
    int idx = hashKey(node->key, obj->bucket_count);
    node->hash_next = obj->buckets[idx];
    obj->buckets[idx] = node;
}


static void hashDelete(LRUCache* obj, int key) {
    int idx = hashKey(key, obj->bucket_count);
    Node* curr = obj->buckets[idx];
    Node* prev = NULL;

    while (curr != NULL) {
        if (curr->key == key) {
            if (prev == NULL) {
                obj->buckets[idx] = curr->hash_next;
            } else {
                prev->hash_next = curr->hash_next;
            }
            return;
        }
        prev = curr;
        curr = curr->hash_next;
    }
}



LRUCache* lRUCacheCreate(int capacity) {
    LRUCache* obj = (LRUCache*)malloc(sizeof(LRUCache));
    obj->capacity = capacity;
    obj->size = 0;


    obj->bucket_count = capacity * 2 + 1;
    obj->buckets = (Node**)calloc(obj->bucket_count, sizeof(Node*));


    obj->head = createNode(0, 0);
    obj->tail = createNode(0, 0);
    obj->head->next = obj->tail;
    obj->tail->prev = obj->head;

    return obj;
}

int lRUCacheGet(LRUCache* obj, int key) {
    Node* node = hashGet(obj, key);
    if (node == NULL) {
        return -1;
    }


    removeNode(node);
    addToFront(obj, node);
    return node->val;
}

void lRUCachePut(LRUCache* obj, int key, int value) {
    Node* node = hashGet(obj, key);

    if (node != NULL) {

        node->val = value;
        removeNode(node);
        addToFront(obj, node);
    } else {

        Node* newNode = createNode(key, value);
        hashPut(obj, newNode);
        addToFront(obj, newNode);
        obj->size++;

d
        if (obj->size > obj->capacity) {
            Node* lru = obj->tail->prev;
            removeNode(lru);
            hashDelete(obj, lru->key);
            free(lru);
            obj->size--;
        }
    }
}

void lRUCacheFree(LRUCache* obj) {
    Node* curr = obj->head;
    while (curr != NULL) {
        Node* next = curr->next;
        free(curr);
        curr = next;
    }
    free(obj->buckets);
    free(obj);
}


// ==========================================
// 4. EXAMPLE DRIVER (main)
// ==========================================
int main() {
    LRUCache* cache = lRUCacheCreate(2);

    lRUCachePut(cache, 1, 10);
    lRUCachePut(cache, 2, 20);
    printf("get(1): %d\n", lRUCacheGet(cache, 1)); // Returns 10 (key 1 becomes most recent)

    lRUCachePut(cache, 3, 30);                    // Evicts key 2 (least recently used)
    printf("get(2): %d\n", lRUCacheGet(cache, 2)); // Returns -1 (not found)

    lRUCachePut(cache, 4, 40);                    // Evicts key 1
    printf("get(1): %d\n", lRUCacheGet(cache, 1)); // Returns -1 (not found)
    printf("get(3): %d\n", lRUCacheGet(cache, 3)); // Returns 30
    printf("get(4): %d\n", lRUCacheGet(cache, 4)); // Returns 40

    lRUCacheFree(cache);
    return 0;
}
