#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int maximumGap(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n < 2) {
            return 0;
        }

        int minVal = *min_element(nums.begin(), nums.end());
        int maxVal = *max_element(nums.begin(), nums.end());
        if (minVal == maxVal) {
            return 0;
        }

        int bucketCount = n - 1;
        int bucketSize = max(1, (maxVal - minVal + bucketCount - 1) / bucketCount);

        vector<int> bucketMin(bucketCount, maxVal + 1);
        vector<int> bucketMax(bucketCount, minVal - 1);
        vector<bool> used(bucketCount, false);

        for (int num : nums) {
            if (num == minVal || num == maxVal) {
                continue;
            }
            int idx = (num - minVal) / bucketSize;
            bucketMin[idx] = min(bucketMin[idx], num);
            bucketMax[idx] = max(bucketMax[idx], num);
            used[idx] = true;
        }

        int maxGap = 0;
        int prevMax = minVal;

        for (int i = 0; i < bucketCount; ++i) {
            if (!used[i]) {
                continue;
            }
            maxGap = max(maxGap, bucketMin[i] - prevMax);
            prevMax = bucketMax[i];
        }

        maxGap = max(maxGap, maxVal - prevMax);
        return maxGap;
    }
};