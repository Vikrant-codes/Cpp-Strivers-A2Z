/*
Leetcode - 1358. Number of Substrings Containing All Three Characters : Medium

Given a string s consisting only of characters a, b and c.
Return the number of substrings containing at least one occurrence of all these characters a, b and c.

Examples :-

Input: s = "abcabc" __ Output: 10
Explanation: The substrings containing at least one occurrence of the characters a, b and c are "abc", 
"abca", "abcab", "abcabc", "bca", "bcab", "bcabc", "cab", "cabc" and "abc" (again). 

Input: s = "aaacb" __ Output: 3
Explanation: The substrings containing at least one occurrence of the characters a, b and c are "aaacb", "aacb" and "acb". 

Input: s = "abc" __ Output: 1

Constraints :-
• 3 <= s.length <= 5 x 10^4
• s only consists of 'a', 'b' or 'c' characters.
*/

#include<bits/stdc++.h>
using namespace std;

// Brute Force Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
>> Brute Force — Generate all substrings
- Consider every possible starting index i.
- Extend the substring by moving j towards the right.
- Maintain a hash array to track whether 'a', 'b', and 'c' have appeared in the current substring.
- Whenever all three characters are present, increment the answer.
*/
int numberOfSubstringsBrute(string s) {
    int n = s.length();
    int cnt = 0;

    for (int i = 0; i < n; i++) {
        vector<int> hash = {0, 0, 0};

        for (int j = i; j < n; j++) {
            hash[s[j] - 'a'] = 1;

            if (hash[0] + hash[1] + hash[2] == 3)
                cnt++;
        }
    }

    return cnt;
}

// Optimized Brute Force: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
>> Optimized Brute Force
We can optimize the previous approach by making one important observation.
Suppose we have fixed the starting index i, and while extending the substring, 
we reach an index j where all three characters have appeared.
Since s[i ... j] already contains all three characters, 
every substring obtained by extending it further will also contain all three characters.
Therefore, instead of incrementing cnt one by one, we can directly add: (n - j)
And then break, because we have already counted all valid substrings starting at i.

>> Complexity:
- Time: O(n²) worst case.
- Auxiliary Space: O(1).
The worst-case time complexity remains O(n²), but we avoid unnecessary iterations once a valid substring is found.
*/
int numberOfSubstringsBetter(string s) {
    int n = s.length();
    int cnt = 0;

    for (int i = 0; i < n; i++) {
        vector<int> hash = {0, 0, 0};

        for (int j = i; j < n; j++) {
            hash[s[j] - 'a'] = 1;

            if (hash[0] + hash[1] + hash[2] == 3) {
                cnt += (n - j);
                break;
            }
        }
    }

    return cnt;
}

// Sliding Window Approach: Time Complexity : O(2n) __ Space Complexity : O(1)
/*
>> Intuition

Instead of generating every possible substring, we can use a sliding window.
Maintain a window [i, j] and a frequency array to track the occurrences of 'a', 'b', and 'c'.
1. Expand the window by moving j towards the right.
2. Update the frequency of s[j].
3. Whenever the window contains all three characters, it becomes valid.
4. Now, count all the valid substrings that can be formed using the current starting index i.

Here's the important observation:
Suppose the current window [i, j] contains all three characters.
Then all these substrings are also valid:
s[i ... j]
s[i ... j+1]
s[i ... j+2]
...
s[i ... n-1]

So, we can directly add: (n - j)
After counting these substrings, shrink the window from the left by removing s[i].
We continue shrinking as long as the window remains valid, counting the valid substrings for each starting position.

>> Complexity:
- Time: O(2n). Both pointers traverse the string at most once.
- Auxiliary Space: O(1).
*/
int numberOfSubstringsSliding(string s) {
    vector<int> freq(3, 0);

    int n = s.length();
    int i = 0;
    int ans = 0;

    for (int j = 0; j < n; j++) {
        freq[s[j] - 'a']++;

        while (freq[0] > 0 && freq[1] > 0 && freq[2] > 0) {
            ans += (n - j);

            freq[s[i] - 'a']--;
            i++;
        }
    }

    return ans;
}

// Optimal Approach — Last Seen Index: Time Complexity : O(n) __ Space Complexity : O(1)
/*
>> Optimal Approach — Last Seen Index

Instead of fixing the starting index and finding valid ending indices, we do the opposite: 
iterate over every index and count how many valid substrings end at that index.

To do this, maintain a lastSeen array that stores the most recent index of each character:
- lastSeen[0] → last occurrence of 'a'
- lastSeen[1] → last occurrence of 'b'
- lastSeen[2] → last occurrence of 'c'
Initially, all three are -1.

-> How do we count the substrings?
As we iterate through the string:
1. Update the last seen index of the current character.
2. Check whether we have encountered all three characters (i.e. none of the lastSeen values is -1).
3. If all three characters have appeared, find the minimum of their last seen indices.

-> Why the minimum?
Suppose we are currently at index 5, and:
lastSeen['a'] = 2
lastSeen['b'] = 4
lastSeen['c'] = 5

For a substring ending at index 5 to contain all three characters, 
its starting index must be at or before the last seen occurrence of each character.
Therefore, the possible starting indices are: 0, 1, 2
There are 3 valid substrings ending at index 5.

So, the number of valid substrings ending at the current index is: min(lastSeen[0], lastSeen[1], lastSeen[2]) + 1
We repeat this for every index and accumulate the count.

-> Why can we skip the validity check?
Notice that initially all lastSeen values are -1.
Until all three characters have appeared, at least one of the values will remain -1.
Since -1 is smaller than every valid index, the minimum will also be -1.
Therefore: mini + 1= -1 + 1 = 0

In other words, whenever we haven't encountered all three characters yet, 
adding mini + 1 automatically adds zero to our answer.

Once all three characters have appeared, the minimum becomes a valid index, 
and mini + 1 gives us the correct number of valid substrings.

So we can eliminate the if condition and directly calculate the minimum at every index.

>> Complexity:
- Time: O(n) — we iterate through the string once.
- Auxiliary Space: O(1) — we maintain only three last-seen indices.
*/
int numberOfSubstrings(string s) {
    int n = s.size();

    vector<int> lastSeen(3, -1);
    int ans = 0;

    for (int i = 0; i < n; i++) {
        lastSeen[s[i] - 'a'] = i;

        // if (lastSeen[0] != -1 && lastSeen[1] != -1 && lastSeen[2] != -1) {
        //     int mini = min({lastSeen[0], lastSeen[1], lastSeen[2]});
        //     ans += mini + 1;
        // }

        // we can skip the valid check, since min will remain -1, and adding (-1 + 1) to cnt would be adding 0
        int mini = min({lastSeen[0], lastSeen[1], lastSeen[2]});
        ans += mini + 1;
    }

    return ans;
}

int main() {
    return 0;
}