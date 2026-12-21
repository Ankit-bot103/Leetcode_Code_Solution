class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        // Memoize failed states: key = (i << 18) | (j << 12) | (diff + 2000)
        unordered_set<int> memo;

        auto parseLengths = [](const string& s, int start) {
            vector<pair<int, int>> res; // (value, next_index)
            int val = 0;
            for (int k = start; k < (int)s.size() && isdigit(s[k]) && k - start < 3; ++k) {
                val = val * 10 + (s[k] - '0');
                res.push_back({val, k + 1});
            }
            return res;
        };

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m) return diff == 0;

            int key = (i << 18) | (j << 12) | (diff + 2000);
            if (memo.count(key)) return false;

            // Expand digit runs first
            if (i < n && isdigit(s1[i])) {
                for (auto [val, ni] : parseLengths(s1, i)) {
                    if (self(self, ni, j, diff + val)) return true;
                }
            } else if (j < m && isdigit(s2[j])) {
                for (auto [val, nj] : parseLengths(s2, j)) {
                    if (self(self, i, nj, diff - val)) return true;
                }
            } else if (diff > 0 && j < m) {
                if (self(self, i, j + 1, diff - 1)) return true;
            } else if (diff < 0 && i < n) {
                if (self(self, i + 1, j, diff + 1)) return true;
            } else if (diff == 0 && i < n && j < m && s1[i] == s2[j]) {
                if (self(self, i + 1, j + 1, 0)) return true;
            }

            memo.insert(key);
            return false;
        };

        return dfs(dfs, 0, 0, 0);
    }
};