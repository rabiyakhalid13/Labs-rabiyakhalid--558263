#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

struct Compare {
    bool operator()(ListNode* a, ListNode* b) {
        return a->val > b->val;
    }
};

ListNode* mergeKLists(vector<ListNode*>& lists) {
    priority_queue<ListNode*, vector<ListNode*>, Compare> pq;

    for (ListNode* head : lists)
        if (head != nullptr)
            pq.push(head);

    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (!pq.empty()) {
        ListNode* smallest = pq.top();
        pq.pop();

        tail->next = smallest;
        tail = smallest;

        if (smallest->next != nullptr)
            pq.push(smallest->next);
    }

    return dummy.next;
}

ListNode* makeList(vector<int> v) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : v) {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    return dummy.next;
}

void printList(ListNode* head) {
    for (ListNode* p = head; p != nullptr; p = p->next)
        cout << p->val << " ";
    cout << endl;
}

int main() {
    vector<ListNode*> lists;
    lists.push_back(makeList({1, 4, 5}));
    lists.push_back(makeList({1, 3, 4}));
    lists.push_back(makeList({2, 6}));

    ListNode* result = mergeKLists(lists);
    printList(result);

    return 0;
}