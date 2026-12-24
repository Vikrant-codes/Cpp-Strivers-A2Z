/*
Leetcode - 724. Find Pivot Index : Easy

Given an array of integers nums, calculate the pivot index of this array.

The pivot index is the index where the sum of all the numbers strictly to the left of the index 
is equal to the sum of all the numbers strictly to the index's right.

If the index is on the left edge of the array, then the left sum is 0 because there are no elements to the left. 
This also applies to the right edge of the array.

Return the leftmost pivot index. If no such index exists, return -1.

Examples :-

Input: nums = [1,7,3,6,5,6] __ Output: 3
Explanation:
The pivot index is 3.
Left sum = nums[0] + nums[1] + nums[2] = 1 + 7 + 3 = 11
Right sum = nums[4] + nums[5] = 5 + 6 = 11

Input: nums = [1,2,3] __ Output: -1
Explanation:
There is no index that satisfies the conditions in the problem statement.

Input: nums = [2,1,-1] __ Output: 0
Explanation:
The pivot index is 0.
Left sum = 0 (no elements to the left of index 0)
Right sum = nums[1] + nums[2] = 1 + -1 = 0

Constraints :-
• 1 <= nums.length <= 10^4
• -1000 <= nums[i] <= 1000
*/

#include <bits/stdc++.h>
using namespace std;

// Brute Force Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
For every index i, calculate:
- Sum of elements to the left of i.
- Sum of elements to the right of i.
If both sums are equal, we have found our pivot index.

>> Complexity Analysis
- Time Complexity: O(n²)
  - We traverse the array to calculate left and right sums for every index.
  - Both helper methods collectively takes O(n).
- Space Complexity: O(1).
*/
int pivotIndexBrute(vector<int>& nums) {
    int n = nums.size();

    for (int i = 0; i < n; i++) {
        int leftSum = 0, rightSum = 0;

        for (int j = 0; j < i; j++)
            leftSum += nums[j];

        for (int j = i + 1; j < n; j++)
            rightSum += nums[j];

        if (leftSum == rightSum)
            return i;
    }

    return -1;
}

// Better Approach (Prefix Sum + Suffix Sum): Time Complexity : O(3n) __ Space Complexity : O(2n)
/*
>> Intuition:

Instead of repeatedly calculating the left and right sums, precompute them.
Maintain two arrays:
- prefix[i] = sum of elements from index 0 to i.
- suffix[i] = sum of elements from index i to n-1.
For every index i:
    leftSum = prefix[i - 1]
    rightSum = suffix[i + 1]

We need to handle the boundaries separately because index 0 has no elements to its left, 
and index n-1 has no elements to its right.

>> Complexity:
- Time: O(3n) — building both arrays and checking every index.
- Space: O(2n) — prefix and suffix arrays.
*/
int pivotIndexBetter(vector<int>& nums) {
    int n = nums.size();

    vector<int> prefix(n), suffix(n);

    prefix[0] = nums[0];
    for (int i = 1; i < n; i++)
        prefix[i] = prefix[i - 1] + nums[i];

    suffix[n - 1] = nums[n - 1];
    for (int i = n - 2; i >= 0; i--)
        suffix[i] = suffix[i + 1] + nums[i];

    for (int i = 0; i < n; i++) {
        int leftSum = (i == 0) ? 0 : prefix[i - 1];
        int rightSum = (i == n - 1) ? 0 : suffix[i + 1];

        if (leftSum == rightSum)
            return i;
    }

    return -1;
}

// Optimal Approach: Time Complexity : O(2n) __ Space Complexity : O(1)
/*
>> Intuition: 
Calculate the totalSum of the array.
Now, while traversing the array, maintain a leftSum.
We can calculate the right sum directly: rightSum = totalSum - leftSum - nums[i]
This is because the total sum consists of three parts: totalSum = leftSum + nums[i] + rightSum
Rearranging: rightSum = totalSum - leftSum - nums[i]
Now we just need to check whether: leftSum = rightSum

>> Complexity Analysis
- Time Complexity: O(2n)
  - O(n) to calculate total sum.
  - O(n) to traverse and find the pivot.
- Space Complexity: O(1).
*/
int pivotIndex(vector<int>& nums) {
    int n = nums.size();

    int totalSum = 0;
    for (int x : nums) 
        totalSum += x;
    
    int leftSum = 0;
    for (int i = 0; i < n; i++) {
        int rightSum = totalSum - leftSum - nums[i];
    
        if (leftSum == rightSum)
            return i;
        
        leftSum += nums[i];
    }
    
    return -1;
}

int main() {
    return 0;
}