#include <vector>
#include <iostream>

using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

ListNode *remove_nth_from_end(ListNode *head, int n)
{
    if (head->next == nullptr)
    {
        delete head;
        return nullptr;
    }

    ListNode *dummy = new ListNode();
    dummy->next = head;

    ListNode *L = dummy,
             *R = dummy;

    for (int i = 0; i < n; i++)
    {
        R = R->next;
    }

    while (R->next != nullptr)
    {
        L = L->next;
        R = R->next;
    }

    ListNode *temp = L->next;
    L->next = L->next->next;

    delete temp;

    return dummy->next;
}

void test_case(ListNode *head, int n)
{
    cout << "=====INPUT=====\n";
    cout << "head: [";

    ListNode *temp = head;

    while (temp != nullptr)
    {
        cout << temp->val << (temp->next == nullptr ? "" : ", ");
        temp = temp->next;
    }

    cout << "]\n";
    cout << "n: " << n << endl;

    temp = remove_nth_from_end(head, n);
    cout << "=====OUTPUT=====\n";
    cout << "[";

    while (temp != nullptr)
    {
        cout << temp->val << (temp->next == nullptr ? "" : ", ");
        temp = temp->next;
    }

    cout << "]\n";
}

int main()
{
    {
        vector<int> vals = {1, 2, 3, 4, 5};
        int n = 2;
        ListNode *head = new ListNode(vals[0]);
        ListNode *temp = head;

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;
        }

        test_case(head, n);
    }

    {
        vector<int> vals = {1, 2, 3, 4, 5};
        int n = 2;
        ListNode *head = new ListNode(vals[0]);
        ListNode *temp = head;

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;
        }

        test_case(head, n);
    }

    {
        vector<int> vals = {1, 2};
        int n = 2;
        ListNode *head = new ListNode(vals[0]);
        ListNode *temp = head;

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;
        }

        test_case(head, n);
    }

    return 0;
}