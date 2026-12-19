/*
Problem — Merge Two Sorted Arrays Without Extra Space

Given two sorted arrays a and b, merge them such that:
• a contains the smallest n elements.
• b contains the remaining largest m elements.
• Both arrays must remain sorted.
• No extra space should be used.
*/

/*
GFG - Merge Without Extra Space : Medium

Given two sorted arrays a[] and b[] of size n and m respectively, 
the task is to merge them in sorted order without using any extra space. 
Modify a[] so that it contains the first n elements and modify b[] so that it contains the last m elements.

Examples :-

Input: a[] = [2, 4, 7, 10], b[] = [2, 3]
Output: a[] = [2, 2, 3, 4], b[] = [7, 10]
Explanation: After merging the two non-decreasing arrays, we get, [2, 2, 3, 4, 7, 10]

Input: a[] = [1, 5, 9, 10, 15, 20], b[] = [2, 3, 8, 13]
Output: a[] = [1, 2, 3, 5, 8, 9], b[] = [10, 13, 15, 20]
Explanation: After merging two sorted arrays we get [1, 2, 3, 5, 8, 9, 10, 13, 15, 20].

Input: a[] = [0, 1], b[] = [2, 3]
Output: a[] = [0, 1], b[] = [2, 3]
Explanation: After merging two sorted arrays we get [0, 1, 2, 3].

Constraints :-
• 1 ≤ a.size(), b.size() ≤ 10^5
• 0 ≤ a[i], b[i] ≤ 10^7
*/

#include <bits/stdc++.h>
using namespace std;

// Brute Force Approach (Using temp array): Time Complexity : O(2 * (n + m)) __ Space Complexity : O(n + m)
/*
>> Brute Force – Using Temporary Array

Since both arrays are already sorted, we can use two pointers to merge them into a temporary array in sorted order.
Once merged, copy the first n elements back into a[] and the remaining m elements into b[].

But, this can not be considered a valid solution for this problem because 
the question explicitly requires us to merge the arrays without using extra space. 
And, here, we are using a temporary array of size n + m.

>> Complexity:
- Time: O(n + m)
  Both arrays are traversed twice 
    – Once to build the temporary merged array, and again
    – to copy the merged elements back to original arrays.
- Auxiliary Space: O(n + m)
*/
void mergeArrays(vector<int>& a, vector<int>& b) {
    int n = a.size(), m = b.size();

    vector<int> temp(n + m);
    int left = 0, right = 0, ind = 0;

    // Merge both sorted arrays

    while (left < n && right < m) {
        // if (a[left] <= b[right]) 
        //     temp[ind++] = a[left++];
        // else 
        //     temp[ind++] = b[right++];

        temp[ind++] = (a[left] <= b[right]) ? a[left++] : b[right++];
    }

    while (left < n)
        temp[ind++] = a[left++];

    while (right < m)
        temp[ind++] = b[right++];

    // Copy back into original arrays
    for (int i = 0; i < n + m; i++) {
        if (i < n) 
            a[i] = temp[i];
        else 
            b[i - n] = temp[i];
    }
}

// Optimal Approach (Two Pointers + Sorting): Time Complexity : O(min(n, m) + n log n + m log m) __ Space Complexity : O(1)
/*
>> Intuition – Two Pointers + Sorting

We need to arrange the elements such that all smaller elements are in a[] and all larger elements are in b[].

Since both arrays are sorted, the elements that are most likely to be misplaced are 
the largest element of a[] and the smallest element of b[].

So, we place left at the end of array `a[]` (n-1) and right at the beginning of array `b[]` (0).

Now, we compare these two elements. 
If a[left] > b[right], it means a larger element is sitting in a[], while a smaller element is sitting in b[]. 
They are on the wrong sides, so we swap them.

After swapping, we move left inwards (left--) and right outwards (right++) to examine the next pair of elements.

We keep doing this until a[left] is no longer greater than b[right]. 
At that point, the largest remaining element in a[] is already smaller than or equal to the smallest remaining element in b[]. 
Since both arrays are sorted, the elements are now correctly partitioned, and no more swaps are needed.

However, swapping may disturb the sorted order within each array, so we sort both arrays individually at the end.

>> Complexity Analysis

-> Time Complexity: O(min(n,m) + n log n + m log m)
    - Two-pointer traversal: O(min(n,m)), since both pointers move one position per iteration, 
      and the loop can execute at most min(n, m) times.
    - Sorting a[]: O(n log n).
    - Sorting b[]: O(m log m).

-> Space Complexity: O(1) auxiliary space, assuming the usual in-place sorting convention.
*/
void mergeArrays(vector<int>& a, vector<int>& b) {
    int n = a.size(), m = b.size();
    
    int left = n - 1, right = 0;
    
    while (left >= 0 && right < m) {
        if (a[left] > b[right]) {
            swap(a[left], b[right]);
            left--, right++;
        }
        else 
            break;
    }
    
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
}

// Optimal Approach 2 (Using Gap Method): Time Complexity : O() __ Space Complexity : O(1)
/*
>> Gap Method (Shell Sort Technique) — Intuition

We need to merge two sorted arrays without using extra space, 
such that the smallest n elements end up in a[] and the remaining m elements end up in b[].

The idea is to treat both arrays as one virtual array of length n + m, without actually combining them.

Imagine placing arr1 followed by arr2:
Virtual array: arr1[0]    arr1[1]    arr1[2]    ...    arr1[n]    arr2[0]    arr2[1]    ...    arr2[m] 

Now, think about how we could sort this virtual array without using another array.
Instead of comparing adjacent elements, we start by comparing elements that are far apart. 
We call this distance the gap.

Initially, the gap is set to: gap = ceil( (n + m) / 2)

We place two pointers, left and right, at a distance of gap from each other. 
We compare the elements at these positions:
- If the element at left is greater than the element at right, we swap them.
- Otherwise, we leave them as they are.

We keep moving both pointers one position forward, maintaining the same gap, 
and continue comparing pairs until right reaches the end of the virtual array.

-> How do we handle elements belonging to different arrays?
Since we are treating both arrays as one virtual array, an index can belong to either arr1 or arr2.
- If both indices belong to arr1, compare elements within arr1.
- If both belong to arr2, compare elements within arr2.
- If left belongs to arr1 and right belongs to arr2, compare elements across the two arrays.

After completing one pass, we reduce the gap to half (rounded up) and repeat the comparisons.
i.e., new gap becomes: gap = ceil(gap / 2)

This gradually brings elements closer to their correct positions. 
As the gap decreases, we compare increasingly closer elements, eventually reaching a gap of 1. 
This final pass compares adjacent elements in the virtual array and ensures the entire sequence is sorted.

Once the virtual sequence is sorted, the first n elements are in arr1 and 
the remaining m elements are in arr2 — exactly what we wanted.

-> Why do we have if (gap == 1) break?
We need to process the virtual array with gap = 1 at least once, 
because this is the final pass that compares adjacent elements and completes the sorting.
That's why we don't make the outer loop condition while (gap != 1), as that would skip the final pass.
Instead, after completing a pass, we check whether gap == 1. 
If it is, we break out of the loop rather than calculating the next gap.
This is necessary because calculating ceil(gap / 2) when gap = 1 would give us 1 again, causing an infinite loop.

>> Complexity Analysis

-> Time Complexity: O( (n+m) log (n+m) )
Let N = n + m.
- The gap starts at approximately `N/2` and keeps reducing by half, so there are O(log N) passes.
- In each pass, the two pointers traverse the virtual array, performing at most O(N) comparisons.
Therefore: O(N) × O(log N) = O(N log N)
                           = O( (n+m) log (n+m) )

-> Space Complexity: O(1)
We only use a few variables (left, right, gap) and perform swaps directly in the original arrays. 
No extra array is created.
*/

void swapIfGreater(vector<int>& arr1, vector<int>& arr2, int ind1, int ind2) {
    if (arr1[ind1] > arr2[ind2]) 
        swap(arr1[ind1], arr2[ind2]);
}

void mergeArraysGapMethod(vector<int>& arr1, vector<int>& arr2) {
    int n = arr1.size(), m = arr2.size();
    int len = m + n;
    
    int gap = (len / 2) + (len % 2);      // gap = ceil(len/2)
    
    while (gap > 0) {
        int left = 0, right = left + gap;
        
        while (right < len) {
            // left in arr1, right in arr2
            if (left < n && right >= n) {
                // `right - n` since the actual index in arr2 will be `right - n`
                swapIfGreater(arr1, arr2, left, right - n);
            } 
            // both left and right in arr2
            else if (left >= n) {
                swapIfGreater(arr2, arr2, left - n, right - n);
            } 
            // both left and right in arr1
            else {
                swapIfGreater(arr1, arr1, left, right);
            }
            
            left++, right++;
        }
        
        // break if gap == 1, otherwise ceil(gap/2) would give 1 again and this will became a infinte loop
        if (gap == 1) 
            break;    
            
        gap = (gap / 2) + (gap % 2);
    }
}

// ------------------------------------------------------------------------------------------------------------------
// Leetcode Variant
/*
Leetcode - 88. Merge Sorted Array : Easy

You are given two integer arrays nums1 and nums2, sorted in non-decreasing order, and two integers m and n, 
representing the number of elements in nums1 and nums2 respectively.

Merge nums1 and nums2 into a single array sorted in non-decreasing order.

The final sorted array should not be returned by the function, but instead be stored inside the array nums1. 
To accommodate this, nums1 has a length of m + n, where the first m elements denote the elements that should be merged, 
and the last n elements are set to 0 and should be ignored. nums2 has a length of n.

Examples :-

Input: nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3
Output: [1,2,2,3,5,6]
Explanation: The arrays we are merging are [1,2,3] and [2,5,6].
The result of the merge is [1,2,2,3,5,6] with the underlined elements coming from nums1.

Input: nums1 = [1], m = 1, nums2 = [], n = 0
Output: [1]
Explanation: The arrays we are merging are [1] and [].
The result of the merge is [1].

Input: nums1 = [0], m = 0, nums2 = [1], n = 1
Output: [1]
Explanation: The arrays we are merging are [] and [1].
The result of the merge is [1].
Note that because m = 0, there are no elements in nums1. The 0 is only there to ensure the merge result can fit in nums1.
 
Constraints :-
• nums1.length == m + n
• nums2.length == n
• 0 <= m, n <= 200
• 1 <= m + n <= 200
• -10^9 <= nums1[i], nums2[j] <= 10^9

Follow up: Can you come up with an algorithm that runs in O(m + n) time?
*/

// Brute Force (Append and Sort): Time Complexity : O( (m+n) log (m+n) ) __ Space Complexity : O(1)
/*
>> Intuition
Since nums1 already has enough space, we can simply place all elements of nums2 at the end of nums1 
and sort the entire array.

>> Complexity:
- Time: O((m+n) log(m+n))
- Space: O(1) auxiliary space (usual in-place sorting convention).
*/
void mergeBrute(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    for(int i = 0; i < n; i++) {
        nums1[m + i] = nums2[i];
    }

    sort(nums1.begin(), nums1.end());
}

// Better Approach (Temporary Array + Two Pointers): Time Complexity : O(m + n) __ Space Complexity : O(m + n)
/*
>> Intuition
Since both arrays are already sorted, we can use two pointers to compare their current elements and 
place the smaller one into a temporary array.
Once one array is exhausted, we simply copy the remaining elements of the other array. 
Finally, copy the merged result back into nums1.

>> Complexity:
- Time: O(m+n)
- Space: O(m+n) for the temporary array.
*/
void mergeBetter(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    vector<int> temp;

    int i = 0, j = 0;

    while(i < m && j < n) {
        if(nums1[i] <= nums2[j]) {
            temp.push_back(nums1[i]);
            i++;
        }
        else {
            temp.push_back(nums2[j]);
            j++;
        }
    }

    while(i < m) {
        temp.push_back(nums1[i]);
        i++;
    }

    while(j < n) {
        temp.push_back(nums2[j]);
        j++;
    }

    for(int k = 0; k < m + n; k++) {
        nums1[k] = temp[k];
    }
}

// Optimal Approach (Three Pointers (In-place)): Time Complexity : O(m + n) __ Space Complexity : O(1)
/*
>> Optimal Approach — Three Pointers (In-place) — Intuition

In the previous approach, we used an extra array to store the merged result. But do we actually need one?
Notice that nums1 already has enough space at the end to accommodate all elements of nums2.
The problem with merging from the beginning is that we might overwrite elements of nums1 that we haven't processed yet.

Instead, we can merge from the end.

Since both arrays are sorted, their largest elements are at their respective ends. So, we use three pointers:
• i = m - 1: Points to the last valid element of nums1.
• j = n - 1: Points to the last element of nums2.
• k = m + n - 1: Points to the last position of nums1, where we place the next largest element.

We compare nums1[i] and nums2[j] and place the larger one at nums1[k].

After placing an element, we move the corresponding read pointer (i or j) backwards, 
and also move the write pointer k backwards.

We continue until all elements of nums2 have been placed. 
If elements of nums1 remain, they are already in their correct positions, so no further work is required.

>> Complexity:
- Time: O(m + n) — each element is processed at most once.
- Space: O(1) — merging is done directly inside nums1
*/

// My Implementation
void merge1(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    int k = nums1.size() - 1;
    int left = m - 1, right = n - 1;

    while (k >= 0) {
        if (left >= 0 && right >= 0) {
            if (nums1[left] > nums2[right])
                nums1[k--] = nums1[left--];
            else
                nums1[k--] = nums2[right--];
        } 
        else if (right >= 0) {
            nums1[k--] = nums2[right--];
        }
        else {
            break;
        }
    }
}

// Concise Implementation
void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
    int i = m - 1, j = n - 1;
    int k = m + n - 1;

    while (j >= 0) {
        if (i >= 0 && nums1[i] > nums2[j]) {
            nums1[k] = nums1[i];
            i--;
        }
        else {
            nums1[k] = nums2[j];
            j--;
        }
        k--;
    }
}

int main() {
    return 0;
}