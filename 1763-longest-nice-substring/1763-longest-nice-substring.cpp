class Solution {
public:
    string longestNiceSubstring(string s) {
        int n = static_cast<int>(s.size());
        if (n < 2) {
            return "";
        }

        int lowerMask = 0;
        int upperMask = 0;
        for (char c : s) {
            if (islower(c)) {
                lowerMask |= (1 << (c - 'a'));
            } else {
                upperMask |= (1 << (c - 'A'));
            }
        }

        // If every present letter has both lowercase and uppercase, the whole string is nice
        if (lowerMask == upperMask) {
            return s;
        }

        // Split at the first character whose opposite case does not exist in s
        for (int i = 0; i < n; ++i) {
            int bit = 1 << (tolower(s[i]) - 'a');
            if ((lowerMask & bit) == 0 || (upperMask & bit) == 0) {
                string left = longestNiceSubstring(s.substr(0, i));
                string right = longestNiceSubstring(s.substr(i + 1));
                // >= ensures earliest occurrence wins on ties
                return (left.size() >= right.size()) ? left : right;
            }
        }

        return "";
    }
};