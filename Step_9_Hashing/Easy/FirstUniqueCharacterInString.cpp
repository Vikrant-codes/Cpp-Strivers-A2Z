/*
Leetcode - 387. First Unique Character in a String : Easy

Given a string s, find the first non-repeating character in it and return its index. 
If it does not exist, return -1.

Examples :-

Input: s = "leetcode" __ Output: 0
Explanation:
The character 'l' at index 0 is the first character that does not occur at any other index.

Input: s = "loveleetcode" __ Output: 2

Input: s = "aabb" __ Output: -1

Constraints :-
• 1 <= s.length <= 10^5
• s consists of only lowercase English letters.
*/

#include <bits/stdc++.h>
using namespace std;

// Brute Force Approach: Time Complexity : O(n²) __ Space Complexity : O(1)
/*
For every character in the string, manually count its occurrences by traversing the entire string. 
Return the index of the first character whose frequency is exactly 1.
*/
int firstUniqCharBrute(string s) {
    int n = s.length();

    for (int i = 0; i < n; i++) {
        int cnt = 0;
    
        for (int j = 0; j < n; j++) {
            if (s[i] == s[j]) 
                cnt++;
        }
    
        if (cnt == 1)
            return i;
    }
    
    return -1;
}

// Optimal Approach (Hashing): Time Complexity : O(2n) __ Space Complexity : O(26)
/*
>> Intuition

Instead of repeatedly counting the occurrences of each character, 
we can use a hash array of size 26 to store the frequency of every lowercase English letter.
First, traverse the string and calculate the frequency of each character.
Then, traverse the string again from left to right. 
The first character whose frequency is exactly 1 is our first unique character, so return its index.

>> Complexity:
- Time: O(n + n) = O(2n)
- Space: O(26) — fixed-size hash array of 26 elements.
*/
int firstUniqChar(string s) {
    int hash[26] = {0};

    for(char ch : s) {
        hash[ch - 'a']++;
    }

    for(int i = 0; i < s.size(); i++) {
        if(hash[s[i] - 'a'] == 1)
            return i;
    }

    return -1;
}

// Optimal Approach: Time Complexity : O(n + 26) __ Space Complexity : O(52)
/*
>> Optimal Approach — Two Hash Arrays — Intuition

The previous solution needed two iterations of the string but we can try to optimize this further using extra space.

We can achieve O(n + 26) time by using two hash arrays:
• freq[26] stores the frequency of each character.
• index[26] stores the index of the last occurrence of each character.

We traverse the string only once and simultaneously update both arrays.
This way, we get the frequency and index information without needing another traversal of the string.

Since we need the index of the first unique character, 
we need to find the minimum index among all the characters whose frequency is exactly 1.

For this, we iterate through all 26 characters. Whenever we find a character with freq[i] == 1, 
we check its corresponding index in the `index` array and update `ans` to maintain the minimum index.
We initialize `ans` with INT_MAX so that we can easily compare and maintain the minimum index as we iterate.

After the iteration:
• If at least one unique character was found, ans will contain the minimum index, 
  which is the index of the first unique character.
• If no character had freq == 1, ans will still hold INT_MAX, meaning no unique character exists. 
  In that case, we return -1.

>> Complexity 
- Time: O(n + 26) = One traversal of the string and then traversal of the hash array.
- Space: O(52) — two fixed-size hash array of 26 elements.
*/
int firstUniqChar(string s) {
    int n = s.length();

    vector<int> freq(26), index(26);
    
    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
        index[s[i] - 'a'] = i;
    }
    
    int ans = INT_MAX;      // index of unique character
    
    for (int i = 0; i < 26; i++) {
        if (freq[i] == 1) {
            ans = min(ans, index[i]);       // track minimum index to get the index of the first non-repeating character
        }
    }
    
    return ans == INT_MAX ? -1 : ans;
}

int main() {
    return 0;
}