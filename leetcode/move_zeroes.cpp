#include <vector>
#include <iostream>

using namespace std;

void move_zeroes(vector<int> &nums)
{
    size_t L = 0,
           R = L + 1;

    while (R < nums.size())
    {
        if (nums[L] == 0 && nums[R] != 0)
        {
            swap(nums[L++], nums[R++]);
        }
        else if (nums[R] == 0 || L == R)
        {
            R++;
        }
        else
        {
            L++;
        }
    }
}

void test_case(vector<int> &nums)
{
    cout << "=====INPUT=====\n";
    cout << "[";

    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i] << (i == nums.size() - 1 ? "" : ", ");
    }

    cout << "]\n";

    move_zeroes(nums);

    cout << "=====OUTPUT=====\n";
    cout << "[";

    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i] << (i == nums.size() - 1 ? "" : ", ");
    }

    cout << "]\n";
}

int main()
{
    {
        vector<int> nums = {0, 1, 0, 3, 12};
        test_case(nums);
    }

    {
        vector<int> nums = {0};
        test_case(nums);
    }

    {
        vector<int> nums = {2, 1};
        test_case(nums);
    }

    {
        vector<int> nums = {4,2,4,0,0,3,0,5,1,0};
        test_case(nums);
    }

    return 0;
}