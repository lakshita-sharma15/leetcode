#include <string>
#include <vector>

class Solution {
public:
    int countPalindromicSubsequences(std::string s) {
        int n = s.length();
        long long MOD = 1000000007;
        
        // dp[i][j] stores the number of distinct palindromic subsequences in s[i...j]
        std::vector<std::vector<long long>> dp(n, std::vector<long long>(n, 0));
        
        for (int i = 0; i < n; ++i) {
            dp[i][i] = 1;
        }
        
        for (int len = 2; len <= n; ++len) {
            for (int i = 0; i <= n - len; ++i) {
                int j = i + len - 1;
                
                if (s[i] == s[j]) {
                    int low = i + 1;
                    int high = j - 1;
                    
                    // Find the first occurrence of s[i] from the left
                    while (low <= high && s[low] != s[i]) {
                        low++;
                    }
                    // Find the last occurrence of s[j] from the right
                    while (low <= high && s[high] != s[j]) {
                        high--;
                    }
                    
                    if (low > high) {
                        // No occurrence of s[i] inside s[i+1...j-1]
                        dp[i][j] = (2 * dp[i + 1][j - 1] + 2) % MOD;
                    } else if (low == high) {
                        // Exactly one occurrence of s[i] inside s[i+1...j-1]
                        dp[i][j] = (2 * dp[i + 1][j - 1] + 1) % MOD;
                    } else {
                        // Two or more occurrences of s[i] inside s[i+1...j-1]
                        dp[i][j] = (2 * dp[i + 1][j - 1] - dp[low + 1][high - 1] + MOD) % MOD;
                    }
                } else {
                    dp[i][j] = (dp[i + 1][j] + dp[i][j - 1] - dp[i + 1][j - 1] + MOD) % MOD;
                }
            }
        }
        
        return dp[0][n - 1];
    }
};