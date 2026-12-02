/*
Leetcode - 424. Longest Repeating Character Replacement : Medium

You are given a string s and an integer k. 
You can choose any character of the string and change it to any other uppercase English character. 
You can perform this operation at most k times.

Return the length of the longest substring containing the same letter you can get after performing the above operations.

Examples :-

Input: s = "ABAB", k = 2
Output: 4
Explanation: Replace the two 'A's with two 'B's or vice versa.

Input: s = "AABABBA", k = 1
Output: 4
Explanation: Replace the one 'A' in the middle with 'B' and form "AABBBBA".
The substring "BBBB" has the longest repeating letters, which is 4.
There may exists other ways to achieve this answer too.

Constraints :-
• 1 <= s.length <= 10^5
• s consists of only uppercase English letters.
• 0 <= k <= s.length
*/

#include <bits/stdc++.h>
using namespace std;

/*
>> Simplified problem statement
Given a string s containing uppercase English letters and an integer k, 
we can replace at most k characters with any other uppercase letter.
We need to find the length of the longest substring that can be converted into a substring 
containing only one repeating character using at most k replacements.
*/

// Brute Force Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
>> Brute Force — Generate all substrings: Core intuition

The key observation is that, for any substring, 
we should try to convert all its characters into the character that occurs the most frequently.

For example:
Substring = "AABCAB"
A -> 3 times
B -> 2 times
C -> 1 time
Since A occurs the most, we should convert all the other characters (BCB) into A.
That requires 3 replacements.

So, instead of actually trying different replacements, we can calculate the number of changes required using:
Changes required = Substring length - Maximum frequency
For "AABCAB": 6 - 3 = 3 changes

Now, how do we use this observation?
We generate all possible substrings and maintain their character frequencies.
For every substring:
1. Update the frequency of the newly added character.
2. Maintain maxFreq, which stores the maximum frequency of any character in the current substring.
3. Calculate the required changes: changes = substring length - maxFreq
4. If changes <= k, the substring is valid, so update maxLen.
5. Otherwise, break.

Why can we break?
For a fixed starting index i, as we extend the substring, its length increases by one.
The maximum frequency can increase by at most one because we add only one character.
Therefore, the number of required changes (length - maxFreq) can never decrease. 
Once it exceeds k, extending the substring further cannot make it valid again.

>> Complexity:
- Time: O(n²), since updating the maximum frequency takes O(1).
- Auxiliary Space: O(26) = O(1), for the frequency array.
*/
int characterReplacementBrute(string s, int k) {
    int n = s.length();
    int maxLen = 0;

    for (int i = 0; i < n; i++) {
        vector<int> freq(26, 0);
        int maxFreq = 0;

        for (int j = i; j < n; j++) {
            freq[s[j] - 'A']++;
            maxFreq = max(maxFreq, freq[s[j] - 'A']);

            int changes = (j - i + 1) - maxFreq;

            if (changes <= k) 
                maxLen = max(maxLen, (j - i + 1));
            else 
                break;
        }
    }

    return maxLen;
}

// Sliding Window — My Approach: Time Complexity : O(26 × n) __ Space Complexity : O(1)
/*
>> Core intuition:
We want to maintain a window in which we can make all characters equal using at most k replacements.
The key observation is that we should always try to convert all characters into the character 
that occurs the maximum number of times in the current window.

We can use sliding window approach using two pointers `l` and `r`.
We move `r` ahead and consider that character and update its frequency in the frequency array.
Now, we need to check if the current window is valid or not. 
To do so, we need to count how many changes are required to make the window contain same character,
and we use a helper method `countFreqOtherThanMax` to do so.

We want to convert all characters into the character that occurs the maximum number of times in the current window.
To do so, the required changes will be equal to the count of all those characters.
So, we need to count the frequency of characters other than the maximum frequency.

If the window is invalid, we can shrink the window by moving l and decrementing frequency of character at l.
Now, we can either shrink the window all the way till it becomes valid again.. 
or, we can simply maintain a fixed sized window of the previous maxLen and expand only when a valid window is again found.

>> Complexity:
- Time: O(26 × N) = O(N), because we scan the 26-sized frequency array for every expansion.
- Auxiliary Space: O(26) = O(1).
*/
int countFreqOtherThanMax(vector<int>& freq) {
    int cnt = 0;
    int maxFreq = 0;
    for (int x: freq) {
        maxFreq = max(maxFreq, x);
        cnt += x;
    }
    cnt -= maxFreq;
    return cnt;
}

int characterReplacementMy(string s, int k) {
    int n = s.length();
    int maxLen = 0;
    int l = 0, r = 0;
    vector<int> freq(26);

    while (r < n) {
        freq[s[r]-'A']++;

        if (countFreqOtherThanMax(freq) > k) {
            freq[s[l]-'A']--;
            l++;
        }

        maxLen = max(maxLen, r - l + 1);
        r++;
    }

    return maxLen;
}

// Striver's Approach (Sliding Window): Time Complexity : O(26 × n) __ Space Complexity : O(1)
/*
>> Sliding Window — Maintaining maxFreq

We use the same observation:
Changes required = Window length - Maximum frequency
But instead of calculating the changes required by scanning the entire frequency array every time, 
we maintain maxFreq separately.

1. Expand the window by moving r and increment the frequency of the current character.
2. Update maxFreq if the frequency of this character becomes greater than the previous maximum.
3. Check whether the number of required replacements(= Window length - Maximum frequency) exceeds k.
4. If the window is invalid, shrink it by moving l forward.
5. Since removing a character might affect the maximum frequency, recalculate maxFreq by scanning the frequency array.
6. Continue shrinking until the window becomes valid.
7. Update maxLen.

>> Code observation
maxFreq = max(maxFreq, freq[s[r]-'A']);
We only need to check the frequency of the newly added character because all other character 
frequencies remain unchanged when expanding the window.

However, when shrinking the window, we might remove an occurrence of the most frequent character. 
Therefore, this implementation recalculates maxFreq by scanning all 26 frequencies.

Complexity
- Time: O(26 × n) = O(n). Each character enters and leaves the window at most once, and recalculating maxFreq takes O(26).
- Auxiliary Space: O(26) = O(1).
*/
int characterReplacement(string s, int k) {
    int n = s.length();
    int maxLen = 0, maxFreq = 0;
    vector<int> freq(26, 0);
    int l = 0, r = 0;

    while (r < n) {
        freq[s[r]-'A']++;
        maxFreq = max(maxFreq, freq[s[r]-'A']);
    
        // changes = length of window - maxFreq in window
        while ( (r - l + 1) - maxFreq > k ) {
            freq[s[l]-'A']--;
    
            // update maxFreq
            maxFreq = 0;
            for (int f : freq)
                maxFreq = max(maxFreq, f);
            
            l++;
        }
    
        maxLen = max(maxLen, r - l + 1);
        r++;
    }
    
    return maxLen;
}

// Optimized Striver's Sliding Window approach: Time Complexity : O(n) __ Space Complexity : O(1)
/*
This approach makes two optimizations over the previous sliding window solution.

1. Shrink the window only once (if instead of while)
In the previous approach, whenever the window became invalid, we kept moving l until the window became valid again.
But we don't actually need to do that.
We are only interested in finding the longest valid window.
Suppose we have already found a valid window of length maxLen.

When we expand r, the window length becomes maxLen + 1.
- If the window is valid, we have found a longer valid window. Update maxLen.
- If it becomes invalid, simply move l once. This brings the window size back to maxLen.

We don't need to shrink it further because we already have a valid window of that length. 
We only care about finding a longer one.

2. Don't recalculate maxFreq when shrinking

The key is to understand how these three values behave:
- Window length: Increases when r moves forward and decreases when l moves forward.
- maxFreq: We only increase it, never decrease it.
- k: Remains constant; it is the maximum number of replacements allowed.
Our validity condition is: Window Length - maxFreq <= k

Now, remember that we are only interested in finding a longer valid window than the one we have already found.

Let's understand why keeping an outdated maxFreq is sufficient.

Consider this:
Suppose:
- maxFreq = 4
- k = 1
- Current window length = 6
Our condition is: 6 - 4 = 2 (> k)
So, the window is considered invalid.

Now suppose we remove an occurrence of the most frequent character while shrinking the window. 
Its actual frequency might decrease from 4 to 3, but we keep maxFreq = 4.

Why can we do that?
Because we don't need to know whether the current window is actually valid. 
We only need to know whether we can potentially find a longer valid window.

Suppose we want to increase our window length from 6 to 7.
Since k = 2, we need a character whose frequency is at least: 7 - 2 = 5
In other words, to support a window of length 7, the maximum frequency must increase from 4 to at least 5.
If the maximum frequency doesn't increase, then: 7 - 4 = 3 > 2
The window will be considered invalid, and we'll move l forward instead of increasing its length.

So, the window can grow beyond its previous maximum length only when maxFreq increases enough to accommodate that growth.
This is why we don't need to decrease maxFreq when shrinking. 
An outdated maximum might make us temporarily consider a window valid, 
but it cannot help us discover a longer window unless the frequency of some character actually increases.

In short:
- window length needs to increase to improve our answer.
- k is fixed.
- Therefore, maxFreq must also increase to accommodate a longer valid window.
- Since maxFreq is only useful to us when it increases, there's no need to decrease or recalculate it when shrinking.

and, just like how we maintain a invalid fixed sized window until it becomes valid again, 
we can also maintain a false maximum-frequency until the maximum frequency is updated to a greater value.

>> Complexity
- Time: O(N) — each character enters and leaves the window at most once. No repeated scan of the 26-sized frequency array.
- Auxiliary Space: O(26) = O(1).
*/
int characterReplacement(string s, int k) {
    int n = s.length();
    int maxLen = 0, maxFreq = 0;
    vector<int> freq(26, 0);
    int l = 0, r = 0;

    while (r < n) {
        freq[s[r]-'A']++;
        maxFreq = max(maxFreq, freq[s[r]-'A']);
    
        // changes = length of window - maxFreq in window
        if ( (r - l + 1) - maxFreq > k ) {
            freq[s[l]-'A']--;
            l++;
        }
    
        maxLen = max(maxLen, r - l + 1);
        r++;
    }

    return maxLen;
}

int main() {
    return 0;
}