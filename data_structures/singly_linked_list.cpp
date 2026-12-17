#include <iostream>

template <typename T>
class List
{
private:
    struct Node
    {
        T m_value;
        Node *m_next = nullptr;
    };
    Node *m_head,
         *m_tail;
    size_t m_size;

public:
    List()
    {
        m_head = m_tail = nullptr;
        m_size = 0;
    };
    List(const List<T>&) = delete;
    ~List()
    {
        while (m_head != nullptr)
        {
            Node *temp_node = m_head->m_next;
            delete m_head;
            m_head = temp_node;
        }
    }

    List operator=(const List<T>&) = delete;

    void push_front(const T &item)
    {
        if (m_head == nullptr)
        {
            m_head = new Node();
            m_head->m_value = item;
            m_tail = m_head;
        }
        else
        {
            Node *temp_node = new Node();
            temp_node->m_value = item;
            temp_node->m_next = m_head;
            m_head = temp_node;
        }

        m_size++;
    }

    void pop_front()
    {
        Node *temp_node = m_head;

        if (m_head == nullptr)
        {
            throw std::out_of_range("ERROR: Cannot pop front on an empty linked list.");
        }

        if (m_head == m_tail)
        {
            delete m_head;
            m_head = m_tail = nullptr;
        }
        else
        {
            temp_node = temp_node->m_next;
            delete m_head;
            m_head = temp_node;
        }

        m_size--;
    }

    void push_back(const T &item)
    {
        if (m_head == nullptr)
        {
            m_head = new Node();
            m_head->m_value = item;
            m_tail = m_head;
        }
        else
        {
            Node *temp_node = new Node();
            temp_node->m_next = nullptr;
            temp_node->m_value = item;

            m_tail->m_next = temp_node;
            m_tail = m_tail->m_next;
        }

        m_size++;
    }

    void pop_back()
    {
        Node *temp_node = m_head;

        if (m_head == nullptr)
        {
            throw std::out_of_range("ERROR: Cannot pop from an empty linked list.");
        }

        if (m_head == m_tail)
        {
            delete m_tail;
            m_head = m_tail = nullptr;
        }
        else
        {
            while (temp_node->m_next != m_tail)
            {
                temp_node = temp_node->m_next;
            }

            delete m_tail;
            m_tail = temp_node;
            m_tail->m_next = nullptr;
        }

        m_size--;
    }

    void insert(const unsigned int index, const T &item)
    {
        if (index == 0)
        {
            push_front(item);
        }
        else if (index == m_size)
        {
            push_back(item);
        }
        else if (index > m_size)
        {
            throw std::out_of_range("ERROR: Cannot insert past the size of the linked list.");
        }
        else
        {
            Node *prev_node = m_head,
                 *curr_node = prev_node->m_next;

            for (size_t i = 1; i < index; i++)
            {
                prev_node = curr_node;
                curr_node = curr_node->m_next;
            }

            Node *temp_node = new Node();
            temp_node->m_value = item;
            temp_node->m_next = curr_node;
            prev_node->m_next = temp_node;
            m_size++;
        }
    }

    void remove(const T &item)
    {
        if (m_head == nullptr)
        {
            throw std::out_of_range("ERROR: Cannot remove anything from an empty linked list.");
        }

        if (m_head->m_value == item)
        {
            pop_front();
            return;
        }

        Node *prev_node = m_head,
             *curr_node = prev_node->m_next;

        while (curr_node != nullptr)
        {
            if (curr_node->m_value == item)
            {
                if (curr_node == m_tail)
                {
                    m_tail = prev_node;
                    m_tail->m_next = nullptr;
                }
                else
                {
                    prev_node->m_next = curr_node->m_next;
                }

                delete curr_node;
                m_size--;
                return;
            }

            prev_node = curr_node;
            curr_node = curr_node->m_next;
        }
    }

    void reverse()
    {
        if (m_head == nullptr)
        {
            throw std::out_of_range("ERROR: Cannot reverse an empty linked list.");
        }

        Node *prev_node = nullptr,
             *curr_node = m_head,
             *next_node = curr_node->m_next;

        Node *temp_node = m_head;

        while (curr_node != nullptr)
        {
            next_node = curr_node->m_next;
            curr_node->m_next = prev_node;
            prev_node = curr_node;
            curr_node = next_node;
        }

        m_head = prev_node;
        m_tail = temp_node;
    }

    // Temporary and just for debugging.
    void print() const
    {
        Node *temp = m_head;

        while (temp != nullptr)
        {
            std::cout << temp->m_value << std::endl;
            temp = temp->m_next;
        }
    }
};

int main()
{
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    list.remove(3);
    list.push_back(4);
    list.insert(1, 100);

    list.print();
    
    return 0;
}