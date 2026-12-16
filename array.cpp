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

    size_t size() const
    {
        return m_size;
    }

    T at(unsigned int index) const
    {
        if (index >= m_size || index < 0)
        {
            throw std::out_of_range("ERROR: Attempted to access out of bounds of array.");
        }

        return m_data[index];
    }

    bool contains(const T &item) const
    {
        for (size_t i = 0; i < size(); i++)
        {
            if(m_data[i] == item)
                return true;
        }

        return false;
    }
};

int main()
{
    Array<std::string> arr(1);
    arr.push_back("Hello");
    arr.push_back("I Am");
    arr.pop_back();
    arr.push_back("Rusty");

    for (unsigned int i = 0; i < arr.size(); i++)
    {
        std::cout << arr.at(i) << std::endl;
    }

    std::cout << arr.contains("Rusty") << std::endl;
}