/*
Leetcode - 1588. Sum of All Odd Length Subarrays : Easy

Given an array of positive integers arr, return the sum of all possible odd-length subarrays of arr.
A subarray is a contiguous subsequence of the array.

Examples :-

Input: arr = [1,4,2,5,3] __ Output: 58
Explanation: The odd-length subarrays of arr and their sums are:
[1] = 1
[4] = 4
[2] = 2
[5] = 5
[3] = 3
[1,4,2] = 7
[4,2,5] = 11
[2,5,3] = 10
[1,4,2,5,3] = 15
If we add all these together we get 1 + 4 + 2 + 5 + 3 + 7 + 11 + 10 + 15 = 58

Input: arr = [1,2] __ Output: 3
Explanation: There are only 2 subarrays of odd length, [1] and [2]. Their sum is 3.

Input: arr = [10,11,12] __ Output: 66

Constraints :-
• 1 <= arr.length <= 100
• 1 <= arr[i] <= 1000

Follow up: Could you solve this problem in O(n) time complexity?
*/

#include <bits/stdc++.h>
using namespace std;

// Brute Force Approach: Time Complexity : O(n³) __ Space Complexity : O(1)
/*
>> Brute Force — Generate All Subarrays
Generate all possible subarrays using two loops. 
For every subarray, check whether its length is odd. 
If it is, calculate its sum using another loop and add it to the answer.
*/
int sumOddLengthSubarraysBrute(vector<int>& arr) {
    int n = arr.size();
    int ans = 0;

    for(int i = 0; i < n; i++) {
        for(int j = i; j < n; j++) {
            int len = j - i + 1;

            if(len % 2 == 1) {
                int sum = 0;

                for(int k = i; k <= j; k++) {
                    sum += arr[k];
                }

                ans += sum;
            }
        }
    }

    return ans;
}

// Naive Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
>> Naive Approach — Subarray Generation + Running Sum
We can avoid the third loop used to calculate the sum of every subarray.
Instead, while extending a subarray by moving j, maintain a running sum by adding arr[j] to it. 
Whenever the subarray length is odd, add the running sum to our answer.
*/ 
int sumOddLengthSubarraysNaive(vector<int>& arr) {
    int n = arr.size();
    int ans = 0;

    for(int i = 0; i < n; i++) {
        int sum = 0;

        for(int j = i; j < n; j++) {
            sum += arr[j];

            int len = j - i + 1;

            if(len % 2 == 1) {
                ans += sum;
            }
        }
    }

    return ans;
}

// Optimal Approach (Contribution Method): Time Complexity : O(n) __ Space Complexity : O(1)
/*
>> Optimal — Contribution Method — Intuition

Instead of generating every odd-length subarray and adding its sum to the answer, 
let's think from the perspective of an individual element.

-> How many times does each element contribute to the final answer?

Consider this example: arr = [1, 2, 3]
The odd-length subarrays are:
• [1] → 1
• [2] → 2
• [3] → 3
• [1, 2, 3] → 6
Answer = 12.

Notice that:
• Element 1 contributes twice.
• Element 2 contributes twice.
• Element 3 contributes twice.
So instead of calculating the sum of every subarray, 
we can calculate how many odd-length subarrays contain each element, 
multiply that count by the element, and add its contribution to the answer.

-> How do we calculate the contribution of an element?

Consider an element at index i.

Choices for the starting index:
We can start the subarray at any index from 0 to i.
Number of choices = i + 1.

Choices for the ending index:
We can end the subarray at any index from i to n - 1.
Number of choices = n - i.

So, the total number of subarrays containing arr[i] is: (i + 1) × (n - i)
    total_subarray_contribution = (i + 1) × (n - i)

But we only want odd-length subarrays.
Among these possible subarrays, exactly half (rounded up) have odd length. 
Therefore, the number of odd-length subarrays containing arr[i] is: 
    odd_len_subarray_contribution = ceil(total_subarray_contribution / 2)
                                  = ceil((i + 1) × (n - i) / 2)

Hence, the contribution of arr[i] is: arr[i] * odd_len_subarray_contribution
                                    = arr[i] * ceil((i + 1) × (n - i) / 2)

We calculate this contribution for every element and add them together to get the final answer.

>> Complexity:
- Time: O(n) — we calculate the contribution of each element exactly once.
- Space: O(1).
*/
int sumOddLengthSubarrays(vector<int>& arr) {
    int n = arr.size();
    int ans = 0;

    for (int i = 0; i < n; i++) {
        int total = (i + 1) * (n - i);
        int oddCount = (total + 1) / 2;         // or, oddCount = (total / 2) + (total % 2), which is ceil(total / 2)
        
        ans += arr[i] * oddCount;
    }
    
    return ans;
}

int main() {
    return 0;
}