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

ListNode *merge_two_lists(ListNode *list1, ListNode *list2)
{
    ListNode *ret_list = new ListNode();
    ListNode *tail = ret_list;

    while (list1 != nullptr && list2 != nullptr)
    {
        if (list1->val <= list2->val)
        {
            tail->next = list1;
            list1 = list1->next;
        }
        else
        {
            tail->next = list2;
            list2 = list2->next;
        }

        tail = tail->next;
    }

    if (list1 != nullptr)
    {
        tail->next = list1;
    }

    if (list2 != nullptr)
    {
        tail->next = list2;
    }

    return ret_list->next;
}

void test_case(ListNode *list1, ListNode *list2)
{
    cout << "=====INPUT======\n";
    cout << "list1: [";

    ListNode *temp = list1;
    
    while (temp != nullptr)
    {
        cout << temp->val << (temp->next == nullptr ? "" : ", ");
        temp = temp->next;
    }

    cout << "]\n";

    cout << "list2: [";
    temp = list2;
    
    while (temp != nullptr)
    {
        cout << temp->val << (temp->next == nullptr ? "" : ", ");
        temp = temp->next;
    }

    cout << "]\n";

    list1 = merge_two_lists(list1, list2);
    cout << "=====OUTPUT=====\n";
    cout << "list1: ["; 
    temp = list1;
    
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
        vector<int> vals = {1, 2, 4};
        
        ListNode *list1 = new ListNode(vals[0]);
        ListNode *temp = list1;

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;
        }

        vals = {1, 3, 4};

        ListNode *list2 = new ListNode(vals[0]);
        temp = list2;

        for (size_t i = 1; i < vals.size(); i++)
        {
            temp->next = new ListNode(vals[i]);
            temp = temp->next;
        }

        test_case(list1, list2);
    }

    {    
        test_case(nullptr, nullptr);
    }

    {    
        test_case(nullptr, new ListNode(0));
    }
    return 0;
}