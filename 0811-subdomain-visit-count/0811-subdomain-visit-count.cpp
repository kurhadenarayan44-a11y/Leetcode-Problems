class Solution {
public:
    vector<string> subdomainVisits(vector<string>& cpdomains) {
        unordered_map<string, int> counts;

        for (const string& entry : cpdomains) {
            size_t spacePos = entry.find(' ');
            int count = stoi(entry.substr(0, spacePos));
            string domain = entry.substr(spacePos + 1);

            counts[domain] += count;
            for (size_t i = 0; i < domain.size(); ++i) {
                if (domain[i] == '.') {
                    counts[domain.substr(i + 1)] += count;
                }
            }
        }

        vector<string> result;
        result.reserve(counts.size());
        for (const auto& [subdomain, total] : counts) {
            result.push_back(to_string(total) + " " + subdomain);
        }
        return result;
    }
};