#include "Util.h"

#include <cctype>
#include <sstream>
#include <stdexcept>

namespace util {

    string trim(const string& s) {
        size_t b = 0, e = s.size();
        while (b < e && isspace(static_cast<unsigned char>(s[b]))) ++b;
        while (e > b && isspace(static_cast<unsigned char>(s[e - 1]))) --e;
        return s.substr(b, e - b);
    }

    string toLower(string s) {
        for (auto& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        return s;
    }

    string toUpper(string s) {
        for (auto& c : s) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
        return s;
    }

    vector<string> split(const string& line, char delim) {
        vector<string> out;
        string cur;
        stringstream ss(line);
        while (getline(ss, cur, delim)) out.push_back(trim(cur));
        if (!line.empty() && line.back() == delim) out.push_back("");
        return out;
    }

    int parseInt(const string& s, const string& what) {
        try {
            size_t pos = 0;
            int v = stoi(s, &pos);
            if (pos != s.size()) throw invalid_argument("");
            return v;
        }
        catch (...) {
            throw invalid_argument("Invalid number for " + what + ": '" + s + "'");
        }
    }

    double parseDouble(const string& s, const string& what) {
        try {
            size_t pos = 0;
            double v = stod(s, &pos);
            if (pos != s.size()) throw invalid_argument("");
            return v;
        }
        catch (...) {
            throw invalid_argument("Invalid number for " + what + ": '" + s + "'");
        }
    }

    void checkText(const string& s, const string& what) {
        if (s.empty()) throw invalid_argument(what + " cannot be empty.");
        if (s.find('|') != string::npos || s.find('\n') != string::npos ||
            s.find('\r') != string::npos)
            throw invalid_argument(what + " contains invalid characters ('|' or newline).");
    }

}