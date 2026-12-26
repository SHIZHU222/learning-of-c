#include <stdlib.h>

typedef struct Node {
    int key;
    int value;
    struct Node* prev, * next;   /* LRU 双向链表 */
    struct Node* hnext;         /* 哈希桶链 */
} Node;

typedef struct {
    int capacity;
    int size;
    int hashSize;
    Node** buckets;             /* 哈希桶 */
    Node* pool;                 /* 结点池，容量 capacity */
    int poolUsed;
    Node head, tail;            /* 哨兵头尾：head 侧最近使用，tail 侧最久未使用 */
} LRUCache;

static unsigned hashIndex(LRUCache* obj, int key) {
    unsigned x = (unsigned)key;
    x = (x ^ (x >> 16)) * 0x45d9f3bu;
    x = (x ^ (x >> 16)) * 0x45d9f3bu;
    x = x ^ (x >> 16);
    return x & (unsigned)(obj->hashSize - 1);
}

static Node* hashFind(LRUCache* obj, int key) {
    Node* cur = obj->buckets[hashIndex(obj, key)];
    while (cur) {
        if (cur->key == key) return cur;
        cur = cur->hnext;
    }
    return NULL;
}

static void hashInsert(LRUCache* obj, Node* node) {
    unsigned idx = hashIndex(obj, node->key);
    node->hnext = obj->buckets[idx];
    obj->buckets[idx] = node;
}

static void hashRemove(LRUCache* obj, Node* node) {
    unsigned idx = hashIndex(obj, node->key);
    Node** pp = &obj->buckets[idx];
    while (*pp) {
        if (*pp == node) {
            *pp = node->hnext;
            return;
        }
        pp = &(*pp)->hnext;
    }
}

static void listRemove(LRUCache* obj, Node* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

static void listAddFront(LRUCache* obj, Node* node) {
    node->next = obj->head.next;
    node->prev = &obj->head;
    obj->head.next->prev = node;
    obj->head.next = node;
}

LRUCache* lRUCacheCreate(int capacity) {
    LRUCache* obj = (LRUCache*)malloc(sizeof(LRUCache));
    obj->capacity = capacity;
    obj->size = 0;
    obj->poolUsed = 0;

    int hs = 16;
    while (hs < capacity * 2 + 4) hs <<= 1;
    obj->hashSize = hs;
    obj->buckets = (Node**)calloc(hs, sizeof(Node*));
    obj->pool = (Node*)malloc(sizeof(Node) * capacity);

    obj->head.prev = NULL;
    obj->tail.next = NULL;
    obj->head.next = &obj->tail;
    obj->tail.prev = &obj->head;

    return obj;
}

int lRUCacheGet(LRUCache* obj, int key) {
    Node* node = hashFind(obj, key);
    if (node == NULL) return -1;

    listRemove(obj, node);
    listAddFront(obj, node);   /* 最近使用，移到头部 */
    return node->value;
}

void lRUCachePut(LRUCache* obj, int key, int value) {
    Node* node = hashFind(obj, key);

    if (node != NULL) {
        node->value = value;
        listRemove(obj, node);
        listAddFront(obj, node);   /* 刷新为最近使用 */
        return;
    }

    if (obj->size == obj->capacity) {
        /* 淘汰最久未使用的结点（tail 前面那个） */
        Node* lru = obj->tail.prev;
        listRemove(obj, lru);
        hashRemove(obj, lru);
        obj->size--;
        node = lru;                /* 复用槽位 */
    }
    else {
        node = &obj->pool[obj->poolUsed++];
    }

    node->key = key;
    node->value = value;
    node->hnext = NULL;

    hashInsert(obj, node);
    listAddFront(obj, node);
    obj->size++;
}

void lRUCacheFree(LRUCache* obj) {
    free(obj->buckets);
    free(obj->pool);
    free(obj);
}