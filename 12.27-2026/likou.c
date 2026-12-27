static long long dfs(struct TreeNode* node, long long* best) {
    if (node == NULL) return 0;

    long long left = dfs(node->left, best);
    if (left < 0) left = 0;          /* 负贡献不走 */

    long long right = dfs(node->right, best);
    if (right < 0) right = 0;

    /* 以当前结点为最高点的路径 */
    long long through = (long long)node->val + left + right;
    if (through > *best) *best = through;

    /* 返回给父结点：只能选一条分支 */
    return (long long)node->val + (left > right ? left : right);
}

int maxPathSum(struct TreeNode* root) {
    long long best = -(1LL << 60);
    dfs(root, &best);
    return (int)best;
}