struct ListNode* mergeTwo(struct ListNode* a, struct ListNode* b) {
    struct ListNode dummy;
    dummy.next = NULL;
    struct ListNode* tail = &dummy;

    while (a && b) {
        if (a->val <= b->val) {
            tail->next = a;
            a = a->next;
        }
        else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }

    tail->next = a ? a : b;   /* 接上剩余部分 */
    return dummy.next;
}

/* 分治合并 lists[l..r] */
struct ListNode* mergeRange(struct ListNode** lists, int l, int r) {
    if (l > r) return NULL;
    if (l == r) return lists[l];

    int mid = l + (r - l) / 2;
    struct ListNode* left = mergeRange(lists, l, mid);
    struct ListNode* right = mergeRange(lists, mid + 1, r);
    return mergeTwo(left, right);
}

struct ListNode* mergeKLists(struct ListNode** lists, int listsSize) {
    if (listsSize == 0) return NULL;
    return mergeRange(lists, 0, listsSize - 1);
}