/*
Leetcode - 383. Ransom Note : Easy

Given two strings ransomNote and magazine, 
return true if ransomNote can be constructed by using the letters from magazine and false otherwise.

Each letter in magazine can only be used once in ransomNote.

Examples :-

Input: ransomNote = "a", magazine = "b"
Output: false

Input: ransomNote = "aa", magazine = "ab"
Output: false

Input: ransomNote = "aa", magazine = "aab"
Output: true

Constraints :-
• 1 <= ransomNote.length, magazine.length <= 10^5
• ransomNote and magazine consist of lowercase English letters.
*/

#include<bits/stdc++.h>
using namespace std;

// Core Idea — Frequency Comparison
/*
The key observation is that we need to check whether magazine contains 
enough occurrences of every character required by ransomNote.

Since each character in magazine can only be used once, 
we cannot use the same occurrence to construct multiple characters in ransomNote.

For example:
ransomNote = "aabbc"
magazine   = "aabbbcc"

Let's look at the frequency of each character:
Character	| Frequency in ransomNote	| Frequency in magazine
a	        | 2	                        | 2
b	        | 2	                        | 3
c	        | 1	                        | 2
We can construct ransomNote because magazine has at least as many occurrences of every character as ransomNote requires.

In other words, for every character:
    freq_ransomNote(ch) <= freq_magazine(ch)

If even one character violates this condition, we cannot construct the ransom note.

For example:
ransomNote = "aabbc"
magazine   = "abbbcc"

Here, ransomNote requires 2 occurrences of 'a', but magazine contains only 1. 
Even though all the other characters are available, we cannot construct the ransom note.

We simply use hash arrays to efficiently maintain and compare these character frequencies.
*/

// Naive Hashing Approach (Using two hash-arrays): Time Complexity : O(n + m + 26) __ Space Complexity : O(2 * 26)
/*
>> Intuition

Maintain two separate hash arrays:
- hashMagazine stores the frequency of each character in magazine.
- hashRansom stores the frequency of each character in ransomNote.

After calculating the frequencies, traverse the hash arrays and 
check whether every character's frequency in ransomNote is less than or equal to its frequency in magazine.

If any character in ransomNote requires more occurrences than magazine provides, we cannot construct the ransom note.

>> Complexity:
- Time: O(n + m + 26) = O(n + m), where n and m are the lengths of magazine and ransomNote.
- Space: O(2 * 26) = O(1) — two fixed-size arrays of 26 elements.
*/
bool canConstructNaiveHashing(string ransomNote, string magazine) {
    int hashMagazine[26] = {0};
    int hashRansom[26] = {0};

    for(char ch : magazine) {
        hashMagazine[ch - 'a']++;
    }

    for(char ch : ransomNote) {
        hashRansom[ch - 'a']++;
    }

    for(int i = 0; i < 26; i++) {
        if(hashRansom[i] > hashMagazine[i])
            return false;
    }

    return true;
}

// Optimal Approach (Using a single hash-array): Time Complexity : O(n + m + 26) __ Space Complexity : O(26)
/*
>> Intuition

We can optimize the above approach by using just one hash array.

Instead of maintaining separate frequencies, we can:
• Traverse magazine and increment the frequency of each character.
• Traverse ransomNote and decrement the frequency of each character.

After the character frequencies have been modified, 
we can iterate over the frequencies and return false if any character's frequnecy has become negative.

>> Complexity:
- Time: O(n + m).
- Space: O(1) — one fixed-size array of 26 elements.
*/

bool canConstruct1(string ransomNote, string magazine) {
    int hash[26] = {0};

    for (char ch : magazine)
        hash[ch - 'a']++;
    
    for (char ch : ransomNote)
        hash[ch - 'a']--;

    for (int i = 0; i < 26; i++) {
        if (hash[i] < 0)
            return false;
    }

    return true;
}

/*
We can combine the modification of frequency by ransomNote characters and negative frequency check in a single loop.
When updating frequnecies of ransomNote characters, we can check if the updated frequency has become negative.
If it has become negative, we can return false.
*/
bool canConstruct2(string ransomNote, string magazine) {
    int hash[26] = {0};

    for(char ch : magazine) {
        hash[ch - 'a']++;
    }

    for(char ch : ransomNote) {
        hash[ch - 'a']--;

        if(hash[ch - 'a'] < 0)
            return false;
    }

    return true;
}

int main() {
    return 0;
}