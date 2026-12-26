//P5266
#include <stdio.h>
#include <string.h>

#define HASH_SIZE 262144          /* 2^18 个桶 */
#define MAXNODE 100005            /* 最多 Q 次插入 */

typedef struct {
    char name[25];
    int score;
    int next;                     /* 同一桶中下一个结点的下标，-1 表示结束 */
} Node;

Node nodes[MAXNODE];
int bucket[HASH_SIZE];
int nodeCnt = 0;                  /* 已分配的结点数 */
int studentCnt = 0;               /* 当前学生数量 */

unsigned int hashStr(const char* s) {
    unsigned int h = 0;
    while (*s) {
        h = h * 131u + (unsigned char)(*s);
        s++;
    }
    return h & (HASH_SIZE - 1);
}

/* 查找结点；prevOut 非空时返回前驱下标（用于删除） */
int findNode(const char* name, int* prevOut) {
    unsigned int h = hashStr(name);
    int cur = bucket[h];
    int prev = -1;

    while (cur != -1) {
        if (strcmp(nodes[cur].name, name) == 0) {
            if (prevOut) *prevOut = prev;
            return cur;
        }
        prev = cur;
        cur = nodes[cur].next;
    }
    return -1;
}

int main(void) {
    memset(bucket, -1, sizeof(bucket));

    int q;
    scanf("%d", &q);

    char name[25];
    int score;

    while (q--) {
        int op;
        scanf("%d", &op);

        if (op == 1) {
            scanf("%s %d", name, &score);
            int idx = findNode(name, NULL);

            if (idx != -1) {
                nodes[idx].score = score;      /* 修改 */
            }
            else {
                int id = nodeCnt++;
                strcpy(nodes[id].name, name);
                nodes[id].score = score;

                unsigned int h = hashStr(name);
                nodes[id].next = bucket[h];    /* 头插 */
                bucket[h] = id;
                studentCnt++;
            }
            puts("OK");

        }
        else if (op == 2) {
            scanf("%s", name);
            int idx = findNode(name, NULL);
            if (idx == -1) puts("Not found");
            else printf("%d\n", nodes[idx].score);

        }
        else if (op == 3) {
            scanf("%s", name);
            int prev;
            int idx = findNode(name, &prev);

            if (idx == -1) {
                puts("Not found");
            }
            else {
                unsigned int h = hashStr(name);
                if (prev == -1) bucket[h] = nodes[idx].next;
                else nodes[prev].next = nodes[idx].next;
                studentCnt--;
                puts("Deleted successfully");
            }

        }
        else {
            printf("%d\n", studentCnt);
        }
    }

    return 0;
}