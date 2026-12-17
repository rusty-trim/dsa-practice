#include <iostream>

template<typename T>
class List
{
private:
    struct Node
    {
        T m_value;
        Node *m_next = nullptr,
             *m_prev = nullptr;
    };

    Node *m_head,
         *m_tail;
    size_t m_size;

public:
    List()
    {
        m_head = m_tail = nullptr;
        m_size = 0;
    }
    List(const List<T>&) = delete;
    ~List()
    {
        Node *temp_node = m_head;
        
        while(temp_node != nullptr)
        {
            m_head = m_head->m_next;
            delete temp_node;
            temp_node = m_head;
        }
    }

    List operator=(const List<T>&) = delete;

    void push_front(const T &item)
    {
        if (m_head == nullptr)
        {
            m_head = m_tail = new Node();
            m_head->m_value = item;
            m_head->m_prev = m_head->m_next = nullptr;
        }
        else
        {
            Node *temp_node = new Node();
            temp_node->m_value = item;
            temp_node->m_prev = nullptr;
            temp_node->m_next = m_head;

            m_head->m_prev = temp_node;

            m_head = temp_node;
        }

        m_size++;
    }

    void pop_front()
    {
        if (m_head == nullptr)
        {
            throw std::out_of_range("ERROR: Cannot pop from an empty doubly linked list.");
        }

        // if (m_head == m_tail)
        // {
        //     delete m_head;
        //     m_head = m_tail = nullptr;
        // }
        // else
        // {
        //     Node *temp = m_head;
        //     m_head = m_head->m_next;
        //     delete temp;
        // }

        Node *temp = m_head;
        m_head = m_head->m_next;
        delete temp;

        m_size--;
    }

    void push_back(const T &item)
    {
        if (m_head == nullptr)
        {
            m_head = m_tail = new Node();
            m_head->m_value = item;
            m_head->m_prev = m_head->m_next = nullptr;
        }
        else
        {
            Node *temp_node = new Node();
            temp_node->m_value = item;
            temp_node->m_prev = m_tail;
            temp_node->m_next = nullptr;

            m_tail->m_next = temp_node;

            m_tail = temp_node;
        }

        m_size++;
    }

    void pop_back()
    {
        if (m_head == nullptr)
        {
            throw std::out_of_range("ERROR: Cannot pop from an empty doubly linked list.");
        }
        
        Node *temp_node = m_tail;
        m_tail = m_tail->m_prev;
        m_tail->m_next = nullptr;

        delete temp_node;

        m_size--;
    }

    void insert(const size_t index, const T &item)
    {
        if (index > m_size)
        {
            throw std::out_of_range("ERROR: Cannot insert past the size of the doubly linked list.");
        }
        else if (index == 0)
        {
            push_front(item);
        }
        else if (index == m_size)
        {
            push_back(item);
        }
        else
        {
            Node *temp_node = m_head;

            for (size_t i = 0; i < index; i++)
            {
                temp_node = temp_node->m_next;
            }

            Node *prev_node = temp_node->m_prev,
                 *curr_node = temp_node;

            temp_node = new Node();
            temp_node->m_value = item;
            temp_node->m_prev = prev_node;
            temp_node->m_next = curr_node;

            prev_node->m_next = temp_node;
            curr_node->m_prev = temp_node;

            m_size++;
        }
    }

    void remove(const T &item)
    {
        if (m_head == nullptr)
        {
            throw std::out_of_range("ERROR: Cannot remove items from an empty doubly linked list.");
        }

        if (m_head->m_value == item)
        {
            pop_front();
            return;
        }
        else if (m_tail->m_value == item)
        {
            pop_back();
            return;
        }

        Node *curr_node = m_head;

        while (curr_node != nullptr)
        {
            if (curr_node->m_value == item)
            {
                Node *prev_node = curr_node->m_prev,
                     *next_node = curr_node->m_next;

                prev_node->m_next = next_node;
                next_node->m_prev = prev_node;

                delete curr_node;

                return;
            }

            curr_node = curr_node->m_next;
        }
    }

    // void reverse()
    // {
    //     Node *start = m_head,
    //          *end = m_tail;

    //     for (size_t i = 0; i < m_size / 2; i++)
    //     {
    //         Node *old_end_prev = end->m_prev,
    //              *old_end_next = end->m_next;

    //         end->m_prev = start->m_next;
    //         end->m_next = start->m_prev;

    //         start->m_prev = old_end_next;
    //         start->m_next = old_end_prev;

    //         end = end->m_prev;
    //         start = start->m_next;
    //     }

    //     Node *temp_node = m_head;
    //     m_head = m_tail;
    //     m_tail = temp_node;
    // }

    void reverse()
    {
        if (m_head == nullptr || m_head->m_next == nullptr)
            return;

        Node *curr_node = m_head,
             *new_head = nullptr;

        while (curr_node != nullptr)
        {
            Node *temp_node = curr_node->m_prev;
            curr_node->m_prev = curr_node->m_next;
            curr_node->m_next = temp_node;

            new_head = curr_node;
            curr_node = curr_node->m_prev;
        }

        m_tail = m_head;
        m_head = new_head;
    }

    void print() const
    {
        Node *temp_node = m_head;

        while(temp_node != nullptr)
        {
            std::cout << temp_node->m_value << std::endl;
            temp_node = temp_node->m_next;
        }
    }
};

int main()
{
    List<int> list;
    list.push_front(5);
    list.push_front(10);
    list.push_front(15);
    
    list.push_back(5);
    list.push_back(10);
    list.push_back(15);

    list.pop_front();
    list.pop_back();

    list.insert(0, 100);

    list.reverse();

    list.print();
    return 0;
}