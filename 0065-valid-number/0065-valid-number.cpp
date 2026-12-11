
class Solution {
public:
    bool isNumber(string s) {

        bool digit = false;
        bool dot = false;
        bool exp = false;
        bool digitAfterE = true;

        for (int i = 0; i < s.size(); i++) {

            char ch = s[i];

            if (isdigit(ch)) {
                digit = true;
                digitAfterE = true;
            }

            else if (ch == '+' || ch == '-') {

                // Sign allowed only at beginning
                // or immediately after e/E
                if (i > 0 && s[i - 1] != 'e' &&
                    s[i - 1] != 'E') {
                    return false;
                }

            }

            else if (ch == '.') {

                if (dot || exp)
                    return false;

                dot = true;
            }

            else if (ch == 'e' || ch == 'E') {

                if (exp || !digit)
                    return false;

                exp = true;
                digitAfterE = false;
            }

            else {
                return false;
            }
        }

        return digit && digitAfterE;
    }
};
