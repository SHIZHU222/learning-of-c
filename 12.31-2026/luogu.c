//P4305
#include <stdio.h>
#include <string.h>

#define HSIZE (1 << 17)   /* 131072 */

int hkey[HSIZE];
unsigned char hused[HSIZE];

/* ---- 快速输入 ---- */
static int readInt(void) {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    int sign = 1;
    if (c == '-') {
        sign = -1;
        c = getchar();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return (int)(sign * x);
}

/* ---- 快速输出 ---- */
char outbuf[1 << 16];
int outpos = 0;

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
    unsigned int v;
    if (x < 0) {
        putChar('-');
        v = (unsigned int)(-(long long)x);   /* 兼容 INT_MIN */
    }
    else {
        v = (unsigned int)x;
    }
    char tmp[16];
    int len = 0;
    while (v > 0) {
        tmp[len++] = (char)('0' + v % 10);
        v /= 10;
    }
    while (len > 0) putChar(tmp[--len]);
}

/* ---- 整数哈希（乘性混淆） ---- */
static unsigned int hashInt(int x) {
    unsigned int u = (unsigned int)x;
    u += 0x9e3779b9u;
    u = (u ^ (u >> 16)) * 0x85ebca6bu;
    u = (u ^ (u >> 13)) * 0xc2b2ae35u;
    return u ^ (u >> 16);
}

/* 插入并判断是否首次出现：首次返回 1，重复返回 0 */
static int insertIfAbsent(int x) {
    unsigned int idx = hashInt(x) & (HSIZE - 1);

    while (hused[idx]) {
        if (hkey[idx] == x) return 0;
        idx = (idx + 1) & (HSIZE - 1);
    }

    hused[idx] = 1;
    hkey[idx] = x;
    return 1;
}

int main(void) {
    int T = readInt();

    while (T--) {
        memset(hused, 0, sizeof(hused));

        int n = readInt();
        int first = 1;

        for (int i = 0; i < n; i++) {
            int x = readInt();
            if (insertIfAbsent(x)) {
                if (!first) putChar(' ');
                first = 0;
                putInt(x);
            }
        }

        putChar('\n');
    }

    flushOut();
    return 0;
}
