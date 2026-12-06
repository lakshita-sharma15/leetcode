class Solution {
public:
    bool escapeGhosts(vector<vector<int>>& ghosts, vector<int>& target) {
        // Calculate your Manhattan distance from [0, 0] to the target
        int myDistance = abs(target[0]) + abs(target[1]);
        
        // Check every ghost's distance to the target
        for (const auto& ghost : ghosts) {
            int ghostDistance = abs(ghost[0] - target[0]) + abs(ghost[1] - target[1]);
            
            // If any ghost can reach the target at the same time or faster, you can't escape
            if (ghostDistance <= myDistance) {
                return false;
            }
        }
        
        return true;
    }
};