struct ListNode* reverseKGroup(struct ListNode* head, int k) {
    struct ListNode dummy;
    dummy.next = head;
    struct ListNode* groupPrev = &dummy;

    while (1) {
        /* 找到这一组的第 k 个结点 */
        struct ListNode* kth = groupPrev;
        for (int i = 0; i < k && kth != NULL; i++) {
            kth = kth->next;
        }

        /* 不足 k 个，结束 */
        if (kth == NULL) break;

        struct ListNode* groupNext = kth->next;

        /* 翻转 [groupPrev->next, kth] 这一段 */
        struct ListNode* prev = groupNext;
        struct ListNode* cur = groupPrev->next;
        while (cur != groupNext) {
            struct ListNode* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }

        /* 连接：groupPrev 接新头，原组头变成新尾 */
        struct ListNode* oldFirst = groupPrev->next;
        groupPrev->next = kth;    /* kth 是新头 */
        groupPrev = oldFirst;     /* 原第一个结点成为新尾 */
    }

    return dummy.next;
}