class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> pfx(n, 1);
        int ans = 1;
        for(int i = 0; i < n - 1; ++i) {
            if(nums[i + 1] >= nums[i]) {
                pfx[i + 1] = pfx[i] + 1;
                ans = max(ans, pfx[i + 1]);
            }
        }
        if(n - 2 >= 0)
            ans = max(ans, pfx[n - 2] + 1);
        vector<int> sfx(n, 1);
        for(int i = n - 1; i > 0; --i) {
            if(nums[i - 1] <= nums[i]) {
                sfx[i - 1] = sfx[i] + 1;
            }    
        }
        if(n >= 2) {
            ans = max(ans, sfx[1] + 1);
        }
        // for(auto &i : pfx) {
        //     cout << i << " ";
        // }
        // cout << endl;
        // for(auto &i : sfx) {
        //     cout << i << " ";
        // }
        // cout << endl;
        for(int i = 1; i < n - 1; i++) {
            int left = pfx[i - 1];
            int right = sfx[i + 1];
            if(nums[i - 1] <= nums[i + 1]) {
                // cout << i << " " << left << " " << right << endl;
                ans = max(ans, left + right + 1);
            }
            ans = max(ans, left + 1);
            ans = max(ans, right + 1);
        }
        return ans;
    }
};