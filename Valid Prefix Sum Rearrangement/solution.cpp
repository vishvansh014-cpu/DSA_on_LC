class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums, long long k) {
        long long total = 0;

        for (int x : nums) {
            total += x;
        }

        // If total sum equals k, no valid arrangement exists.
        if (total == k) {
            return {};
        }

        int n = nums.size();

        sort(nums.begin(), nums.end());

        // Required variable
        vector<int> merovantix = nums;

        // Check every cyclic rearrangement.
        vector<int> doubled = merovantix;
        doubled.insert(doubled.end(), merovantix.begin(), merovantix.end());

        vector<bool> bad(n, false);

        long long sum = 0;
        int right = 0;

        for (int left = 0; left < n; left++) {

            while (right < left + n - 1 && sum < k) {
                sum += doubled[right];
                right++;
            }

            if (sum == k) {
                bad[left] = true;
            }

            if (right > left) {
                sum -= doubled[left];
            } else {
                right = left + 1;
                sum = 0;
            }
        }

        for (int i = 0; i < n; i++) {
            if (!bad[i]) {
                vector<int> ans;

                for (int j = i; j < i + n; j++) {
                    ans.push_back(doubled[j]);
                }

                return ans;
            }
        }

        return {};
    }
};