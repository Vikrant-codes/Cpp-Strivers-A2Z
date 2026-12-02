/*
Leetcode - 303. Range Sum Query - Immutable : Easy

Given an integer array nums, handle multiple queries of the following type:
1. Calculate the sum of the elements of nums between indices left and right inclusive where left <= right.

Implement the NumArray class:
• NumArray(int[] nums) Initializes the object with the integer array nums.
• int sumRange(int left, int right) Returns the sum of the elements of nums between indices left and right inclusive 
  (i.e. nums[left] + nums[left + 1] + ... + nums[right]).
 
Examples :-

Input: 
["NumArray", "sumRange", "sumRange", "sumRange"]
[[[-2, 0, 3, -5, 2, -1]], [0, 2], [2, 5], [0, 5]]

Output:
[null, 1, -1, -3]

Explanation:
NumArray numArray = new NumArray([-2, 0, 3, -5, 2, -1]);
numArray.sumRange(0, 2); // return (-2) + 0 + 3 = 1
numArray.sumRange(2, 5); // return 3 + (-5) + 2 + (-1) = -1
numArray.sumRange(0, 5); // return (-2) + 0 + 3 + (-5) + 2 + (-1) = -3
 

Constraints :-
• 1 <= nums.length <= 10^4
• -10^5 <= nums[i] <= 10^5
• 0 <= left <= right < nums.length
• At most 10^4 calls will be made to sumRange.
*/

#include <bits/stdc++.h>
using namespace std;

// Brute Force
/*
Approach: For every query, simply traverse the array from left to right and calculate the sum.

>> Complexity Analysis:
- Constructor: O(n) — copying the array.
- sumRange(): O(n) — worst case, we traverse the entire array.
- Extra Space: O(n) — storing the copied array.

The problem? If we have many queries, we repeatedly calculate sums of overlapping ranges. That's redundant work.
*/
class NumArray_Naive {
    vector<int> nums;

public:
    NumArray_Naive(vector<int>& nums) {
        this->nums = nums;
    }

    int sumRange(int left, int right) {
        int sum = 0;

        for(int i = left; i <= right; i++) {
            sum += nums[i];
        }

        return sum;
    }
};

// Optimal Approach (Prefix Sum)
/*
Intuition:

Instead of calculating the sum for every query, let's preprocess the array and store the cumulative sum up to every index.
Define: prefix[i] = nums[0] + nums[1] + ... + nums[i]

Now, consider that we want the sum from index left to right.
We know: 
    prefix[right] = nums[0] + ... + nums[left-1] + ... + nums[right]
And: 
    prefix[left-1] = nums[0] + ... + nums[left-1]
Therefore, subtracting these gives us exactly the required range sum:
    sumRange(left,right) = prefix[right]- prefix[left - 1]

One edge case: If left == 0, there is no preceding prefix to subtract. So we simply return prefix[right].

>> Complexity Analysis:
- Constructor: O(n) — preprocessing to get prefixSum.
- sumRange() query: O(1)
- Extra Space: O(n) — storing the prefixSum array.
*/
class NumArray {
public:
    vector<int> prefixSum;

    NumArray(vector<int>& nums) {
        // int sum = 0;
        // for (int x : nums) {
        //     prefixSum.push_back(sum);
        //     sum += x;
        // }
        // prefixSum.push_back(sum);

        int n = nums.size();

        prefixSum.resize(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefixSum[i + 1] = prefixSum[i] + nums[i];
        }
    }
    
    int sumRange(int left, int right) {
        return prefixSum[right+1] - prefixSum[left];
    }
};

int main() {
    return 0;
}