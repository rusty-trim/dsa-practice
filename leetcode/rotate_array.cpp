#include <vector>
#include <iostream>

using namespace std;

void reverse(vector<int> &nums, int start, int end)
{
    int L = start,
        R = end;

    while (L < R)
    {
        swap(nums[L++], nums[R--]);
    }
}

void rotate(vector<int> &nums, int k)
{
    k %= nums.size();

    if (nums.size() == 1)
        return;

    reverse(nums, 0, nums.size() - 1);
    reverse(nums, 0, k - 1);
    reverse(nums, k, nums.size() - 1);
}

void test_case(vector<int> &nums, int k)
{
    cout << "=====INPUT=====\n";
    cout << "nums: [";

    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i] << (i == nums.size() - 1 ? "" : ", ");
    }

    cout << "]\n";

    cout << "k: " << k << endl;

    rotate(nums, k);
    cout << "=====OUTPUT=====\n";
    cout << "nums: [";

    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i] << (i == nums.size() - 1 ? "" : ", ");
    }

    cout << "]\n";
}

int main()
{
    {
        vector<int> nums = {1, 2, 3, 4, 5, 6, 7};
        int k = 3;
        test_case(nums, k);
    }

    {
        vector<int> nums = {-1, -100, 3, 99};
        int k = 2;
        test_case(nums, k);
    }

    return 0;
}