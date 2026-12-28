#include <stdlib.h>
#include <stdbool.h>

typedef struct Trie {
    struct Trie* child[26];
    bool isEnd;
} Trie;

Trie* trieCreate() {
    return (Trie*)calloc(1, sizeof(Trie));   /* calloc 自动清零 */
}

void trieInsert(Trie* obj, char* word) {
    Trie* cur = obj;
    for (int i = 0; word[i] != '\0'; i++) {
        int c = word[i] - 'a';
        if (cur->child[c] == NULL) {
            cur->child[c] = trieCreate();
        }
        cur = cur->child[c];
    }
    cur->isEnd = true;
}

bool trieSearch(Trie* obj, char* word) {
    Trie* cur = obj;
    for (int i = 0; word[i] != '\0'; i++) {
        int c = word[i] - 'a';
        if (cur->child[c] == NULL) return false;
        cur = cur->child[c];
    }
    return cur->isEnd;
}

bool trieStartsWith(Trie* obj, char* prefix) {
    Trie* cur = obj;
    for (int i = 0; prefix[i] != '\0'; i++) {
        int c = prefix[i] - 'a';
        if (cur->child[c] == NULL) return false;
        cur = cur->child[c];
    }
    return true;
}

void trieFree(Trie* obj) {
    if (obj == NULL) return;
    for (int i = 0; i < 26; i++) {
        if (obj->child[i] != NULL) {
            trieFree(obj->child[i]);
        }
    }
    free(obj);
}