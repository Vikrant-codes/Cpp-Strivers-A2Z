/*
Leetcode - 152. Maximum Product Subarray : Medium

Given an integer array nums, find a subarray that has the largest product, and return the product.
The test cases are generated so that the answer will fit in a 32-bit integer.
Note that the product of an array with a single element is the value of that element.

​​​​​​​Examples :-

Input: nums = [2,3,-2,4] __ Output: 6
Explanation: [2,3] has the largest product 6.

Input: nums = [-2,0,-1] __ Output: 0
Explanation: The result cannot be 2, because [-2,-1] is not a subarray.

Constraints :-
• 1 <= nums.length <= 2 * 10^4
• -10 <= nums[i] <= 10
• The product of any subarray of nums is guaranteed to fit in a 32-bit integer.
*/

#include <bits/stdc++.h>
using namespace std;

// Brute Force Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
int maxProductBrute(vector<int>& nums) {
    int n = nums.size();
    int ans = INT_MIN;

    for (int i = 0; i < n; i++) {
        int pro = 1;
        for (int j = i; j < n; j++) {
            pro *= nums[j];
            ans = max(ans, pro);
        }
    }
    
    return ans;
}

// Using Modified Kadane's Algorithm: Time Complexity : O(n) __ Space Complexity : O(1)
/*
>> Intuition

In the normal Kadane's algorithm (Maximum Subarray Sum), we maintain a running sum and decide whether to:
- Extend the previous subarray.
- Start a new subarray from the current element.
But for the Maximum Product Subarray, we need to track both the maximum and minimum product ending at the current index.

-> Why both?
Because multiplication behaves differently from addition, especially with negative numbers.
Consider: [-2, 3, -4]

- The maximum product ending at an index might be positive.
- The minimum product might be negative.
- Multiplying that minimum (negative) product by another negative number can turn it into the maximum positive product!

For example:
At index 1: maxProduct = 3, minProduct = -6
At index 2: -4 * -6 = 24
So, if we only maintained the maximum product, we could miss the answer.

-> The key observation:
At every index, we have three possibilities:
1. Start a new subarray from the current element.
2. Extend the previous maximum product by multiplying it with the current element.
3. Extend the previous minimum product by multiplying it with the current element.

Therefore:
currentMax = max(nums[i], nums[i] * prevMax, nums[i] * prevMin)
currentMin = min(nums[i], nums[i] * prevMax, nums[i] * prevMin)
We maintain the maximum product found globally as well.
*/
int maxProductKadaneAlgo1(vector<int>& nums) {
    int ans = nums[0];
    int currMax = nums[0], currMin = nums[0];

    for (int i = 1; i < nums.size(); i++) {
        int x = nums[i];

        // Store previous values before updating
        int tempMax = max({x, x * currMax, x * currMin});
        int tempMin = min({x, x * currMax, x * currMin});

        currMax = tempMax;
        currMin = tempMin;

        ans = max(ans, currMax);
    }

    return ans;
}

// Modified Kadane's Algorithm (Swap Approach): Time Complexity : O(n) __ Space Complexity : O(1)
/*
>> Modified Kadane's Algorithm (Swap Approach) — Intuition
For Maximum Subarray Sum, Kadane's Algorithm tracks the maximum sum ending at each index.

But with products, we face three special challenges:

1. Negative numbers: Multiplying by a negative can turn a large positive product into a negative one, 
   or a large negative product into a positive one.
2. Zero: Multiplying by zero resets the product, so we may need to start a new subarray after it.
3. Alternating signs: Two negative numbers can produce a large positive product. 
   Therefore, we must remember the minimum (most negative) product too.

-> Key observation
At every index, we maintain two values:
- maxProd: Maximum product of a subarray ending at the current index.
- minProd: Minimum product of a subarray ending at the current index.

-> Why do we need both?
Consider the array: [-2, 3, -4]

After processing [-2, 3]: maxProd = 3, minProd = -6
Now we encounter -4.
Multiplying:
- Previous maximum: 3 * -4 = -12
- Previous minimum: -6 * -4 = 24
Notice that the previous minimum produces the new maximum!
This is why we need to maintain both maximum and minimum products.

-> How do we update them?

-- Case 1: Current element is positive
The maximum product can become larger by multiplying the previous maximum with it. 
Similarly, the minimum product can become smaller or remain negative.

-- Case 2: Current element is negative
The roles of maximum and minimum reverse:
- Previous maximum × negative = new minimum.
- Previous minimum × negative = new maximum.
So, we simply swap maxProd and minProd before updating them.

-- Case 3: Current element is zero
Both products become zero naturally:
maxProd = max(0, maxProd * 0) = 0
minProd = min(0, minProd * 0) = 0
When the next element arrives, the max() and min() operations naturally allow us to start a new subarray from that element.
*/
int maxProductKadaneAlgo2(vector<int>& nums) {
    int ans = nums[0];
    int maxProd = nums[0], minProd = nums[0];

    for (int i = 1; i < nums.size(); i++) {
        if (nums[i] < 0) {
            swap(maxProd, minProd);
        }

        maxProd = max(nums[i], maxProd * nums[i]);
        minProd = min(nums[i], minProd * nums[i]);

        ans = max(ans, maxProd);
    }

    return ans;
}

// Optimal Approach (Striver's Solution): Time Complexity : O(n) __ Space Complexity : O(1)
/*
>> Intuition – Prefix & Suffix Product

The idea is to traverse the array from both ends simultaneously, 
maintaining a prefix product and a suffix product, and keep track of the maximum product encountered.
Let's understand this through a few observations.

=> Observation 1: No negative numbers or an even number of negative numbers

If there are no negative numbers or an even number of negative numbers, 
the maximum product is simply the product of all elements.
For example: [2, 3, -2, -4]
There are two negative numbers, so the product of the entire array is positive and gives us the maximum product.

=> Observation 2: Odd number of negative numbers

If there are an odd number of negative numbers, 
we need to exclude one negative number so that the product becomes positive.

Now, no matter which negative number we exclude, the remaining elements will form either:
- A prefix (all elements to the left of the excluded negative number).
- A suffix (all elements to the right of the excluded negative number).

Consider: [-2, 3, -1, 4, 2, -3, 5]
There are three negative numbers, and we can exclude any one of them.

Excluded number | Prefix            | Suffix               | Prefix Product | Suffix Product
    -2          | []                | [3, -1, 4, 2, -3, 5] | __             | 360
    -1          | [-2, 3]           | [4, 2, -3, 5]        | -6             | -120
    -3          | [-2, 3, -1, 4, 2] | [5]                  | 48             | 5

Therefore: ans = max(360, -6, -120, 48, 5) = 360
Thus, instead of explicitly trying to exclude every negative number, 
we can consider the product of prefix and suffix, and keep track of the maximum product.

=> Observation 3: What about zeros?

Zero is a special case because including it makes the entire product zero.
For example: [-2, 3, -1, 4, 0, 1, 2, 3, -5, 0, -1, -2, -4, -5]

We can treat this as three independent subarrays separated by zeros:
[-2, 3, -1, 4]
[1, 2, 3, -5]
[-1, -2, -4, -5]

We calculate the maximum product for each of these subarrays independently.
We achieve this by resetting the prefix or suffix product to 1 whenever it becomes zero. 
This allows us to start calculating products from the next non-zero element.

>> Approach
1. Initialize pre = 1, suff = 1, and ans = INT_MIN.
2. Traverse the array from both ends simultaneously.
3. Multiply the current elements into pre and suff respectively.
4. Update ans with the maximum of pre and suff.
5. If either product becomes zero, reset it to 1 to start considering a new subarray.
6. Return ans.
*/
int maxProduct(vector<int>& nums) {
    int n = nums.size();
    int ans = INT_MIN;
    int pre = 1, suff = 1;

    for (int i = 0; i < n; i++) {
        pre *= nums[i];
        suff *= nums[n-i-1];
    
        ans = max(ans, max(pre, suff));
    
        if (pre == 0) pre = 1;
        if (suff == 0) suff = 1;
    }

    return ans;
}

int main() {
    return 0;
}