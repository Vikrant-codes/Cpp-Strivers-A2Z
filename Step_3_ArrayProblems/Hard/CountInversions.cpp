/*
TUF - 131. Count Inversions : Hard

Given an integer array nums. Return the number of inversions in the array.
Two elements a[i] and a[j] form an inversion if a[i] > a[j] and i < j.

— It indicates how close an array is to being sorted.
— A sorted array has an inversion count of 0.
— An array sorted in descending order has maximum inversion.

Examples :-

Input: nums = [2, 3, 7, 1, 3, 5] __ Output: 5
Explanation:
The responsible indexes are:
nums[0], nums[3], values: 2 > 1 & indexes: 0 < 3
nums[1], nums[3], values: 3 > 1 & indexes: 1 < 3
nums[2], nums[3], values: 7 > 1 & indexes: 2 < 3
nums[2], nums[4], values: 7 > 3 & indexes: 2 < 4
nums[2], nums[5], values: 7 > 5 & indexes: 2 < 5

Input: nums = [-10, -5, 6, 11, 15, 17] __ Output: 0
Explanation:
nums is sorted, hence no inversions present.

Constraints :-
• 1 <= nums.length <= 10^5
• -10^5 <= nums[i] <= 10^5
*/

#include <bits/stdc++.h>
using namespace std;

/*
Problem: Count the number of pairs (i, j) such that: `i < j` and `nums[i] > nums[j]`
An inversion basically means a larger element appears before a smaller element.
*/

// Brute Force: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
Intuition: 
Iterate over all possible pairs (i, j) where i < j. 
If nums[i] > nums[j], we found an inversion, so increment the count.

>> Complexity:
- Time: O(n²) — checking every pair.
- Space: O(1).
*/ 
long long countInversionsBrute(vector<int>& nums) {
    int n = nums.size();
    long long cnt = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[i] > nums[j])
                cnt++;
        }
    }

    return cnt;
}

// Optimal Approach (Using Merge Sort): Time Complexity : O(n log n) __ Space Complexity : O(1)
/*
>> Intuition

-> First, why Merge Sort?
The key is to count inversions without checking every pair individually.

Think about what happens when we divide the array into two halves:
- Inversions entirely within the left half.
- Inversions entirely within the right half.
- Inversions where the first element is in the left half and the second is in the right half.

We can recursively count the first two types by sorting each half using the merge-sort.

-> How do we count cross inversions?

Suppose the two sorted halves are:
Left:  [2, 4, 6]
Right: [1, 5, 7]

During merging, compare the elements at the current pointers.
initially, pointer i and j are at start of the two halves. so one pointer is at '2', and another at '1'. 

— 2 > 1: This means 2 and every element after it in the left half (4, 6) are greater than 1.
• So we have 3 inversions: (2,1), (4,1), (6,1).
• Add `leftSize - i` to the count.
• Move the right pointer forward.

Why can we count them together?
Because the left half is sorted. If its current element is greater than the right element, 
every element after it in the left half must also be greater.

- 2 < 5: No cross inversion with 5, so take 2 into the merged array.
- Continue the merge in the same way.

This is the important observation: 
the sorted halves allow us to count multiple cross inversions in O(1), rather than checking every pair.

>> Complexity:
- Time: O(n log n) — merge sort has O(log n) levels, and merging across each level takes O(n).
- Auxiliary space: O(n) — temporary array used during merging.
*/

long long merge(vector<int>& arr, int low, int mid, int high) {
    vector<int> temp;
    int i = low, j = mid + 1;
    long long cnt = 0;

    while (i <= mid && j <= high) {
        if (arr[i] <= arr[j]) {
            temp.push_back(arr[i]);
            i++;
        }
        else {
            temp.push_back(arr[j]);
            cnt += (mid - i + 1);
            j++;
        }
    }

    while (i <= mid) {
        temp.push_back(arr[i++]);
    }

    while (j <= high) {
        temp.push_back(arr[j++]);
    }

    for (int k = low; k <= high; k++) {
        arr[k] = temp[k - low];
    }

    return cnt;
}

long long mergeSort(vector<int>& arr, int low, int high) {
    if (low >= high)
        return 0;

    int mid = low + (high - low) / 2;

    long long cnt = 0;

    cnt += mergeSort(arr, low, mid);
    cnt += mergeSort(arr, mid + 1, high);
    cnt += merge(arr, low, mid, high);

    return cnt;
}

long long countInversions(vector<int>& arr) {
    return mergeSort(arr, 0, arr.size() - 1);
}

int main() {
    return 0;
}