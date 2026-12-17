#include <vector>
#include <iostream>

using namespace std;

void merge(vector<int> &nums1, int m, vector<int> &nums2, int n)
{
    int x = m - 1,
        y = n - 1;

    for (int z = n + m - 1; z >= 0; z--)
    {
        if (x < 0)
        {
            nums1[z] = nums2[y--];
        }
        else if (y < 0)
        {
            break;
        }
        else if (nums1[x] <= nums2[y])
        {
            nums1[z] = nums2[y--];
        }
        else
        {
            nums1[z] = nums1[x--];
        }
    }
}

void test_case(vector<int> &nums1, int m, vector<int> &nums2, int n)
{
    cout << "=====INPUT=====\n";
    
    cout << "nums1: [";

    for (unsigned int i = 0; i < nums1.size(); i++)
    {
        cout << nums1[i] << (i == nums1.size() - 1 ? "" : ", ");
    }

    cout << "]\n";
    cout << "m: " << m << endl;

    cout << "nums2: [";

    for (unsigned int i = 0; i < nums2.size(); i++)
    {
        cout << nums2[i] << (i == nums2.size() - 1 ? "" : ", ");
    }

    cout << "]\n";
    cout << "n: " << n << endl;
    cout << "=====OUTPUT=====\n";

    merge(nums1, m, nums2, n);

    std::cout << "nums1: [";
    
    for (size_t i = 0; i < nums1.size(); i++)
    {
        cout << nums1[i] << (i == nums1.size() - 1 ? "" : ", ");
    }

    cout << "]\n\n";
}

int main()
{
    {
        vector<int> nums1 = {1, 2, 3, 0, 0, 0};
        vector<int> nums2 = {2, 5, 6};
        test_case(nums1, 3, nums2, 3);
    }

    {
        vector<int> nums1 = {1};
        vector<int> nums2 = {};
        test_case(nums1, 1, nums2, 0);
    }

    {
        vector<int> nums1 = {0};
        vector<int> nums2 = {1};
        test_case(nums1, 0, nums2, 1);
    }

    {
        vector<int> nums1 = {-1,0,0,3,3,3,0,0,0};
        vector<int> nums2 = {1,2,2};
        test_case(nums1, 6, nums2, 3);
    }

    return 0;
}