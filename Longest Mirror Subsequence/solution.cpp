class Solution {
public:
    int longestMirrorSubsequence(vector<int>& nums) {

        int n = nums.size();

        const int OFFSET = 500;
        const int MAX = 25;

        using BS = bitst1001>;

        vector<array<BS, 26>> pref(n + 1), suff(n + 1);

        // Empty subset has sum 0
        pref[0][0].set(OFFSET);

        // Build prefix DP
        for (int i = 0; i < n; i++) {

            pref[i + 1] = pref[i];

            int x = nums[i];

            for (int c = min(i + 1, MAX); c >= 1; c--) {

                if (x >= 0) {
                    pref[i + 1][c] |= pref[i][c - 1] << x;
                }
                else {
                    pref[i + 1][c] |= pref[i][c - 1] >> (-x);
                }
            }
        }

        // Build suffix DP
        suff[n][0].set(OFFSET);

        for (int i = n - 1; i >= 0; i--) {

            suff[i] = suff[i + 1];

            int x = nums[i];

            for (int c = min(n - i, MAX); c >= 1; c--) {

                if (x >= 0) {
                    suff[i][c] |= suff[i + 1][c - 1] << x;
                }
                else {
                    suff[i][c] |= suff[i + 1][c - 1] >> (-x);
                }
            }
        }

        int ans = 1;

        // Check even-length subsequences
        for (int i = 0; i <= n; i++) {

            for (int c = MAX; c >= 1; c--) {

                if ((pref[i][c] & suff[i][c]).any()) {

                    ans = max(ans, 2 * c);
                    break;
                }
            }
        }

        // Check odd-length subsequences
        // Middle element is ignored
        for (int i = 0; i < n; i++) {

            for (int c = MAX; c >= 0; c--) {

                if ((pref[i][c] & suff[i + 1][c]).any()) {

                    ans = max(ans, 2 * c + 1);
                    break;
                }
            }
        }

        return ans;
    }
};