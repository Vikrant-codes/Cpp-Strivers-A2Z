/*
Leetcode - 349. Intersection of Two Arrays : Easy

Given two integer arrays nums1 and nums2, return an array of their intersection. 
Each element in the result must be unique and you may return the result in any order.

Examples :-

Input: nums1 = [1,2,2,1], nums2 = [2,2]
Output: [2]

Input: nums1 = [4,9,5], nums2 = [9,4,9,8,4]
Output: [9,4]
Explanation: [4,9] is also accepted.

Constraints :-
• 1 <= nums1.length, nums2.length <= 1000
• 0 <= nums1[i], nums2[i] <= 1000
*/

#include <bits/stdc++.h>
using namespace std;

// Approach - 1 (Using two sets): Time Complexity : O(n + m) + O(n) __ Space Complexity : O(n + m)
/*
>> Intuition
We can use two sets:
- Insert all elements of nums1 into the first set.
- Insert all elements of nums2 into the second set.
Then traverse one set and check whether each element exists in the other set. 
If it does, add it to the answer vector.

>> Complexity
Let n = nums1.size(), m = nums2.size()

-> Time: O(n + m) + O(n)
    • O(n + m) to insert the array elements in the two sets.
    • set1 can have `n` elements if all elements of nums1 were unique.
    • so, traversal on set1 contributes to O(n) in worst case.
    • Thus, total time = O(n + m) + O(n)

-> Space: O(n + m) for the two sets, excluding the output array.
*/
vector<int> intersection1(vector<int>& nums1, vector<int>& nums2) {
    unordered_set<int> st1(nums1.begin(), nums1.end());
    unordered_set<int> st2(nums2.begin(), nums2.end());

    vector<int> ans;

    for(int num : st1) {
        if(st2.contains(num)) {
            ans.push_back(num);
        }
    }

    return ans;
}

// Approach - 2: Time Complexity : O(n + m + k) __ Space Complexity : O(n + k)
/*
>> Intuition

• Insert all elements of nums1 into a set s. This removes any duplicates from nums1.
• Traverse nums2 and check whether each element exists in s.
• If it exists, insert it into another set res. This ensures that duplicates from nums2 are also handled.
• Finally, convert res into a vector and return it.

>> Complexity
Let n = nums1.size(), m = nums2.size(), k = no. of common elements in the two arrays.

-> Time: O(n) + O(m) + O(k)
    • O(n) to insert nums1 elements in the set.
    • O(m) to traverse through the nums2 elements and add the common elements in result set.
    • O(k) to insert the common elements (elements of result set) in the answer vector, where k = size of result set.

-> Space: O(n + k), excluding the output array.
    • O(n) for the set of nums1 elements.
    • O(k) for the result set.
*/
vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
    unordered_set<int> s(nums1.begin(), nums1.end());
    unordered_set<int> res;

    for (int x : nums2) {
        if (s.count(x))
            res.insert(x);
    }

    return vector<int>(res.begin(), res.end());
}

// Optimal Approach: Time Complexity : O(n + m) __ Space Complexity : O(n)
/*
>> Intuition

We can avoid maintaining a separate result set by erasing an element from the first set as soon as we find it in nums2.

• First, insert all elements of nums1 into a set s.
• Traverse nums2. If the current element exists in s, it means we have found an intersection element.
• Add it to our answer and erase it from s.
• Since the element is erased after its first match, any subsequent occurrence of that element in nums2 
  will not be found in the set. This automatically handles duplicates.

>> Complexity 
-> Time: O(n + m) average
-> Space: O(n), excluding the output array.
*/
vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
    unordered_set<int> st(nums1.begin(), nums1.end());
    vector<int> ans;

    for (int num : nums2) {
        if (st.contains(num)) {
            ans.push_back(num);
            st.erase(num);
        }
    }
    
    return ans;
}

int main() {
    return 0;
}