#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace std::chrono;

bool isSub(const string& sub, const string& Y, long long& ops) {
    int i = 0;
    for (char c : Y) {
        ops++;
        if (i < (int)sub.size() && c == sub[i]) {
            i++;
        }
    }
    return i == (int)sub.size();
}

int lcsBruteForce(const string& X, const string& Y, int i, string& cur, long long& ops) {
    ops++;
    if (i == (int)X.size()) {
        return isSub(cur, Y, ops) ? (int)cur.size() : 0;
    }

    cur.push_back(X[i]);
    int veTrai = lcsBruteForce(X, Y, i + 1, cur, ops);
    cur.pop_back();

    int vePhai = lcsBruteForce(X, Y, i + 1, cur, ops);
    return max(veTrai, vePhai);
}

int runLcsBruteForce(const string& X, const string& Y, long long& ops) {
    string cur = "";
    return lcsBruteForce(X, Y, 0, cur, ops);
}

int lcsTopDownHelper(const string& X, const string& Y, int i, int j, vector<vector<int>>& memo, long long& ops) {
    ops++;
    if (i == (int)X.size() || j == (int)Y.size()) {
        return 0;
    }

    if (memo[i][j] != -1) {
        return memo[i][j];
    }

    if (X[i] == Y[j]) {
        memo[i][j] = 1 + lcsTopDownHelper(X, Y, i + 1, j + 1, memo, ops);
    }
    else {
        int dayX = lcsTopDownHelper(X, Y, i + 1, j, memo, ops);
        int dayY = lcsTopDownHelper(X, Y, i, j + 1, memo, ops);
        memo[i][j] = max(dayX, dayY);
    }

    return memo[i][j];
}

int runLcsTopDown(const string& X, const string& Y, long long& ops) {
    int m = X.size();
    int n = Y.size();
    vector<vector<int>> memo(m, vector<int>(n, -1));
    return lcsTopDownHelper(X, Y, 0, 0, memo, ops);
}

int runLcsBottomUp(const string& X, const string& Y, long long& ops) {
    int m = X.size();
    int n = Y.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            ops++;
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    return dp[m][n];
}

int runLcsSpaceOptimized(string X, string Y, long long& ops) {
    if (X.size() < Y.size()) {
        swap(X, Y);
    }

    int m = X.size();
    int n = Y.size();
    vector<int> prev(n + 1, 0);
    vector<int> curr(n + 1, 0);

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            ops++;
            if (X[i - 1] == Y[j - 1]) {
                curr[j] = prev[j - 1] + 1;
            }
            else {
                curr[j] = max(prev[j], curr[j - 1]);
            }
        }
        prev = curr;
    }

    return prev[n];
}

int levBruteForceHelper(const string& X, const string& Y, int i, int j, long long& ops) {
    ops++;
    if (i == 0) return j;
    if (j == 0) return i;

    if (X[i - 1] == Y[j - 1]) {
        return levBruteForceHelper(X, Y, i - 1, j - 1, ops);
    }

    int chen = levBruteForceHelper(X, Y, i, j - 1, ops);
    int xoa = levBruteForceHelper(X, Y, i - 1, j, ops);
    int sua = levBruteForceHelper(X, Y, i - 1, j - 1, ops);

    return 1 + min({ chen, xoa, sua });
}

int runLevBruteForce(const string& X, const string& Y, long long& ops) {
    return levBruteForceHelper(X, Y, X.size(), Y.size(), ops);
}

int levTopDownHelper(const string& X, const string& Y, int i, int j, vector<vector<int>>& memo, long long& ops) {
    ops++;
    if (i == 0) return j;
    if (j == 0) return i;

    if (memo[i][j] != -1) {
        return memo[i][j];
    }

    if (X[i - 1] == Y[j - 1]) {
        memo[i][j] = levTopDownHelper(X, Y, i - 1, j - 1, memo, ops);
    }
    else {
        int chen = levTopDownHelper(X, Y, i, j - 1, memo, ops);
        int xoa = levTopDownHelper(X, Y, i - 1, j, memo, ops);
        int sua = levTopDownHelper(X, Y, i - 1, j - 1, memo, ops);

        memo[i][j] = 1 + min({ chen, xoa, sua });
    }

    return memo[i][j];
}

int runLevTopDown(const string& X, const string& Y, long long& ops) {
    int m = X.size();
    int n = Y.size();
    vector<vector<int>> memo(m + 1, vector<int>(n + 1, -1));
    return levTopDownHelper(X, Y, m, n, memo, ops);
}

int runLevBottomUp(const string& X, const string& Y, long long& ops) {
    int m = X.size();
    int n = Y.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 0; i <= m; i++) {
        dp[i][0] = i;
    }
    for (int j = 0; j <= n; j++) {
        dp[0][j] = j;
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            ops++;
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            }
            else {
                dp[i][j] = 1 + min({ dp[i][j - 1], dp[i - 1][j], dp[i - 1][j - 1] });
            }
        }
    }

    return dp[m][n];
}

int runLevSpaceOptimized(string X, string Y, long long& ops) {
    if (X.size() < Y.size()) {
        swap(X, Y);
    }

    int m = X.size();
    int n = Y.size();
    vector<int> prev(n + 1, 0);
    vector<int> curr(n + 1, 0);

    for (int j = 0; j <= n; j++) {
        prev[j] = j;
    }

    for (int i = 1; i <= m; i++) {
        curr[0] = i;
        for (int j = 1; j <= n; j++) {
            ops++;
            if (X[i - 1] == Y[j - 1]) {
                curr[j] = prev[j - 1];
            }
            else {
                curr[j] = 1 + min({ curr[j - 1], prev[j], prev[j - 1] });
            }
        }
        prev = curr;
    }

    return prev[n];
}

bool docFileTest(const string& path, string& X, string& Y) {
    ifstream fin(path);
    if (!fin.is_open()) {
        cout << "Loi khong mo duoc file: " << path << endl;
        return false;
    }
    fin >> X >> Y;
    fin.close();
    return true;
}

template <typename Func>
void doVaGhi(ofstream& csv, const string& problem, const string& algo, int n,
    const string& caseType, int runId, const string& X, const string& Y, Func func) {
    long long ops = 0;
    auto start = high_resolution_clock::now();
    int ans = func(X, Y, ops);
    auto end = high_resolution_clock::now();
    double timeMs = duration<double, milli>(end - start).count();

    csv << problem << "," << algo << "," << n << "," << caseType << ","
        << runId << "," << ans << "," << fixed << setprecision(6) << timeMs << "," << ops << "\n";
}

int main() {
    string X, Y;
    if (docFileTest("tests/small_check.txt", X, Y)) {
        long long ops = 0;
        cout << "=== KIEM THU TINH DUNG (kitten vs sitting) ===\n";
        cout << "LCS (chuan = 4): "
            << runLcsBruteForce(X, Y, ops) << ", "
            << runLcsTopDown(X, Y, ops) << ", "
            << runLcsBottomUp(X, Y, ops) << ", "
            << runLcsSpaceOptimized(X, Y, ops) << endl;
        cout << "Lev (chuan = 3): "
            << runLevBruteForce(X, Y, ops) << ", "
            << runLevTopDown(X, Y, ops) << ", "
            << runLevBottomUp(X, Y, ops) << ", "
            << runLevSpaceOptimized(X, Y, ops) << endl;
    }

    ofstream csv("results.csv");
    csv << "problem,algorithm,n,case_type,run_id,result,time_ms,ops\n";

    vector<pair<string, int>> cases = {
        { "random", 1 }, { "random", 2 }, { "random", 3 },
        { "best", 1 }, { "worst", 1 }
    };

    vector<int> lcsExpSizes = { 4, 6, 8, 10, 12, 14, 16, 18 };
    cout << "\nDang do LCS Vet can...\n";
    for (int n : lcsExpSizes) {
        for (auto& c : cases) {
            string path = "tests/lcs_exp_n" + to_string(n) + "_" + c.first + "_" + to_string(c.second) + ".txt";
            if (!docFileTest(path, X, Y)) continue;
            doVaGhi(csv, "LCS", "BruteForce", n, c.first, c.second, X, Y, runLcsBruteForce);
            doVaGhi(csv, "LCS", "TopDown", n, c.first, c.second, X, Y, runLcsTopDown);
            doVaGhi(csv, "LCS", "BottomUp", n, c.first, c.second, X, Y, runLcsBottomUp);
            doVaGhi(csv, "LCS", "SpaceOptimized", n, c.first, c.second, X, Y, runLcsSpaceOptimized);
        }
    }

    vector<int> levExpSizes = { 4, 5, 6, 7, 8, 9, 10, 11 };
    cout << "Dang do Levenshtein Vet can...\n";
    for (int n : levExpSizes) {
        for (auto& c : cases) {
            string path = "tests/lev_exp_n" + to_string(n) + "_" + c.first + "_" + to_string(c.second) + ".txt";
            if (!docFileTest(path, X, Y)) continue;
            doVaGhi(csv, "Levenshtein", "BruteForce", n, c.first, c.second, X, Y, runLevBruteForce);
            doVaGhi(csv, "Levenshtein", "TopDown", n, c.first, c.second, X, Y, runLevTopDown);
            doVaGhi(csv, "Levenshtein", "BottomUp", n, c.first, c.second, X, Y, runLevBottomUp);
            doVaGhi(csv, "Levenshtein", "SpaceOptimized", n, c.first, c.second, X, Y, runLevSpaceOptimized);
        }
    }

    vector<int> dpSizes = { 100, 200, 400, 600, 800, 1000, 1500, 2000 };
    cout << "Dang do cac thuat toan Quy hoach dong (co the mat 10-20 giay)...\n";
    for (int n : dpSizes) {
        cout << "  -> Dang chay n = " << n << "...\n";
        for (auto& c : cases) {
            string path = "tests/dp_n" + to_string(n) + "_" + c.first + "_" + to_string(c.second) + ".txt";
            if (!docFileTest(path, X, Y)) continue;
            doVaGhi(csv, "LCS", "TopDown", n, c.first, c.second, X, Y, runLcsTopDown);
            doVaGhi(csv, "LCS", "BottomUp", n, c.first, c.second, X, Y, runLcsBottomUp);
            doVaGhi(csv, "LCS", "SpaceOptimized", n, c.first, c.second, X, Y, runLcsSpaceOptimized);

            doVaGhi(csv, "Levenshtein", "TopDown", n, c.first, c.second, X, Y, runLevTopDown);
            doVaGhi(csv, "Levenshtein", "BottomUp", n, c.first, c.second, X, Y, runLevBottomUp);
            doVaGhi(csv, "Levenshtein", "SpaceOptimized", n, c.first, c.second, X, Y, runLevSpaceOptimized);
        }
    }

    csv.close();
    cout << "\nHOAN THANH! Da xuat toan bo so lieu ra file results.csv!" << endl;
    return 0;
}