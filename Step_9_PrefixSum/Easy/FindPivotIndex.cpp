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
>> Brute Force Approach — Intuition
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
int getLeftSum(vector<int>& nums, int index) {
    int sum = 0;

    for(int i = 0; i < index; i++) {
        sum += nums[i];
    }
    
    return sum;
}

int getRightSum(vector<int>& nums, int index) {
    int sum = 0;

    for(int i = index + 1; i < nums.size(); i++) {
        sum += nums[i];
    }

    return sum;
}

int pivotIndexBrute(vector<int>& nums) {
    for(int i = 0; i < nums.size(); i++) {
        
        int leftSum = getLeftSum(nums, i);
        int rightSum = getRightSum(nums, i);

        if(leftSum == rightSum) {
            return i;
        }
    }

    return -1;
}

// Prefix Sum Approach: Time Complexity : O(n) __ Space Complexity : O(1)
/*
The problem with brute force is that we're repeatedly calculating the same sums.
First, calculate the totalSum of the array.
Now, while traversing the array, maintain a leftSum.
We can calculate the right sum directly: rightSum = totalSum - leftSum - nums[i]

Why?
Because the total sum consists of three parts: totalSum = leftSum + nums[i] + rightSum
Rearranging: rightSum = totalSum - leftSum - nums[i]
Now we just need to check whether: leftSum = rightSum

>> Complexity Analysis
- Time Complexity: O(n)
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