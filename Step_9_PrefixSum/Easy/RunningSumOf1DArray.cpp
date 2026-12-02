/*
Leetcode - 1480. Running Sum of 1d Array : Easy

Given an array nums. We define a running sum of an array as runningSum[i] = sum(nums[0]…nums[i]).
Return the running sum of nums.

Examples :-

Input: nums = [1,2,3,4] __ Output: [1,3,6,10]
Explanation: Running sum is obtained as follows: [1, 1+2, 1+2+3, 1+2+3+4].

Input: nums = [1,1,1,1,1] __ Output: [1,2,3,4,5]
Explanation: Running sum is obtained as follows: [1, 1+1, 1+1+1, 1+1+1+1, 1+1+1+1+1].

Input: nums = [3,1,2,10,1] __ Output: [3,4,6,16,17]

Constraints :-
• 1 <= nums.length <= 1000
• -10^6 <= nums[i] <= 10^6
*/

#include <bits/stdc++.h>
using namespace std;

/*
>> Approach: Prefix Sum

The running sum at index i is simply the sum of all elements from index 0 to i.
In other words: answer[i] = nums[0] + nums[1] + ... + nums[i]
Notice that we don't need to calculate the sum from scratch for every index.
We can reuse the previous running sum: answer[i] = answer[i-1] + nums[i]
*/

// Using an additional array to store result: Time Complexity : O(n) __ Space Complexity : O(n)
vector<int> runningSum1(vector<int>& nums) {
    int n = nums.size();
    
    vector<int> ans(n);
    int sum = 0;

    for (int i = 0; i < n; i++) {
        sum += nums[i];
        ans[i] = sum;
    }

    return ans;
}

vector<int> runningSum2(vector<int>& nums) {
    int n = nums.size();
    
    vector<int> ans(n);
    ans[0] = nums[0];

    for (int i = 1; i < n; i++) {
        ans[i] = ans[i - 1] + nums[i];
    }

    return ans;
}

// Modifying input array itself: Time Complexity : O(n) __ Space Complexity : O(1)
vector<int> runningSum(vector<int>& nums) {
    int n = nums.size();

    for(int i = 1; i < n; i++) {
        nums[i] += nums[i-1];
    }
    
    return nums;
}

int main() {
    return 0;
}