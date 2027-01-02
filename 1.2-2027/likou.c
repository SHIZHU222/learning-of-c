#include <stdlib.h>

int findCircleNum(int** isConnected, int isConnectedSize, int* isConnectedColSize) {
    int n = isConnectedSize;

    char* vis = (char*)calloc(n, sizeof(char));
    int* st = (int*)malloc(sizeof(int) * n);

    int provinces = 0;

    for (int i = 0; i < n; i++) {
        if (vis[i]) continue;

        provinces++;

        int top = 0;
        st[top++] = i;
        vis[i] = 1;

        while (top > 0) {
            int u = st[--top];

            for (int v = 0; v < n; v++) {
                if (isConnected[u][v] && !vis[v]) {
                    vis[v] = 1;
                    st[top++] = v;
                }
            }
        }
    }

    free(vis);
    free(st);
    return provinces;
}