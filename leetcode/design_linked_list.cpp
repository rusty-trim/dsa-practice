#include <iostream>

using namespace std;

class MyLinkedList
{
    private:
        struct Node
        {
            int val;
            Node *prev;
            Node *next;

            Node(int x, Node *prev, Node *next) : val(x), prev(prev), next(next) {}
        };
        
        Node *head,
             *tail;
        int size;

    public:
        MyLinkedList()
        {
            head = tail = nullptr;
            size = 0;
        }

        int get(int index)
        {
            if(index >= size)
            {
                return -1;
            }

            Node *temp = nullptr;

            if (index < size / 2)
            {
                temp = head;
                for (int i = 0; i < index; i++)
                {
                    temp = temp->next;
                }
            }
            else
            {
                temp = tail;
                for (int i = size - 1; i > index; i--)
                {
                    temp = temp->prev;
                }
            }

            return temp->val;
        }

        void add_at_head(int val)
        {
            if (head == nullptr)
            {
                head = tail = new Node(val, nullptr, nullptr);
            }
            else
            {
                Node *temp = new Node(val, nullptr, head);
                head->prev = temp;
                head = temp;
            }

            size++;
        }

        void add_at_tail(int val)
        {
            if (head == nullptr)
            {
                head = tail = new Node(val, nullptr, nullptr);
            }
            else
            {
                Node *temp = new Node(val, tail, nullptr);
                tail->next = temp;
                tail = temp;
            }
            size++;
        }

        void add_at_index(int index, int val)
        {
            if (index > size)
            {
                return;
            }

            if (index == 0)
            {
                add_at_head(val);
            }
            else if (index == size)
            {
                add_at_tail(val);
            }
            else
            {
                Node *prev = nullptr,
                     *curr = nullptr;

                if (index < size / 2)
                {
                    prev = nullptr,
                    curr = head;
                    
                    for (int i = 0; i < index; i++)
                    {
                        prev = curr;
                        curr = curr->next;
                    }

                    Node *temp = new Node(val, prev, curr);
                    prev->next = temp;
                    curr->prev = temp;
                }
                else
                {
                    prev = nullptr,
                    curr = tail;

                    for (int i = size - 1; i >= index; i--)
                    {
                        prev = curr;
                        curr = curr->prev;
                    }

                    Node *temp = new Node(val, curr, prev);
                    curr->next = temp;
                    prev->prev = temp;
                }

                size++;
            }
        }

        void delete_at_index(int index)
        {
            if (index >= size)
            {
                return;
            }

            if (index == 0)
            {
                Node *temp = head;
                head = temp->next;
                delete temp;
                
                if (head != nullptr)
                {
                    head->prev = nullptr;
                }
            }
            else if (index == size - 1)
            {
                tail = tail->prev;
                delete tail->next;
                tail->next = nullptr;
            }
            else
            {
                Node *prev = nullptr,
                     *curr = nullptr;

                if (index < size / 2)
                {
                    prev = nullptr,
                    curr = head;

                    for (int i = 0; i < index; i++)
                    {
                        prev = curr;
                        curr = curr->next;
                    }

                    prev->next = curr->next;
                    curr->next->prev = prev;
                    delete curr;
                }
                else
                {
                    prev = nullptr,
                    curr = tail;

                    for (int i = size - 1; i > index; i--)
                    {
                        prev = curr;
                        curr = curr->prev;                    
                    }

                    prev->prev = curr->prev;
                    curr->prev->next = prev;
                    delete curr;
                }
            }

            size--;
        }

        void print()
        {
            Node *temp = head;

            cout << "[";
            
            while (temp != nullptr)
            {
                cout << temp->val << (temp->next == nullptr ? "" : ", ");
                temp = temp->next;
            }
            cout << "]\n";
            
            temp = tail;

            cout << "[";
            
            while (temp != nullptr)
            {
                cout << temp->val << (temp->prev == nullptr ? "" : ", ");
                temp = temp->prev;
            }

            cout << "]\n";
        }
};

int main()
{
    MyLinkedList *my_linked_list = new MyLinkedList();
    my_linked_list->add_at_head(1);
    my_linked_list->delete_at_index(0);
    my_linked_list->add_at_tail(2);
    my_linked_list->get(0);

    my_linked_list->print();

    delete my_linked_list;

    return 0;
}