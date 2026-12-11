#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) return false;

        // earliest[i]: smallest exclusive right bound in t (i.e. next available index in t)
        // after matching s[0..i-1] greedily from left to right.
        vector<int> earliest(n + 1, m + 1);
        earliest[0] = 0;
        int t_idx = 0;
        for (int i = 0; i < n; ++i) {
            while (t_idx < m && t[t_idx] != s[i]) {
                ++t_idx;
            }
            if (t_idx < m) {
                earliest[i + 1] = t_idx + 1;
                ++t_idx;
            } else {
                break;
            }
        }

        // Already a subsequence of t with 0 replacements
        if (earliest[n] <= m) {
            return true;
        }

        // latest[i]: largest inclusive right bound in t available for matching s[i]
        // while still matching s[i+1..n-1] greedily from right to left.
        vector<int> latest(n, -1);
        int right_bound = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            latest[i] = right_bound;
            // Find rightmost match for s[i] within [0, right_bound] to advance suffix
            int pos = right_bound;
            while (pos >= 0 && t[pos] != s[i]) {
                --pos;
            }
            if (pos >= 0) {
                right_bound = pos - 1;
            } else {
                right_bound = -1;
            }
        }

        // Try replacing s[i] for each index i in [0, n - 1]
        for (int i = 0; i < n; ++i) {
            if (earliest[i] <= latest[i]) {
                return true;
            }
        }

        return false;
    }
};