#include <vector>
#include <iostream>
#include <math.h>

using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// ListNode *middle_node(ListNode *head)
// {
//     ListNode *temp = head;
//     size_t size = (temp == nullptr ? 0 : 1);

//     if (size == 0 || temp->next == nullptr)
//         return head;

//     while (temp->next != nullptr)
//     {
//         temp = temp->next;
//         size++;
//     }

//     temp = head;

//     for(size_t i = 0; i < size / 2; i++)
//     {
//         temp = temp->next;
//     }

//     return temp;
// }

ListNode *middle_node(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    ListNode *L = head,
             *R = head;
    
    while (R != nullptr && R->next != nullptr)
    {
        L = L->next;
        R = R->next->next;
    }

    return L;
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
    cout << "=====OUTPUT=====\n";
    
    head = middle_node(head);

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
        vector<int> vals = {1,2,3,4,5};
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
        vector<int> vals = {1,2,3,4,5,6};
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