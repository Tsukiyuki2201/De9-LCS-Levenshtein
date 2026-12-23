#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

bool isSub(string sub, string Y) {
    int i = 0;
    for (char c : Y) {
        if (i < sub.size() && c == sub[i]) {
            i++;
        }
    }
    return i == sub.size();
}

int lcsBruteForce(string X, string Y, int i = 0, string cur = "") {
    if (i == X.size()) {
        if (isSub(cur, Y)) {
            return cur.size();
        }
        else {
            return 0;
        }
    }

    int veTrai = lcsBruteForce(X, Y, i + 1, cur + X[i]);
    int vePhai = lcsBruteForce(X, Y, i + 1, cur);

    return max(veTrai, vePhai);
}

int lcsTopDownHelper(const string& X, const string& Y, int i, int j, vector<vector<int>>& memo) {
    if (i == X.size() || j == Y.size()) {
        return 0;
    }

    if (memo[i][j] != -1) {
        return memo[i][j];
    }

    if (X[i] == Y[j]) {
        memo[i][j] = 1 + lcsTopDownHelper(X, Y, i + 1, j + 1, memo);
    }
    else {
        int dayX = lcsTopDownHelper(X, Y, i + 1, j, memo);
        int dayY = lcsTopDownHelper(X, Y, i, j + 1, memo);
        memo[i][j] = max(dayX, dayY);
    }

    return memo[i][j];
}

int lcsTopDown(string X, string Y) {
    int m = X.size();
    int n = Y.size();

    vector<vector<int>> memo(m, vector<int>(n, -1));

    return lcsTopDownHelper(X, Y, 0, 0, memo);
}

int lcsBottomUp(string X, string Y) {
    int m = X.size();
    int n = Y.size();

    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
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

int lcsSpaceOptimized(string X, string Y) {
    if (X.size() < Y.size()) {
        swap(X, Y);
    }

    int m = X.size();
    int n = Y.size();

    vector<int> prev(n + 1, 0);
    vector<int> curr(n + 1, 0);

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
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

int levBruteForceHelper(const string& X, const string& Y, int i, int j) {
    if (i == 0) return j;
    if (j == 0) return i;

    if (X[i - 1] == Y[j - 1]) {
        return levBruteForceHelper(X, Y, i - 1, j - 1);
    }

    int chen = levBruteForceHelper(X, Y, i, j - 1);
    int xoa = levBruteForceHelper(X, Y, i - 1, j);
    int sua = levBruteForceHelper(X, Y, i - 1, j - 1);

    return 1 + min({ chen, xoa, sua });
}

int levBruteForce(string X, string Y) {
    return levBruteForceHelper(X, Y, X.size(), Y.size());
}

int levTopDownHelper(const string& X, const string& Y, int i, int j, vector<vector<int>>& memo) {
    if (i == 0) return j;
    if (j == 0) return i;

    if (memo[i][j] != -1) {
        return memo[i][j];
    }

    if (X[i - 1] == Y[j - 1]) {
        memo[i][j] = levTopDownHelper(X, Y, i - 1, j - 1, memo);
    }
    else {
        int chen = levTopDownHelper(X, Y, i, j - 1, memo);
        int xoa = levTopDownHelper(X, Y, i - 1, j, memo);
        int sua = levTopDownHelper(X, Y, i - 1, j - 1, memo);

        memo[i][j] = 1 + min({ chen, xoa, sua });
    }

    return memo[i][j];
}

int levTopDown(string X, string Y) {
    int m = X.size();
    int n = Y.size();

    vector<vector<int>> memo(m + 1, vector<int>(n + 1, -1));

    return levTopDownHelper(X, Y, m, n, memo);
}

int levBottomUp(string X, string Y) {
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

int levSpaceOptimized(string X, string Y) {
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

bool docFile(string& X, string& Y) {
    string tenFile;
    cout << "\nGoi y mot so file test co san:\n";
    cout << "  - tests/small_check.txt (kitten vs sitting)\n";
    cout << "  - tests/lcs_exp_n10_random_1.txt\n";
    cout << "  - tests/lev_exp_n8_random_1.txt\n";
    cout << "  - tests/dp_n1000_random_1.txt\n";
    cout << "Nhap ten file test: ";
    cin >> tenFile;
    ifstream fin(tenFile);
    if (!fin.is_open()) {
        cout << "Khong mo duoc file: " << tenFile << endl;
        return false;
    }
    fin >> X >> Y;
    fin.close();
    cout << "Doc file thanh cong! (Do dai X = " << X.size() << ", Y = " << Y.size() << ")\n";
    return true;
}

int main() {
    string X, Y;
    while (!docFile(X, Y)) {}

    int chon;
    do {
        cout << "\n================ MENU CHINH ================\n";
        cout << "1. LCS - Vet can (Brute Force)\n";
        cout << "2. LCS - De quy co ghi nho (Top-down)\n";
        cout << "3. LCS - Quy hoach dong bang (Bottom-up)\n";
        cout << "4. LCS - Quy hoach dong tiet kiem RAM\n";
        cout << "--------------------------------------------\n";
        cout << "5. Levenshtein - Vet can (Brute Force)\n";
        cout << "6. Levenshtein - De quy co ghi nho (Top-down)\n";
        cout << "7. Levenshtein - Quy hoach dong bang (Bottom-up)\n";
        cout << "8. Levenshtein - Quy hoach dong tiet kiem RAM\n";
        cout << "--------------------------------------------\n";
        cout << "9. Doi file test khac\n";
        cout << "0. Thoat\n";
        cout << "Nhap lua chon cua ban: ";
        cin >> chon;

        switch (chon) {
        case 1:
            cout << "--> LCS (Vet can): " << lcsBruteForce(X, Y) << endl;
            break;
        case 2:
            cout << "--> LCS (Top-down): " << lcsTopDown(X, Y) << endl;
            break;
        case 3:
            cout << "--> LCS (Bottom-up): " << lcsBottomUp(X, Y) << endl;
            break;
        case 4:
            cout << "--> LCS (Tiet kiem RAM): " << lcsSpaceOptimized(X, Y) << endl;
            break;
        case 5:
            cout << "--> Levenshtein (Vet can): " << levBruteForce(X, Y) << endl;
            break;
        case 6:
            cout << "--> Levenshtein (Top-down): " << levTopDown(X, Y) << endl;
            break;
        case 7:
            cout << "--> Levenshtein (Bottom-up): " << levBottomUp(X, Y) << endl;
            break;
        case 8:
            cout << "--> Levenshtein (Tiet kiem RAM): " << levSpaceOptimized(X, Y) << endl;
            break;
        case 9:
            while (!docFile(X, Y)) {}
            break;
        case 0:
            cout << "Tam biet!" << endl;
            break;
        default:
            cout << "Lua chon khong hop le!" << endl;
            break;
        }
    } while (chon != 0);

    return 0;
}