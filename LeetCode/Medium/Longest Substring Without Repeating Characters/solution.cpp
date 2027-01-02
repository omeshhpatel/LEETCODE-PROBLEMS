#include <vector>
#include <string>
#include <algorithm>

class Solution {
public:
    int lengthOfLongestSubstring(std::string s) {
        std::vector<int> last(256, -1);
        int left = 0;
        int best = 0;

        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            unsigned char ch = static_cast<unsigned char>(s[right]);
            if (last[ch] >= left) {
                left = last[ch] + 1;
            }
            last[ch] = right;
            best = std::max(best, right - left + 1);
        }

        return best;
    }
};