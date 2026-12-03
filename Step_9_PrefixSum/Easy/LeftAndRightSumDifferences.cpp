/*
Leetcode - 2574. Left and Right Sum Differences : Easy

You are given a 0-indexed integer array nums of size n.

Define two arrays leftSum and rightSum where:
- leftSum[i] is the sum of elements to the left of the index i in the array nums. 
  If there is no such element, leftSum[i] = 0.
- rightSum[i] is the sum of elements to the right of the index i in the array nums. 
  If there is no such element, rightSum[i] = 0.

Return an integer array answer of size n where answer[i] = |leftSum[i] - rightSum[i]|.

Examples :-

Input: nums = [10,4,8,3] __ Output: [15,1,11,22]
Explanation: The array leftSum is [0,10,14,22] and the array rightSum is [15,11,3,0].
The array answer is [|0 - 15|,|10 - 11|,|14 - 3|,|22 - 0|] = [15,1,11,22].

Input: nums = [1] __ Output: [0]
Explanation: The array leftSum is [0] and the array rightSum is [0].
The array answer is [|0 - 0|] = [0].

Constraints :-
• 1 <= nums.length <= 1000
• 1 <= nums[i] <= 10^5
*/

#include <bits/stdc++.h>
using namespace std;

// Naive Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
The naive approach for this problem can be to manually calculate the leftSum and rightSum for every index.
then, we can append their absolute difference to the answer.
This would need O(n²).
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

vector<int> leftRightDifferenceNaive(vector<int>& nums) {
    int n = nums.size();

    vector<int> ans(n);
    
    for(int i = 0; i < n; i++) {
        int leftSum = getLeftSum(nums, i);
        int rightSum = getRightSum(nums, i);
        ans[i] = abs(leftSum - rightSum);
    }
    
    return ans;
}

// Optimal Approach: Time Complexity : O(n) __ Space Complexity : O(1)

/*
>> Prefix Sum Approach — Using Total Sum
Intuition:
Instead of repeatedly calculating the right sum, we can calculate the total sum once.
We know: totalSum = leftSum + nums[i] + rightSum
Rearranging: rightSum = totalSum - leftSum - nums[i]
Now, we only need to maintain a running leftSum.

>> Complexity Analysis
- Time Complexity: O(n) — Two traversals.
- Auxiliary Space: O(1).
- Output Space: O(n).
*/
vector<int> leftRightDifference1(vector<int>& nums) {
    int n = nums.size();
    
    vector<int> ans(n);
    
    int totalSum = accumulate(nums.begin(), nums.end(), 0);
    int leftSum = 0;
    
    for(int i = 0; i < n; i++) {
        int rightSum = totalSum - leftSum - nums[i];
    
        ans[i] = abs(leftSum - rightSum);
    
        leftSum += nums[i];
    }
    
    return ans;
}

/*
>> Prefix Sum Approach — Maintaining Both Sums

We can take the previous approach one step further.
Instead of calculating rightSum using the total sum and left sum at every iteration, we can maintain both running sums.

Initially:
    leftSum = 0;
    rightSum = totalSum;

As we move from left to right, we're essentially transferring elements from the right side to the left side.
For every index i, perform these three operations:
Step 1: Remove the current element from the right sum.
    rightSum -= nums[i];

Step 2: Calculate the absolute difference.
    ans[i] = abs(leftSum - rightSum);

Step 3: Add the current element to the left sum for the next iteration.
    leftSum += nums[i];

>> Complexity Analysis
- Time Complexity: O(n) — Two traversals.
- Auxiliary Space: O(1).
- Output Space: O(n).
*/
vector<int> leftRightDifference2(vector<int>& nums) {
    int n = nums.size();
    vector<int> ans(n);
    
    int totalSum = 0;
    for(int x : nums) {
        totalSum += x;
    }
    
    int leftSum = 0;
    int rightSum = totalSum;
    
    for(int i = 0; i < n; i++) {
        rightSum -= nums[i];                // Exclude current element
        ans[i] = abs(leftSum - rightSum);   // Calculate difference 
        leftSum += nums[i];                 // Add current element to left
    }
    
    return ans;
}

int main() {
    return 0;
}