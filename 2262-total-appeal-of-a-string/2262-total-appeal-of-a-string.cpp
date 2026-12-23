class Solution {
public:
    long long appealSum(string s) {
        long long ans = 0;
        long long cur = 0;
        int last[26];
        for (int i = 0; i < 26; ++i) {
            last[i] = -1;
        }

        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            int c = s[i] - 'a';
            cur += i - last[c];
            last[c] = i;
            ans += cur;
        }

        return ans;
    }
};