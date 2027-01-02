//P5318
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int u, v;
} Edge;

static int cmpEdge(const void* a, const void* b) {
    const Edge* x = (const Edge*)a;
    const Edge* y = (const Edge*)b;
    if (x->u != y->u) return x->u < y->u ? -1 : 1;
    if (x->v != y->v) return x->v < y->v ? -1 : 1;
    return 0;
}

/* ---------- 快速输入 ---------- */
static char inbuf[1 << 16];
static int inpos = 0, inlen = 0;

static int readChar(void) {
    if (inpos >= inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen == 0) return EOF;
    }
    return inbuf[inpos++];
}

static int readInt(void) {
    int c = readChar();
    while (c != EOF && (c < '0' || c > '9')) c = readChar();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

/* ---------- 快速输出 ---------- */
static char outbuf[1 << 16];
static int outpos = 0;

static void flushOut(void) {
    if (outpos > 0) {
        fwrite(outbuf, 1, outpos, stdout);
        outpos = 0;
    }
}

static void putChar(char c) {
    if (outpos == (int)sizeof(outbuf)) flushOut();
    outbuf[outpos++] = c;
}

static void putInt(int x) {
    if (x == 0) {
        putChar('0');
        return;
    }
    char t[12];
    int n = 0;
    while (x > 0) {
        t[n++] = (char)('0' + x % 10);
        x /= 10;
    }
    while (n > 0) putChar(t[--n]);
}

int main(void) {
    int n = readInt();
    int m = readInt();

    /* 1. 读边并排序 */
    Edge* edges = (Edge*)malloc(sizeof(Edge) * (m > 0 ? m : 1));
    for (int i = 0; i < m; i++) {
        edges[i].u = readInt();
        edges[i].v = readInt();
    }
    qsort(edges, m, sizeof(Edge), cmpEdge);

    /* 2. 建 CSR 邻接表 */
    int* cnt = (int*)calloc(n + 2, sizeof(int));
    for (int i = 0; i < m; i++) cnt[edges[i].u]++;

    int* start = (int*)malloc(sizeof(int) * (n + 2));
    start[1] = 0;
    for (int u = 1; u <= n; u++) {
        start[u + 1] = start[u] + cnt[u];
    }

    int* pos = (int*)malloc(sizeof(int) * (n + 1));
    for (int u = 1; u <= n; u++) pos[u] = start[u];

    int* adj = (int*)malloc(sizeof(int) * (m > 0 ? m : 1));
    for (int i = 0; i < m; i++) {
        int u = edges[i].u;
        adj[pos[u]++] = edges[i].v;
    }

    free(edges);
    free(cnt);
    free(pos);

    unsigned char* vis = (unsigned char*)calloc(n + 1, 1);

    /* 3. 迭代 DFS：出栈时标记访问，邻居倒序入栈 */
    int* st = (int*)malloc(sizeof(int) * (m + 2));
    int top = 0;
    st[top++] = 1;

    while (top > 0) {
        int u = st[--top];
        if (vis[u]) continue;
        vis[u] = 1;

        putInt(u);
        putChar(' ');

        for (int k = start[u + 1] - 1; k >= start[u]; k--) {
            int v = adj[k];
            if (!vis[v]) st[top++] = v;
        }
    }
    putChar('\n');

    /* 4. BFS */
    memset(vis, 0, (size_t)n + 1);
    int* q = (int*)malloc(sizeof(int) * (n + 1));
    int qh = 0, qt = 0;
    vis[1] = 1;
    q[qt++] = 1;

    while (qh < qt) {
        int u = q[qh++];

        putInt(u);
        putChar(' ');

        for (int k = start[u]; k < start[u + 1]; k++) {
            int v = adj[k];
            if (!vis[v]) {
                vis[v] = 1;
                q[qt++] = v;
            }
        }
    }
    putChar('\n');

    flushOut();

    free(st);
    free(q);
    free(vis);
    free(adj);
    free(start);
    return 0;
}