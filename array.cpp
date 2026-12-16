#include <iostream>

template<typename T>
class Array 
{
private:
    T *m_data;
    size_t m_size;
    size_t m_capacity;
public:
    Array(size_t capacity = 20) 
    {
        m_capacity = capacity;
        m_data = new T[m_capacity];
        m_size = 0;
    };
    Array(const Array<T>&) = delete;
    ~Array()
    {
        delete[] m_data;
    }
    Array operator=(const Array<T>&) = delete;

    void push_back(T item)
    {   
        if(m_size == m_capacity)
        {
            size_t temp_capacity = m_capacity * 2 + 1;
            T *temp_arr = new T[temp_capacity];

            for (size_t i = 0; i < m_size; i++)
            {
                temp_arr[i] = std::move(m_data[i]);
            }

            delete[] m_data;
            m_data = temp_arr;
            m_capacity = temp_capacity;
        }

        m_size++;
        m_data[m_size - 1] = item;
    }

    void pop_back()
    {
        if (m_size == 0)
        {
            throw std::out_of_range("ERROR: Attempted to pop_back() from an empty array.");
        }

        m_data[m_size - 1] = T();
        m_size--;
    }

    void reserve(size_t new_capacity)
    {
        if (new_capacity <= m_capacity) return;

        T *temp_arr = new T[new_capacity];

        for (size_t i = 0; i < m_size; i++)
        {
            temp_arr[i] = std::move(m_data[i]);
        }

        delete[] m_data;
        m_data = temp_arr;
        m_capacity = new_capacity;
    }

    void resize(size_t new_size)
    {
        if (new_size >= m_capacity)
            reserve(new_size);

        for (size_t i = new_size; i < m_size; i++)
        {
            m_data[i] = T();
        }

        for (size_t i = m_size; i < new_size; i++)
        {
            m_data[i] = T();
        }

        m_size = new_size;
    }

    size_t size() const
    {
        return m_size;
    }

    T at(size_t index) const
    {
        if (index >= m_size)
        {
            throw std::out_of_range("ERROR: Attempted to access out of bounds of array.");
        }

        return m_data[index];
    }

    bool contains(const T &item) const
    {
        for (size_t i = 0; i < m_size; i++)
        {
            if(m_data[i] == item)
                return true;
        }

        return false;
    }
};

int main()
{
    Array<char> arr(1);
    arr.push_back('H');
    arr.push_back('e');
    arr.push_back('l');
    arr.push_back('l');
    arr.push_back('o');
    arr.push_back(' ');
    arr.push_back('W');
    arr.push_back('o');
    arr.push_back('r');
    arr.push_back('l');
    arr.push_back('d');
    arr.resize(5);

    for (size_t i = 0; i < arr.size(); i++)
    {
        std::cout << arr.at(i) << std::endl;
    }
}