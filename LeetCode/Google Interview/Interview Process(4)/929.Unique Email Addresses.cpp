#include <iostream>
#include <unordered_map>
#include <unordered_set>
using namespace std;

class Solution {
public:
    inline int numUniqueEmails(vector<string>& emails) {
        unordered_set<string> mails;
        string local_email, dot_removed, domain_email;
        int atIdx, pIdx;

        for (const auto& email: emails) {
            atIdx = email.find("@");
            local_email = email.substr(0, atIdx);
            domain_email = email.substr(atIdx);
            pIdx = local_email.find("+");
            local_email = local_email.substr(0, pIdx);
            dot_removed.clear();
            for (const char lc : local_email)
                if (lc != '.') dot_removed += lc;
            mails.insert(dot_removed + domain_email);
        }
        return mails.size();
    }
};

int main() {
    return 0;
}