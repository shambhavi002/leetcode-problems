
class Solution {
public:
    bool containsNearbyAlmostDuplicate(vector<int>& nums,
                                        int indexDiff,
                                        int valueDiff) {
        multiset<long long> window;

        for (int i = 0; i < nums.size(); i++) {

            // Find smallest element >= nums[i] - valueDiff
            auto it = window.lower_bound(
                (long long)nums[i] - valueDiff
            );

            // Check whether a valid element exists
            if (it != window.end() &&
                *it <= (long long)nums[i] + valueDiff) {
                return true;
            }

            // Insert current element
            window.insert(nums[i]);

            // Maintain window size <= indexDiff
            if (window.size() > indexDiff) {
                window.erase(window.find(nums[i - indexDiff]));
            }
        }

        return false;
    }
};
