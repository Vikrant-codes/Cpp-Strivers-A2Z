/*
Leetcode - 493. Reverse Pairs : Hard

Given an integer array nums, return the number of reverse pairs in the array.

A reverse pair is a pair (i, j) where:
• 0 <= i < j < nums.length and
• nums[i] > 2 * nums[j].

Examples :-

Input: nums = [1,3,2,3,1] __ Output: 2
Explanation: The reverse pairs are:
(1, 4) --> nums[1] = 3, nums[4] = 1, 3 > 2 * 1
(3, 4) --> nums[3] = 3, nums[4] = 1, 3 > 2 * 1

Input: nums = [2,4,3,5,1] __ Output: 3
Explanation: The reverse pairs are:
(1, 4) --> nums[1] = 4, nums[4] = 1, 4 > 2 * 1
(2, 4) --> nums[2] = 3, nums[4] = 1, 3 > 2 * 1
(3, 4) --> nums[3] = 5, nums[4] = 1, 5 > 2 * 1

Constraints :-
• 1 <= nums.length <= 5 * 10^4
• -2^31 <= nums[i] <= 2^31 - 1
*/

#include <bits/stdc++.h>
using namespace std;

// Brute Force Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
int reversePairsBrute(vector<int> nums) {
    int n = nums.size();
    int count = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[i] > 2 * nums[j])
                count++;
        }
    }

    return count;
}

// Optimal Approach (Using Merge Sort): Time Complexity : O(2n log n) __ Space Complexity : O(n)
/*
>> Intuition

Similar to the Count Inversions problem, we use Merge Sort to count pairs efficiently.
We divide the array into two halves and recursively count the reverse pairs within each half.
After that, we need to count the cross pairs — pairs where the first element belongs to the left half and 
the second belongs to the right half.
But there's an important difference from Count Inversions.

In Count Inversions, we could count pairs directly during the merge step because the condition was simply: nums[i] > nums[j]
However, here the condition is: nums[i] > 2 × nums[j]

We shouldn't count these pairs directly during merging. 
If we move a pointer based on the merge comparison, we might miss potential reverse pairs 
because the conditions for counting and sorting are different.
Ex- consider counting and merging for the halves -- [3, 5, 7] and [2, 3].
So, we perform a separate counting step before merging the two halves.

>> Counting Cross Pairs – Two Pointers

After recursively sorting both halves, we have:
• Left half: [low ... mid]
• Right half: [mid + 1 ... high]

We need to count pairs satisfying: i < j and (arr[i] > 2 * arr[j])
Since both halves are sorted, we can use two pointers.

1. Take a pointer i and iterate through the left half.
2. Maintain another pointer j, initially at mid + 1 (beginning of the right half).
3. For every arr[i], move j forward while: arr[i] > 2 * arr[j]
4. Once this condition becomes false, j points to the first element in the right half 
   that does not form a reverse pair with arr[i].
   Since the right half is sorted, every element before j in the right half forms a reverse pair with arr[i].
5. Therefore, the number of reverse pairs for the current arr[i] is: ` j - (mid + 1)`
6. Add this to the count and move to the next element in the left half.

-> Why don't we reset j for every i?
Because the left half is sorted in ascending order. 
As arr[i] increases, elements in the right half that satisfied the condition previously will continue to satisfy it.
So j never needs to move backwards. Both pointers together traverse their respective halves at most once.

>> Complexity Analysis
-> Time: O(2n log n)
  • Merge Sort has O(log n) levels.
  • At each level, counting cross pairs and merging take O(n) + O(n) = O(2n) total.

-> Space: O(n) for the temporary merge array, plus O(log n) recursion stack.
*/

void merge(vector<int>& nums, int low, int mid, int high) {
    vector<int> temp;

    int i = low, j = mid + 1;
    
    while (i <= mid && j <= high) {
        if (nums[i] <= nums[j])
            temp.push_back(nums[i++]);
        else
            temp.push_back(nums[j++]);
    }
    
    while (i <= mid)
        temp.push_back(nums[i++]);
    
    while (j <= high)
        temp.push_back(nums[j++]);

    for (int k = low; k <= high; k++)
        nums[k] = temp[k - low];
}

// counts cross reverse pairs using the two sorted halves.
int countPairs(vector<int>& nums, int low, int mid, int high) {
    int cnt = 0;
    int j = mid + 1;
    
    for (int i = low; i <= mid; i++) {
        while (j <= high && 1LL * nums[i] > 2LL * nums[j]) 
            j++;
        
        cnt += j - (mid + 1);
    }

    return cnt;
}

int mergeSort(vector<int>& nums, int low, int high) {
    if (low >= high) {
        return 0;
    }

    int cnt = 0;
    int mid = low + (high - low) / 2;
    
    cnt += mergeSort(nums, low, mid);
    cnt += mergeSort(nums, mid + 1, high);
    cnt += countPairs(nums, low, mid, high);
    
    merge(nums, low, mid, high);
    
    return cnt;
}

int reversePairs(vector<int>& nums) {
    return mergeSort(nums, 0, nums.size() - 1);
}

int main() {
    return 0;
}