class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string current = "";
        for (const string& word : words) {
            current += word;
            if (current == s) {
                return true;
            }
            if (current.size() > s.size() || s.compare(0, current.size(), current) != 0) {
                return false;
            }
        }
        return false;
    }
};