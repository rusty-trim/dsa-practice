#include <vector>
#include <iostream>

using namespace std;

int remove_element(vector<int> &nums, int val)
{
    int L = 0,
        R = (int) nums.size() - 1;

    while (L <= R)
    {
        if (nums[R] == val)
        {
            R--;
        }
        else if (nums[L] == val)
        {
            swap(nums[L], nums[R]);
            L++;
        }
        else
        {
            L++;
        }
    }

    return L;
}

void test_case(vector<int> &nums, int val)
{
    cout << "=====INPUT=====\n";
    cout << "nums: [";

    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i] << (i == nums.size() - 1 ? "" : ", ");
    }

    cout << "]\n";
    cout << "val: " << val << endl;

    int k = remove_element(nums, val);
    
    cout << "=====OUTPUT=====\n";
    cout << "nums: [";

    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i] << (i == nums.size() - 1 ? "" : ", ");
    }

    cout << "]\n";
    cout << "k: " << k << endl << endl;
}

int main()
{
    {
        vector<int> nums = {3, 2, 2, 3};
        int val = 3;
        test_case(nums, val);
    }

    {
        vector<int> nums = {0, 1, 2, 2, 3, 0, 4, 2};
        int val = 2;
        test_case(nums, val);
    }

    return 0;
}