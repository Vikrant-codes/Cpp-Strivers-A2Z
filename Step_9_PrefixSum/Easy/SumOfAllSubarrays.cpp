/*
GFG - Sum of Subarrays : Medium

Given an array arr[], find the sum of all the subarrays of the given array.
Note: It is guaranteed that the total sum will fit within a 32-bit integer range.

Examples :-

Input: arr[] = [1, 2, 3] __ Output: 20
Explanation: All subarray sums are: [1] = 1, [2] = 2, [3] = 3, [1, 2] = 3, [2, 3] = 5, [1, 2, 3] = 6. 
Thus total sum is 1 + 2 + 3 + 3 + 5 + 6 = 20.

Input: arr[] = [1, 3] __ Output: 8
Explanation: All subarray sums are: [1] = 1, [3] = 3, [1, 3] = 4. Thus total sum is 1 + 3 + 4 = 8.

Constraints :-
• 1 ≤ arr.size() ≤ 10^5
• 0 ≤ arr[i] ≤ 10^4
*/

#include <bits/stdc++.h>
using namespace std;

// Brute Force Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
>> Brute Force – Generate all subarrays
Intuition:
A subarray is defined by two indices: a starting index i and an ending index j, where i <= j.

We can:
1. Fix a starting index i.
2. Extend the ending index j from i to n-1.
3. Keep adding elements to calculate the sum of the current subarray.
4. Add that subarray sum to our final answer.
We don't need to calculate each subarray's sum from scratch. We can maintain a running sum.

>> Complexity:
- Time: O(n²) — we generate all subarrays, and calculate each sum in O(1) using a running sum.
- Space: O(1) — only a few variables.
*/
int subarraySumBrute(vector<int>& arr) {
    int n = arr.size();
    int ans = 0;
    
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += arr[j];
            ans += sum;
        }
    }
    
    return ans;
}

// Optimal Approach (Element Contribution Method): Time Complexity : O(n) __ Space Complexity : O(1)
/*
>> Optimal – Contribution Technique

Instead of generating every subarray and calculating its sum, 
the optimal approach considers the no. of subarrays each element contributes to.

Brute force asks: What is the sum of every subarray?
Contribution technique asks: How many subarrays does each individual element contribute to?
These are equivalent because the sum of all subarrays can be rearranged 
as the sum of the contributions of all array elements.

-> Step 1: Understand the contribution of an element
Consider an array of size n:
arr = [a, b, c, ..., x, ..., z]
       0  1  2  ...  i  ...  n-1 

Let's focus on arr[i].
For arr[i] to be included in a subarray, two conditions must hold:
- The subarray must start at index 0 through i.
- The subarray must end at index i through n-1.
Why?
Because a subarray is contiguous. Its starting index cannot be greater than i, 
and its ending index cannot be smaller than i.

-> Step 2: Count all possible starting indices
We can choose the starting index from: 0, 1, 2, ..., i
That's a total of: i - 0 + 1 = i+1, possible starting indices.
For example, if i = 2, the possible starting indices are 0, 1, 2.

-> Step 3: Count all possible ending indices
Similarly, we can choose the ending index from: i, i+1, i+2, ..., n-1
That's a total of: (n-1) - i + 1 = n-i, possible ending indices.
For example, if n = 5 and i = 2, the possible ending indices are 2, 3, 4.

-> Step 4: Combine both choices
Now comes the important part.
Every valid starting index can be paired with every valid ending index.
For each of the (i+1) starting indices, there are (n-i) possible ending indices.
So the total number of subarrays containing arr[i] is: `(i + 1) × (n - i)`.
This is the number of times arr[i] appears when we consider all possible subarrays.
Therefore, its total contribution is: 
    arr[i] × (i + 1) × (n - i)
And that's exactly where the contribution formula comes from!

>> Complexity:
- Time: O(n) — one traversal of the array.
- Space: O(1) — no extra data structure.
*/ 
int subarraySum(vector<int>& arr) {
    int n = arr.size();
    int sum = 0;
    
    for (int i = 0; i < n; i++) {
        sum += arr[i] * ((n - i) * (i + 1));
    }
    
    return sum;
}

int main() {
    return 0;
}