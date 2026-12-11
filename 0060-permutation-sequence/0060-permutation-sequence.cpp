
class Solution {
public:
    string getPermutation(int n, int k) {
        vector<int> nums;
        int fact = 1;

        // Store numbers from 1 to n
        for (int i = 1; i < n; i++) {
            fact *= i;
            nums.push_back(i);
        }
        nums.push_back(n);

        k--; // Convert to 0-based indexing

        string ans = "";

        while (true) {
            int index = k / fact;

            ans += to_string(nums[index]);
            nums.erase(nums.begin() + index);

            if (nums.empty()) break;

            k %= fact;
            fact /= nums.size();
        }

        return ans;
    }
};
