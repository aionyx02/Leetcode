class Solution {
public:
    bool isconsecutive(char a, char b) {
        int diff = abs(a - b);
        return diff == 1 || diff == 25;
    }
    string resultingString(string s) {
        string st;
        for (char c : s) {
            if(!st.empty() && isconsecutive(st.back(), c)) {
                st.pop_back();
                continue;
            }
            st.push_back(c);
        }

        return st;
    }
};