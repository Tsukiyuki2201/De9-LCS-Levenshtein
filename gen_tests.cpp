#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

string taoChuoiNgauNhien(int doDai) {
    string bangChu = "ACGT";
    string s = "";
    for (int i = 0; i < doDai; i++) {
        int viTri = rand() % 4;
        s += bangChu[viTri];
    }
    return s;
}

void ghiFile(string tenFile, string X, string Y) {
    ofstream fout(tenFile);
    fout << X << "\n" << Y << "\n";
    fout.close();
}

void sinhNhomTest(string tenNhom, vector<int> danhSachKichThuoc) {
    for (int n : danhSachKichThuoc) {
        for (int k = 1; k <= 3; k++) {
            string X = taoChuoiNgauNhien(n);
            string Y = taoChuoiNgauNhien(n);
            string duongDan = "tests/" + tenNhom + "_n" + to_string(n) + "_random_" + to_string(k) + ".txt";
            ghiFile(duongDan, X, Y);
        }

        string X_best = taoChuoiNgauNhien(n);
        string duongDanBest = "tests/" + tenNhom + "_n" + to_string(n) + "_best_1.txt";
        ghiFile(duongDanBest, X_best, X_best);

        string X_worst(n, 'A');
        string Y_worst(n, 'C');
        string duongDanWorst = "tests/" + tenNhom + "_n" + to_string(n) + "_worst_1.txt";
        ghiFile(duongDanWorst, X_worst, Y_worst);
    }
}

int main() {
    system("mkdir tests");
    srand(42);

    vector<int> kichThuocLcsVetCan = { 4, 6, 8, 10, 12, 14, 16, 18 };
    vector<int> kichThuocLevVetCan = { 4, 5, 6, 7, 8, 9, 10, 11 };
    vector<int> kichThuocDP = { 100, 200, 400, 600, 800, 1000, 1500, 2000 };

    sinhNhomTest("lcs_exp", kichThuocLcsVetCan);
    sinhNhomTest("lev_exp", kichThuocLevVetCan);
    sinhNhomTest("dp", kichThuocDP);

    ghiFile("tests/small_check.txt", "kitten", "sitting");

    cout << "Da sinh xong toan bo bo test trong thu muc tests/!" << endl;
    return 0;
}