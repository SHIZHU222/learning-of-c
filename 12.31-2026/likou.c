#include <stdlib.h>

typedef struct {
    int* lo, loSize, loCap;   /* 大根堆：较小的一半 */
    int* hi, hiSize, hiCap;   /* 小根堆：较大的一半 */
} MedianFinder;

static void growLo(MedianFinder* o) {
    if (o->loSize < o->loCap) return;
    o->loCap = o->loCap ? o->loCap * 2 : 16;
    o->lo = (int*)realloc(o->lo, sizeof(int) * o->loCap);
}

static void growHi(MedianFinder* o) {
    if (o->hiSize < o->hiCap) return;
    o->hiCap = o->hiCap ? o->hiCap * 2 : 16;
    o->hi = (int*)realloc(o->hi, sizeof(int) * o->hiCap);
}

/* 大根堆插入 */
static void loPush(MedianFinder* o, int x) {
    growLo(o);
    int i = o->loSize++;
    o->lo[i] = x;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (o->lo[p] >= o->lo[i]) break;
        int t = o->lo[p]; o->lo[p] = o->lo[i]; o->lo[i] = t;
        i = p;
    }
}

/* 大根堆弹出堆顶 */
static int loPop(MedianFinder* o) {
    int top = o->lo[0];
    o->lo[0] = o->lo[--o->loSize];
    int i = 0;
    while (1) {
        int l = i * 2 + 1, r = i * 2 + 2, mx = i;
        if (l < o->loSize && o->lo[l] > o->lo[mx]) mx = l;
        if (r < o->loSize && o->lo[r] > o->lo[mx]) mx = r;
        if (mx == i) break;
        int t = o->lo[i]; o->lo[i] = o->lo[mx]; o->lo[mx] = t;
        i = mx;
    }
    return top;
}

/* 小根堆插入 */
static void hiPush(MedianFinder* o, int x) {
    growHi(o);
    int i = o->hiSize++;
    o->hi[i] = x;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (o->hi[p] <= o->hi[i]) break;
        int t = o->hi[p]; o->hi[p] = o->hi[i]; o->hi[i] = t;
        i = p;
    }
}

/* 小根堆弹出堆顶 */
static int hiPop(MedianFinder* o) {
    int top = o->hi[0];
    o->hi[0] = o->hi[--o->hiSize];
    int i = 0;
    while (1) {
        int l = i * 2 + 1, r = i * 2 + 2, mn = i;
        if (l < o->hiSize && o->hi[l] < o->hi[mn]) mn = l;
        if (r < o->hiSize && o->hi[r] < o->hi[mn]) mn = r;
        if (mn == i) break;
        int t = o->hi[i]; o->hi[i] = o->hi[mn]; o->hi[mn] = t;
        i = mn;
    }
    return top;
}

MedianFinder* medianFinderCreate() {
    return (MedianFinder*)calloc(1, sizeof(MedianFinder));
}

void medianFinderAddNum(MedianFinder* obj, int num) {
    if (obj->loSize == 0 || num <= obj->lo[0]) {
        loPush(obj, num);
    }
    else {
        hiPush(obj, num);
    }

    /* 调整平衡 */
    if (obj->loSize > obj->hiSize + 1) {
        hiPush(obj, loPop(obj));
    }
    else if (obj->hiSize > obj->loSize) {
        loPush(obj, hiPop(obj));
    }
}

double medianFinderFindMedian(MedianFinder* obj) {
    if (obj->loSize > obj->hiSize) {
        return (double)obj->lo[0];
    }
    return ((double)obj->lo[0] + (double)obj->hi[0]) / 2.0;
}

void medianFinderFree(MedianFinder* obj) {
    if (obj == NULL) return;
    free(obj->lo);
    free(obj->hi);
    free(obj);
}