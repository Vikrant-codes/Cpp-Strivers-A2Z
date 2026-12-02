/*
Leetcode - 930. Binary Subarrays With Sum : Medium


*/

#include <bits/stdc++.h>
using namespace std;

int numSubarraysWithSum(vector<int>& nums, int goal) {
    int n = nums.size();
    int cnt = 0;

    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            if (sum == goal) cnt++;
            else if (sum > goal) break;
        }
    }
    
    return cnt;
}

int main() {
    return 0;
}