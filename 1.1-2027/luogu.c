//P3879
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXM 10005
#define HB 32768                     /* 询问词哈希表桶数，2 的幂 */
#define BW 16                        /* 1000 篇短文需要 16 个 64 位 */
#define MAXBUF (1 << 24)             /* 16MB，足够存下全部输入 */

static char buf[MAXBUF];

static char qwords[MAXM][25];        /* 去重后的询问单词 */
static int wordLen[MAXM];
static int qid[MAXM];                /* 第 k 个询问对应的唯一词编号 */
static int hnext[MAXM];
static int bucket[HB];

static unsigned long long bits[MAXM][BW];   /* 每个询问词出现在哪些短文中 */

/* 快速输出 */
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

/* FNV-1a 字符串哈希 */
static unsigned int hashCode(const char* s, int len) {
    unsigned int h = 2166136261u;
    for (int i = 0; i < len; i++) {
        h ^= (unsigned char)s[i];
        h *= 16777619u;
    }
    return h;
}

/* 从 *pp 读取一个整数 */
static int readInt(const char** pp) {
    const char* p = *pp;
    while (*p && (*p < '0' || *p > '9')) p++;
    int x = 0;
    while (*p >= '0' && *p <= '9') {
        x = x * 10 + (*p - '0');
        p++;
    }
    *pp = p;
    return x;
}

/* 读取一个单词，返回长度，*start 指向单词首字符 */
static int nextToken(const char** pp, const char** start) {
    const char* p = *pp;
    while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t') p++;
    if (*p == '\0') {
        *start = p;
        *pp = p;
        return 0;
    }
    const char* s = p;
    while (*p && *p != ' ' && *p != '\n' && *p != '\r' && *p != '\t') p++;
    *start = s;
    *pp = p;
    return (int)(p - s);
}

int main(void) {
    /* 读入全部输入 */
    size_t total = 0;
    while (total < MAXBUF - 1) {
        size_t r = fread(buf + total, 1, MAXBUF - 1 - total, stdin);
        if (r == 0) break;
        total += r;
    }
    buf[total] = '\0';

    memset(bucket, -1, sizeof(bucket));

    /* ---------- 第一遍：跳过短文，读取询问 ---------- */
    const char* p = buf;
    int n = readInt(&p);

    for (int i = 0; i < n; i++) {
        int L = readInt(&p);
        const char* s;
        for (int j = 0; j < L; j++) nextToken(&p, &s);
    }

    int m = readInt(&p);
    int ucnt = 0;

    for (int k = 0; k < m; k++) {
        const char* s;
        int len = nextToken(&p, &s);

        unsigned int h = hashCode(s, len);
        int idx = (int)(h & (HB - 1));

        int u = bucket[idx];
        while (u != -1) {
            if (wordLen[u] == len && memcmp(qwords[u], s, len) == 0) break;
            u = hnext[u];
        }

        if (u == -1) {
            u = ucnt++;
            memcpy(qwords[u], s, len);
            qwords[u][len] = '\0';
            wordLen[u] = len;
            hnext[u] = bucket[idx];
            bucket[idx] = u;
        }
        qid[k] = u;
    }

    /* ---------- 第二遍：扫描短文，标记出现位置 ---------- */
    p = buf;
    readInt(&p);   /* 重新读 N */

    for (int i = 1; i <= n; i++) {
        int L = readInt(&p);
        for (int j = 0; j < L; j++) {
            const char* s;
            int len = nextToken(&p, &s);

            unsigned int h = hashCode(s, len);
            int idx = (int)(h & (HB - 1));

            for (int u = bucket[idx]; u != -1; u = hnext[u]) {
                if (wordLen[u] == len && memcmp(qwords[u], s, len) == 0) {
                    int bit = i - 1;
                    bits[u][bit >> 6] |= 1ULL << (bit & 63);
                    break;
                }
            }
        }
    }

    /* ---------- 输出 ---------- */
    for (int k = 0; k < m; k++) {
        int u = qid[k];
        int first = 1;

        for (int i = 1; i <= n; i++) {
            int bit = i - 1;
            if ((bits[u][bit >> 6] >> (bit & 63)) & 1ULL) {
                if (!first) putChar(' ');
                first = 0;
                putInt(i);
            }
        }
        putChar('\n');
    }

    flushOut();
    return 0;
}