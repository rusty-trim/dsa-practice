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

ListNode *reverse_list(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
        return head;

    ListNode *prev = nullptr,
             *curr = head,
             *next = curr->next;
    
    while (next != nullptr)
    {
        curr->next = prev;
        prev = curr;
        curr = next;
        next = next->next;
    }

    curr->next = prev;

    return curr;
}

void test_case(ListNode *head)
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

    head = reverse_list(head);

    cout << "=====OUTPUT=====\n";
    cout << "head: [";

    temp = head;
    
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
        ListNode *head = new ListNode(vals[0]);
        ListNode *temp = head;

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;
        }

        test_case(head);
    }

    {
        vector<int> vals = {1, 2};
        ListNode *head = new ListNode(vals[0]);
        ListNode *temp = head;

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;
        }

        test_case(head);
    }

    {
        vector<int> vals = {0};
        ListNode *head = new ListNode(vals[0]);
        ListNode *temp = head;

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;
        }

        test_case(head);
    }

    return 0;
}