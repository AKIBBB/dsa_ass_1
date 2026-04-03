#include <iostream>
#include <climits>
using namespace std;

struct SubarrayResult
{
    int sum;
    int start;
    int end;
};

SubarrayResult findMaxCrossingSubarray(int nums[], int low, int mid, int high)
{
    int left_sum = INT_MIN;
    int sum = 0;
    int max_left = mid;
    for (int i = mid; i >= low; i--)
    {
        sum += nums[i];
        if (sum > left_sum)
        {
            left_sum = sum;
            max_left = i;
        }
    }

    int right_sum = INT_MIN;
    sum = 0;
    int max_right = mid + 1;
    for (int j = mid + 1; j <= high; j++)
    {
        sum += nums[j];
        if (sum > right_sum)
        {
            right_sum = sum;
            max_right = j;
        }
    }

    SubarrayResult res;
    res.sum = left_sum + right_sum;
    res.start = max_left;
    res.end = max_right;
    return res;
}

SubarrayResult findMaxSubarray(int nums[], int low, int high)
{
    if (low == high)
    {
        return {nums[low], low, high};
    }
    int mid = low + (high - low) / 2;
    SubarrayResult left_res = findMaxSubarray(nums, low, mid);
    SubarrayResult right_res = findMaxSubarray(nums, mid + 1, high);
    SubarrayResult cross_res = findMaxCrossingSubarray(nums, low, mid, high);
    if (left_res.sum >= right_res.sum && left_res.sum >= cross_res.sum)
    {
        return left_res;
    }
    else if (right_res.sum >= left_res.sum && right_res.sum >= cross_res.sum)
    {
        return right_res;
    }
    else
    {
        return cross_res;
    }
}

int main()
{
    //int nums[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    //int nums[]={1};
    int nums[]={5, 4,-1, 7, 8};
    int n = sizeof(nums) / sizeof(nums[0]);
    SubarrayResult result = findMaxSubarray(nums, 0, n - 1);
    cout << "Sum = " << result.sum << endl;
    cout << "Start Index = " << result.start << endl;
    cout << "End Index = " << result.end << endl;
}