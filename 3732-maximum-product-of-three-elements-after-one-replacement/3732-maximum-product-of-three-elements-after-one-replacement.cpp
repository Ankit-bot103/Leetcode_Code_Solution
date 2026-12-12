class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = 0, max2 = 0;
        for (int x : nums) {
            long long ax = llabs((long long)x);
            if (ax >= max1) {
                max2 = max1;
                max1 = ax;
            } else if (ax > max2) {
                max2 = ax;
            }
        }
        return max1 * max2 * 100000LL;
    }
};