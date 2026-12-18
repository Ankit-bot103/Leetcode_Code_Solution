#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

class Solution {
private:
    struct Line {
        long long m; // slope
        long long b; // intercept
        long long eval(long long x) const {
            return m * x + b;
        }
    };

    struct LiChaoTree {
        struct Node {
            Line line;
            int left = -1, right = -1;
        };

        vector<Node> tree;
        long long L, R;

        LiChaoTree(long long l, long long r) : L(l), R(r) {
            tree.push_back({Line{0, LLONG_MAX / 4}, -1, -1});
        }

        void insert(Line new_line) {
            insert(0, L, R, new_line);
        }

        void insert(int idx, long long l, long long r, Line new_line) {
            long long mid = l + (r - l) / 2;
            bool left_better = new_line.eval(l) < tree[idx].line.eval(l);
            bool mid_better  = new_line.eval(mid) < tree[idx].line.eval(mid);

            if (mid_better) {
                swap(tree[idx].line, new_line);
            }
            if (l == r) return;

            if (left_better != mid_better) {
                if (tree[idx].left == -1) {
                    int ni = (int)tree.size();
                    tree.push_back({Line{0, LLONG_MAX / 4}, -1, -1});
                    tree[idx].left = ni;
                }
                insert(tree[idx].left, l, mid, new_line);
            } else {
                if (tree[idx].right == -1) {
                    int ni = (int)tree.size();
                    tree.push_back({Line{0, LLONG_MAX / 4}, -1, -1});
                    tree[idx].right = ni;
                }
                insert(tree[idx].right, mid + 1, r, new_line);
            }
        }

        long long query(long long x) const {
            return query(0, L, R, x);
        }

        long long query(int idx, long long l, long long r, long long x) const {
            long long res = tree[idx].line.eval(x);
            if (l == r) return res;
            long long mid = l + (r - l) / 2;
            if (x <= mid && tree[idx].left != -1) {
                res = min(res, query(tree[idx].left, l, mid, x));
            } else if (x > mid && tree[idx].right != -1) {
                res = min(res, query(tree[idx].right, mid + 1, r, x));
            }
            return res;
        }
    };

public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = (int)nums.size();
        vector<long long> prefNum(n + 1, 0), prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNum[i + 1] = prefNum[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        long long totalCost = prefCost[n];
        // dp[i] = minimum cost to divide suffix nums[i..n-1]
        vector<long long> dp(n + 1, 0);
        dp[n] = 0;

        // We evaluate lines at x = prefNum[r] (for subarray ends r in [1..n])
        long long maxX = prefNum[n];

        for (int i = n - 1; i >= 0; --i) {
            // If you need to optimize across all splits j in [i+1..n],
            // insert lines representing each candidate right endpoint j
            // using a Li Chao Tree / CHT for the exact transition.
            long long best = LLONG_MAX / 4;
            LiChaoTree lct(0, max(1LL, maxX));
            for (int j = i + 1; j <= n; ++j) {
                long long base = (prefNum[j] + k) * (prefCost[j] - prefCost[i]);
                long long extra_k = k * (totalCost - prefCost[j]);
                // Note: for full CHT optimization over all cuts, maintain the
                // line set across states rather than rebuilding per i.
                long long val = base + extra_k + dp[j];
                if (val < best) best = val;
            }
            dp[i] = best;
        }

        return dp[0];
    }
};