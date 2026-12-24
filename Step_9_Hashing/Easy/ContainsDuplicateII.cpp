/*
Leetcode - 219. Contains Duplicate II : Easy

Given an integer array nums and an integer k, 
return true if there are two distinct indices i and j in the array 
such that nums[i] == nums[j] and abs(i - j) <= k.

Examples :-

Input: nums = [1,2,3,1], k = 3 __ Output: true

Input: nums = [1,0,1,1], k = 1 __ Output: true

Input: nums = [1,2,3,1,2,3], k = 2 __ Output: false

Constraints :-
• 1 <= nums.length <= 10^5
• -10^9 <= nums[i] <= 10^9
• 0 <= k <= 10^5
*/

#include<bits/stdc++.h>
using namespace std;

// Brute Force Approach: Time Complexity : O(n ∙ min(n, k)) __ Space Complexity : O(1)
/*
For every element, check the elements that come after it, but only within a distance of k. 
If we find an equal element within that range, return true.

>> Complexity:
- Time: O(n ∙ min(n,k)), worst case O(n²).
- Space: O(1).
*/
bool containsNearbyDuplicateBrute(vector<int>& nums, int k) {
    int n = nums.size();

    for(int i = 0; i < n; i++) {
        // for (int j = i + 1; j <= min(i+k, n-1); j++)
        for(int j = i + 1; j < n && j <= i + k; j++) {
            if(nums[i] == nums[j])
                return true;
        }
    }

    return false;
}

// Optimal Approach-1 (Using HashSet + Sliding Window): Time Complexity : O(n) __ Space Complexity : O(min(n, k))
/*
>> Optimal — Using Unordered Set (Sliding Window) — Intuition:

Instead of checking the next k elements every time, 
we can maintain a sliding window containing the previous k elements.

As we traverse the array:
• Check whether the current element already exists in the set. 
  If it does, we have found a duplicate within distance k, so return true.
• Otherwise, insert the current element into the set.
• If the window size exceeds k, remove the element that is now outside the window.
This way, the set always contains only the previous k elements, making duplicate checking efficient.

>> Complexity:
- Time: O(n) average — unordered set insertion, lookup and deletion take O(1) on average.
- Space: O(min(n,k)) — the set stores at most k elements.

Important edge case: If k == 0, no two distinct indices can satisfy the condition. 
The above code also handles this correctly: it inserts the current element and immediately removes it.
*/
bool containsNearbyDuplicateSet(vector<int>& nums, int k) {
    unordered_set<int> st;

    for (int i = 0; i < nums.size(); i++) {
        if (st.contains(nums[i]))
            return true;
    
        st.insert(nums[i]);

        // remove the element from left end if window size has exceeded length k
        if (st.size() > k)
            st.erase(nums[i-k]);
    }

    return false;
}

// Optimal Approach-2 (Using Map): Time Complexity : O(n) __ Space Complexity : O(n)
/*
>> Optimal — Using Unordered Map — Intuition:

Instead of maintaining a window of elements, we can maintain the last seen index of every element using a hash map.

While traversing the array:
• If the current element already exists in the map, 
  calculate the difference between its current index and its last seen index.
• If the difference is at most k, return true.
• Otherwise, update its last seen index to the current index.

>> Complexity:
- Time: O(n) average.
- Space: O(n) — the map can store every distinct element.
*/
bool containsNearbyDuplicate(vector<int>& nums, int k) {
    unordered_map<int, int> mp;

    for (int i = 0; i < nums.size(); i++) {
        // if curr element already exists in map, return true if curr index - last_seen_index <= k

        // if(mp.find(nums[i]) != mp.end()) {
        //     if(i - mp[nums[i]] <= k)
        //         return true;
        // }
        
        if (mp.contains(nums[i]) && (i - mp[nums[i]]) <= k) 
            return true;

        mp[nums[i]] = i;            // insert/update the index value of current element in map
    }
    
    return false;
}

int main() {
    return 0;
}