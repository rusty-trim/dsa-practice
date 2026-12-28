#include <iostream>
#include <string>

using namespace std;

int count_substrings(string s)
{
    int count = 0;

    for (size_t i = 0; i < s.size(); i++)
    {
        int L = i,
            R = i;
        
        while (L >= 0 && R < s.size() && s[L] == s[R])
        {
            L--;
            R++;
            count++;
        }

        L = i;
        R = i + 1;

        while (L >= 0 && R < s.size() && s[L] == s[R])
        {
            L--;
            R++;
            count++;
        }
    }

    return count;
}

void test_case(string &s)
{
    cout << "Input: s = \"" << s << "\"\n";
    cout << "Output: " << count_substrings(s) << endl; 
}

int main()
{
    {
        string s = "abc";
        test_case(s);
    }

    {
        string s = "aaa";
        test_case(s);
    }

    return 0;
}