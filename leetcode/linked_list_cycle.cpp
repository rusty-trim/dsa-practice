#include <vector>
#include <iostream>

using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

bool has_cycle(ListNode *head)
{
    ListNode *L = head,
             *R = head;
    
    while (R != nullptr && R->next != nullptr)
    {
        L = L->next;
        R = R->next->next;

        if (L == R)
        {
            return true;
        }
    }

    return false;
}

void test_case(ListNode *head, size_t pos, size_t size)
{
    cout << "=====INPUT=====\n";
    cout << "head: [";
    
    ListNode *temp = head;

    for(size_t i = 0; i < size; i++)
    {
        cout << temp->val << (i == size - 1 ? "" : ", ");
        temp = temp->next;
    }

    cout << "]\n";
    cout << "pos: " << pos << endl;

    bool valid_cycle = has_cycle(head);
    cout << "=====OUTPUT=====\n";
    cout << valid_cycle << endl;
}

int main()
{
    {
        vector<int> vals = {3, 2, 0, -4};
        int pos = 1;

        ListNode *head = new ListNode(vals[0]);
        ListNode *temp = head;
        ListNode *cycle = nullptr;

        if (pos == 0)
        {
            cycle = head;
        }

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;

            if (i == pos)
            {
                cycle = temp;
            }

            if (i == vals.size() - 1)
            {
                temp->next = cycle;
            }
        }

        test_case(head, pos, vals.size());
    }

    {
        vector<int> vals = {1, 2};
        int pos = 0;

        ListNode *head = new ListNode(vals[0]);
        ListNode *temp = head;
        ListNode *cycle = nullptr;

        if (pos == 0)
        {
            cycle = head;
        }

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;

            if (i == pos)
            {
                cycle = temp;
            }

            if (i == vals.size() - 1)
            {
                temp->next = cycle;
            }
        }

        test_case(head, pos, vals.size());
    }
    return 0;
}