/*
Leetcode - 217. Contains Duplicate : Easy

Given an integer array nums, return true if any value appears at least twice in the array, 
and return false if every element is distinct.

Examples :-

Input: nums = [1,2,3,1] __ Output: true
Explanation: The element 1 occurs at the indices 0 and 3.

Input: nums = [1,2,3,4] __ Output: false
Explanation: All elements are distinct.

Input: nums = [1,1,1,3,3,4,3,2,4,2] __ Output: true

Constraints :-
• 1 <= nums.length <= 10^5
• -10^9 <= nums[i] <= 10^9
*/

#include <bits/stdc++.h>
using namespace std;

// Brute Force Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
For every element, compare it with all the elements that come after it. 
If we find any matching element, return true. If no duplicates are found, return false.
*/
bool containsDuplicateBrute(vector<int>& nums) {
    int n = nums.size();

    for(int i = 0; i < n; i++) {
        for(int j = i + 1; j < n; j++) {
            if(nums[i] == nums[j])
                return true;
        }
    }

    return false;
}

// Optimal Approach (Hashing): Time Complexity : O(n) __ Space Complexity : O(n)

// Using Unordered Map
/*
We can use a hash map to keep track of the elements we have already encountered.
While traversing the array, check whether the current element already exists in the map. 
If it does, return true; otherwise, insert it into the map.
Return false when traversal ends.

>> Complexity:
- Time: O(n) average — unordered map lookup and insertion take O(1) on average. Worst case can be O(n²).
- Space: O(n) — in the worst case, all elements are unique.
*/
bool containsDuplicate(vector<int>& nums) {
    unordered_map<int, int> mp;

    for(int num : nums) {
        mp[num]++;

        if (mp[num] > 1)
            return true;
    }

    return false;
}

// Using Unordered Set
/*
A set stores only unique elements. So, while traversing the array, we try to insert each element into the set.
If an element is already present in the set, we have found a duplicate and return true. 
Otherwise, continue traversing.
Return false after the traversal ends.

>> Complexity:
- Time: O(n) average — unordered set lookup and insertion take O(1) on average. Worst case can be O(n²).
- Space: O(n) — in the worst case, all elements are unique.
*/

bool containsDuplicate(vector<int>& nums) {
    unordered_set<int> st;

    for(int num : nums) {
        // if (st.find(num) != st.end())
        // if (st.count(num)) 
        if(st.contains(num))
            return true;

        st.insert(num);
    }

    return false;
}

int main() {
    return 0;
}