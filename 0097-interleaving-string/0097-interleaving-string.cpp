class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int n = s1.length();
        int m = s2.length();
        
        if (n + m != s3.length()) {
            return false;
        }
        
        // Ensure s2 is the smaller string to minimize space usage (O(min(n, m)))
        if (n < m) {
            return isInterleave(s2, s1, s3);
        }
        
        vector<bool> dp(m + 1, false);
        dp[0] = true;
        
        // Initialize base case for the first row (using only s2)
        for (int j = 1; j <= m; ++j) {
            dp[j] = dp[j - 1] && (s2[j - 1] == s3[j - 1]);
        }
        
        for (int i = 1; i <= n; ++i) {
            dp[0] = dp[0] && (s1[i - 1] == s3[i - 1]);
            for (int j = 1; j <= m; ++j) {
                dp[j] = (dp[j] && s1[i - 1] == s3[i + j - 1]) || 
                        (dp[j - 1] && s2[j - 1] == s3[i + j - 1]);
            }
        }
        
        return dp[m];
    }
};