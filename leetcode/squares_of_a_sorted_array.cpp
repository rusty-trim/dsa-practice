#include <vector>
#include <iostream>

using namespace std;

vector<int> sorted_squares(vector<int> &nums)
{
    vector<int> result(nums.size());
    size_t L = 0,
           R = nums.size() - 1;

    if (nums.size() == 1)
    {
        result[0] = nums[0] * nums[0];
        return result;
    }


    for (size_t i = 0; L <= R && R < nums.size(); i++)
    {
        int left_squared = nums[L] * nums[L],
            right_squared = nums[R] * nums[R];

        if (left_squared > right_squared)
        {
            result[i] = left_squared;
            L++;
        }
        else
        {
            result[i] = right_squared;
            R--;
        }
    }

    for (size_t i = 0; i < result.size() / 2; i++)
    {
        swap(result[i], result[result.size() - 1 - i]);
    }

    return result;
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

    nums = sorted_squares(nums);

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
        vector<int> nums = {-4, -1, 0, 3, 10};
        test_case(nums);
    }

    {
        vector<int> nums = {-7, -3, 2, 3, 11};
        test_case(nums);
    }

    {
        vector<int> nums = {1};
        test_case(nums);
    }

    {
        vector<int> nums = {0, 2};
        test_case(nums);
    }

    return 0;
}