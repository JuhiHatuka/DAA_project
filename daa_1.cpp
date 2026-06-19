#include <bits/stdc++.h>
#include <iomanip>

using namespace std;
using namespace chrono;

string preprocessText(const string& text) {
    string result;
    for (char c : text) {
        if (isalnum(c) || c == ' ')
            result += tolower(c);
        else
            result += ' ';
    }
    string final_result;
    bool lastSpace = false;
    for (char c : result) {
        if (c == ' ') {
            if (!lastSpace) final_result += c;
            lastSpace = true;
        } else {
            final_result += c;
            lastSpace = false;
        }
    }
    return final_result;
}

int naiveStringMatch(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    int matchCount = 0;
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j])
            j++;
        // simpler:
        if (text.substr(i, m) == pattern)
            matchCount++;
    }
    return matchCount;
}

vector<int> computeLPS(const string& pattern) {
    int m = pattern.size();
    vector<int> lps(m, 0);
    int len = 0, i = 1;
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            lps[i++] = ++len;
        } else {
            if (len != 0) len = lps[len - 1];
            else lps[i++] = 0;
        }
    }
    return lps;
}

int kmpSearch(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    if (m == 0) return 0;
    vector<int> lps = computeLPS(pattern);
    int i = 0, j = 0, matchCount = 0;
    while (i < n) {
        if (text[i] == pattern[j]) { i++; j++; }
        if (j == m) {
            matchCount++;
            j = lps[j - 1];
        } else if (i < n && text[i] != pattern[j]) {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
    return matchCount;
}

int rabinKarp(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    if (m == 0 || m > n) return 0;
    const int BASE = 31, MOD = 1e9 + 9;
    int matchCount = 0;

    long long patHash = 0, winHash = 0, power = 1;
    for (int i = 0; i < m - 1; i++) power = (power * BASE) % MOD;

    for (int i = 0; i < m; i++) {
        patHash = (patHash * BASE + pattern[i]) % MOD;
        winHash = (winHash * BASE + text[i]) % MOD;
    }

    for (int i = 0; i <= n - m; i++) {
        if (winHash == patHash && text.substr(i, m) == pattern)
            matchCount++;
        if (i < n - m) {
            winHash = (BASE * (winHash - text[i] * power % MOD + MOD) + text[i + m]) % MOD;
        }
    }
    return matchCount;
}

double lcsSimilarity(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    if (n == 0 || m == 0) return 0.0;

    vector<vector<int>> dp(2, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        int cur = i % 2, prev = 1 - cur;
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1])
                dp[cur][j] = dp[prev][j - 1] + 1;
            else
                dp[cur][j] = max(dp[prev][j], dp[cur][j - 1]);
        }
    }

    int lcsLen = dp[n % 2][m];
    return (2.0 * lcsLen / (n + m)) * 100.0; 
}

vector<string> tokenize(const string& text) {
    vector<string> words;
    stringstream ss(text);
    string word;
    while (ss >> word) words.push_back(word);
    return words;
}

double wordOverlapSimilarity(const string& a, const string& b) {
    vector<string> wa = tokenize(a), wb = tokenize(b);
    unordered_map<string, int> freq;
    for (auto& w : wa) freq[w]++;
    int common = 0;
    for (auto& w : wb) if (freq.count(w) && freq[w] > 0) { common++; freq[w]--; }
    return (2.0 * common / (wa.size() + wb.size())) * 100.0;
}

void showMatchedPhrases(const string& a, const string& b, int n = 4) {
    vector<string> wa = tokenize(a), wb = tokenize(b);
    unordered_map<string, bool> phrasesA;

    for (int i = 0; i + n <= (int)wa.size(); i++) {
        string phrase;
        for (int k = 0; k < n; k++) phrase += (k ? " " : "") + wa[i + k];
        phrasesA[phrase] = true;
    }

    vector<string> matches;
    for (int i = 0; i + n <= (int)wb.size(); i++) {
        string phrase;
        for (int k = 0; k < n; k++) phrase += (k ? " " : "") + wb[i + k];
        if (phrasesA.count(phrase)) matches.push_back(phrase);
    }

    if (matches.empty()) {
        cout << "  No significant matching phrases found.\n";
    } else {
        int shown = 0;
        for (auto& m : matches) {
            if (shown++ >= 5) { cout << "  ... and " << matches.size() - 5 << " more.\n"; break; }
            cout << "  >> \"" << m << "\"\n";
        }
    }
}

void printBar(double percent) {
    int filled = (int)(percent / 5);
    cout << "  [";
    for (int i = 0; i < 20; i++) cout << (i < filled ? "█" : "░");
    cout << "] " << fixed << setprecision(2) << percent << "%\n";
}

void printSeparator() { cout << "\n" << string(60, '=') << "\n"; }

string getInput(const string& label) {
    cout << "\nEnter text for " << label << ":\n";
    cout << "  [1] Type / paste text\n";
    cout << "  [2] Load from file\n";
    cout << "Choice: ";
    int ch; cin >> ch; cin.ignore();

    if (ch == 2) {
        cout << "Enter filename: ";
        string fname; getline(cin, fname);
        ifstream f(fname);
        if (!f) { cout << "  File not found. Switching to manual input.\n"; }
        else {
            string content((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
            cout << "  Loaded " << content.size() << " characters.\n";
            return content;
        }
    }
    cout << "Text (press Enter twice when done):\n";
    string text, line;
    while (getline(cin, line)) {
        if (line.empty()) break;
        text += line + " ";
    }
    return text;
}

void highlightMatches(const string& text1, const string& text2) {
    vector<string> words1 = tokenize(text1);
    vector<string> words2 = tokenize(text2);

    int n = 4;

    unordered_map<string, bool> phrases;

    for (int i = 0; i + n <= words1.size(); i++) {
        string phrase = "";
        for (int j = 0; j < n; j++) {
            phrase += words1[i + j] + " ";
        }
        phrases[phrase] = true;
    }

    cout << "\nHighlighted Matching Phrases:\n\n";

    for (int i = 0; i + n <= words2.size(); i++) {
        string phrase = "";
        for (int j = 0; j < n; j++) {
            phrase += words2[i + j] + " ";
        }

        if (phrases.count(phrase)) {
            cout << ">> " << phrase << endl;
        }
    }
}

void saveReport(
    double lcsSim,
    double wordSim,
    double kmpSim,
    double rkSim,
    double overall
) {

    ofstream report("Plagiarism_Report.txt");

    report << "=====================================\n";
    report << " PLAGIARISM DETECTION REPORT\n";
    report << "=====================================\n\n";

    report << "LCS Similarity: "
           << lcsSim
           << "%\n";

    report << "Word Overlap Similarity: "
           << wordSim
           << "%\n";

    report << "KMP Similarity: "
           << kmpSim
           << "%\n";

    report << "Rabin-Karp Similarity: "
           << rkSim
           << "%\n";

    report << "\nOverall Plagiarism Score: "
           << overall
           << "%\n";

    if (overall >= 70)
        report << "Verdict: HIGH plagiarism detected\n";

    else if (overall >= 40)
        report << "Verdict: MODERATE similarity\n";

    else
        report << "Verdict: LOW plagiarism\n";

    report.close();

    cout << "\nReport saved successfully!\n";
}

int main() {
    cout << "\n";
    cout << "     PLAGIARISM DETECTION SYSTEM  -  DAA Project       \n";
    cout << "   Algorithms: Naive | KMP | Rabin-Karp | LCS (DP)       \n";

    ifstream f1("input1.txt");
    ifstream f2("input2.txt");

    string doc1(
        (istreambuf_iterator<char>(f1)),
        istreambuf_iterator<char>()
    );

    string doc2(
        (istreambuf_iterator<char>(f2)),
        istreambuf_iterator<char>()
    );

    string p1 = preprocessText(doc1);
    string p2 = preprocessText(doc2);

    if (p1.empty() || p2.empty()) {
        cout << "\nError: One or both documents are empty.\n";
        return 1;
    }

    printSeparator();
    cout << "\nANALYSIS RESULTS\n";
    printSeparator();

    //LCS Similarity (DP) 
    auto t1 = high_resolution_clock::now();
    double lcsSim = lcsSimilarity(p1, p2);
    auto t2 = high_resolution_clock::now();
    double lcsTime = duration<double, milli>(t2 - t1).count();

    //Word Overlap
    t1 = high_resolution_clock::now();
    double wordSim = wordOverlapSimilarity(p1, p2);
    t2 = high_resolution_clock::now();
    double wordTime = duration<double, milli>(t2 - t1).count();

    //KMP
    t1 = high_resolution_clock::now();
    vector<string> sentences;
    stringstream ss(p2);
    string sentence;
    int kmpMatches = 0;
    vector<string> words2 = tokenize(p2);
    int windowSize = min(5, (int)words2.size());
    if (windowSize < 2) windowSize = 2;
        for (int i = 0; i + windowSize <= (int)words2.size(); i++) {
            string pattern;
            for (int k = 0; k < windowSize; k++) pattern += (k ? " " : "") + words2[i + k];
            if (kmpSearch(p1, pattern) > 0) kmpMatches++;
    }
    t2 = high_resolution_clock::now();
    double kmpTime = duration<double, milli>(t2 - t1).count();
    double kmpSim = words2.size() >= windowSize ?
        (double)kmpMatches / (words2.size() - windowSize + 1) * 100.0 : 0.0;

    //Rabin-Karp
    t1 = high_resolution_clock::now();
    int rkMatches = 0;
    for (int i = 0; i + windowSize <= (int)words2.size(); i++) {
        string pattern;
        for (int k = 0; k < windowSize; k++) pattern += (k ? " " : "") + words2[i + k];
        if (rabinKarp(p1, pattern) > 0) rkMatches++;
    }
    t2 = high_resolution_clock::now();
    double rkTime = duration<double, milli>(t2 - t1).count();
    double rkSim = words2.size() >= windowSize ?
        (double)rkMatches / (words2.size() - windowSize + 1) * 100.0 : 0.0;

    //Naive
    t1 = high_resolution_clock::now();
    int naiveMatches = 0;
    for (int i = 0; i + windowSize <= (int)words2.size(); i++) {
        string pattern;
        for (int k = 0; k < windowSize; k++) pattern += (k ? " " : "") + words2[i + k];
        if (naiveStringMatch(p1, pattern) > 0) naiveMatches++;
    }
    t2 = high_resolution_clock::now();
    double naiveTime = duration<double, milli>(t2 - t1).count();
    double naiveSim = words2.size() >= windowSize ?
        (double)naiveMatches / (words2.size() - windowSize + 1) * 100.0 : 0.0;

    double overall = (lcsSim * 0.4) + (wordSim * 0.3) + (kmpSim * 0.2) + (rkSim * 0.1);

    saveReport(
        lcsSim,
        wordSim,
        kmpSim,
        rkSim,
        overall
    );
    
    cout << "\n1. LCS Similarity (Dynamic Programming)     O(n.m)\n";
    cout << "   Time: " << fixed << setprecision(3) << lcsTime << " ms\n";

    cout << "\n2. Word Overlap Similarity                   O(n+m)\n";
    cout << "   Time: " << fixed << setprecision(3) << wordTime << " ms\n";

    cout << "\n3. KMP - 5-word window matching              O(n+m)\n";
    cout << "   Time: " << fixed << setprecision(3) << kmpTime << " ms\n";

    cout << "\n4. Rabin-Karp - 5-word window matching       O(n+m) avg\n";
    cout << "   Time: " << fixed << setprecision(3) << rkTime << " ms\n";

    cout << "\n5. Naive String Matching                     O(n.m)\n";
    cout << "   Time: " << fixed << setprecision(3) << naiveTime << " ms\n";

    printSeparator();
    cout << "\nMATCHED PHRASES (4-word n-grams):\n\n";
    showMatchedPhrases(p1, p2);
    highlightMatches(p1, p2);

    printSeparator();
    cout << "\nOVERALL PLAGIARISM SCORE (weighted)\n";

    string verdict;
    if (overall >= 70)       verdict = "HIGH plagiarism detected!";
    else if (overall >= 40)  verdict = "MODERATE similarity - review recommended.";
    else if (overall >= 15)  verdict = "LOW similarity - likely original.";
    else                     verdict = "VERY LOW similarity - appears original.";
    cout << "\n  Verdict: " << verdict << "\n";

    cout << "\nALGORITHM PERFORMANCE COMPARISON\n\n";
    cout << "  Algorithm       | Similarity | Time (ms) | Complexity\n";
    cout << "  ----------------|------------|-----------|-----------\n";
    cout << "  LCS (DP)        | " << setw(8) << fixed << setprecision(2) << lcsSim   << "%  | " << setw(9) << lcsTime   << " | O(n.m)\n";
    cout << "  Word Overlap    | " << setw(8) << wordSim   << "%  | " << setw(9) << wordTime   << " | O(n+m)\n";
    cout << "  KMP             | " << setw(8) << kmpSim    << "%  | " << setw(9) << kmpTime    << " | O(n+m)\n";
    cout << "  Rabin-Karp      | " << setw(8) << rkSim     << "%  | " << setw(9) << rkTime     << " | O(n+m) avg\n";
    cout << "  Naive Matching  | " << setw(8) << naiveSim  << "%  | " << setw(9) << naiveTime  << " | O(n.m)\n";

    cout << "\n" << string(60, '=') << "\n\n";

    return 0;
}