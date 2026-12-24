/*
Leetcode - 1732. Find the Highest Altitude : Easy

There is a biker going on a road trip. The road trip consists of n + 1 points at various altitudes. 
The biker starts his trip on point 0 with altitude equal 0.

You are given an integer array gain of length n 
where gain[i] is the net gain in altitude between points i​​​​​​ and i + 1 for all (0 <= i < n). 
Return the highest altitude of a point.


Examples :-

Input: gain = [-5,1,5,0,-7] __ Output: 1
Explanation: The altitudes are [0,-5,-4,1,1,-6]. The highest is 1.

Input: gain = [-4,-3,-2,-1,4,3,2] __ Output: 0
Explanation: The altitudes are [0,-4,-7,-9,-10,-6,-3,-1]. The highest is 0.

Constraints :-
• n == gain.length
• 1 <= n <= 100
• -100 <= gain[i] <= 100
*/

#include <bits/stdc++.h>
using namespace std;

/*
>> Approach: Prefix Sum — Intuition

We are given an array gain, where gain[i] represents the net altitude change between two consecutive points.
We start at altitude 0.
To find the highest altitude, we simply need to calculate the running sum of gain and 
keep track of the maximum altitude reached.

Why prefix sum?
Because the altitude at any point is the sum of all the gains encountered so far.
altitude[i] = gain[0] + gain[1] + ... + gain[i-1]

>> Complexity Analysis
- Time Complexity: O(n) — Single traversal of the array.
- Space Complexity: O(1) — Only two variables are used.
*/

int largestAltitude(vector<int>& gain) {
    int altitude = 0;
    int maxAltitude = 0;

    for(int i = 0; i < gain.size(); i++) {
        altitude += gain[i];
        maxAltitude = max(maxAltitude, altitude);
    }

    return maxAltitude;
}

int main() {
    return 0;
}