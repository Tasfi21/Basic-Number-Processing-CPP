//HERE I AM
#include <iostream>
#include <climits>
using namespace std;

// Struct to store the result (sum, left index, right index)
struct Subarray
{
    int sum;
    int left;
    int right;
};

// Find the maximum possible sum in arr[] such that arr[m] is part of it
Subarray maxCrossingSum(int arr[], int l, int m, int h)
{
    // Include elements on the left of mid
    int sum = 0;
    int leftSum = INT_MIN;
    int leftIndex = m;
    for (int i = m; i >= l; i--)
    {
        if (arr[i] < 0) break;
        sum += arr[i];
        if (sum > leftSum)
        {
            leftSum = sum;
            leftIndex = i;
        }
    }

    // Include elements on the right of mid
    sum = 0;
    int rightSum = INT_MIN;
    int rightIndex = m + 1;
    for (int i = m + 1; i <= h; i++)
    {
        if (arr[i] < 0) break;
        sum += arr[i];
        if (sum > rightSum)
        {
            rightSum = sum;
            rightIndex = i;
        }
    }

    // Return the sum of the maximum left, right, and cross subarray
    Subarray result;
    result.sum = leftSum + rightSum;
    result.left = leftIndex;
    result.right = rightIndex;
    return result;
}

// Returns the subarray with the maximum sum in arr[l..h]
Subarray MaxSum(int arr[], int l, int h)
{
    if (l > h)
    {
        return {INT_MIN, -1, -1}; // invalid range
    }
    if (l == h)
    {
        if(arr[l]>=0)
        {
            return {arr[l], l, h};

        }
        else
        {
            return {INT_MIN,-1,-1};   // base case
        }
    }

    int m = l + (h - l) / 2;

    Subarray leftResult = MaxSum(arr, l, m);
    Subarray rightResult = MaxSum(arr, m + 1, h);
    Subarray crossResult = maxCrossingSum(arr, l, m, h);

    if (leftResult.sum >= rightResult.sum && leftResult.sum >= crossResult.sum)
        return leftResult;
    else if (rightResult.sum >= leftResult.sum && rightResult.sum >= crossResult.sum)
        return rightResult;
    else
        return crossResult;
}

// Wrapper function

int main()
{
    int arr[] = {-12, 3, -4, 5, 17};
    int n = sizeof(arr) / sizeof(arr[0]);

    Subarray result = MaxSum(arr, 0, n - 1);

    cout << "Maximum Subarray Sum: " << result.sum << endl;
    cout << "Subarray Indices: " << result.left << " to " << result.right << endl;

    return 0;
}

