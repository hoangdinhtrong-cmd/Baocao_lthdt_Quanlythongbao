#include <iostream>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

// ================= VALIDATOR =================
class Validator {
public:
    static bool laEmail(const string& s) {
        int at = s.find('@');
        int dot = s.find('.', at);
        return at != string::npos && dot != string::npos && dot > at;
    }

    static bool laSDT(const string& s) {
        if (s.length() != 10 || s[0] != '0') return false;

        string dau = s.substr(1,1);
        if (dau != "3" && dau != "5" && dau != "7" && dau != "8" && dau != "9")
            return false;

        // kiểm tra toàn số giống nhau
        bool same = true;
        for (int i = 1; i < s.length(); i++)
            if (s[i] != s[0]) same = false;

        if (same) return false;

        // kiểm tra toàn số
        for (char c : s)
            if (!isdigit(c)) return false;

        return true;
    }

    static bool laThoiGian(const string& s) {
        if (s.length() != 10) return false;
        if (s[2] != '/' || s[5] != '/') return false;

        for (int i = 0; i < s.length(); i++) {
            if (i == 2 || i == 5) continue;
            if (!isdigit(s[i])) return false;
        }

        return true;
    }
};

// ================= LỚP CƠ SỞ =================
class ThongBao {
protected:
    string tieuDe, noiDung, thoiGian;

public:
    // Getter/Setter
    void setTieuDe(string td) { tieuDe = td; }
    void setNoiDung(string nd) { noiDung = nd; }
    void setThoiGian(string tg) { thoiGian = tg; }

    string getTieuDe() { return tieuDe; }
    string getNoiDung() { return noiDung; }
    string getThoiGian() { return thoiGian; }

    virtual void nhap() {
        cout << "Nhap tieu de: ";
        getline(cin, tieuDe);

        cout << "Nhap noi dung: ";
        getline(cin, noiDung);

        do {
            cout << "Nhap thoi gian (DD/MM/YYYY): ";
            getline(cin, thoiGian);
        } while (!Validator::laThoiGian(thoiGian));
    }

    virtual void xuat() = 0;
    virtual double tinhChiPhi() = 0;
    virtual void guiThongBao() = 0;

    virtual ~ThongBao() {}
};

// ================= EMAIL =================
class ThongBaoEmail : public ThongBao {
private:
    string emailNhan;

public:
    void setEmail(string e) { emailNhan = e; }
    string getEmail() { return emailNhan; }

    void nhap() override {
        ThongBao::nhap();
        do {
            cout << "Nhap email: ";
            getline(cin, emailNhan);
        } while (!Validator::laEmail(emailNhan));
    }

    void xuat() override {
        cout << "[EMAIL] " << emailNhan << " | " << tieuDe
             << " | Phi: " << tinhChiPhi() << " VND\n";
    }

    double tinhChiPhi() override {
        return noiDung.length() * 10;
    }

    void guiThongBao() override {
        cout << "Dang gui Email den " << emailNhan << endl;
    }
};

// ================= SMS =================
class ThongBaoSMS : public ThongBao {
private:
    string sdtNhan;

public:
    void setSDT(string s) { sdtNhan = s; }
    string getSDT() { return sdtNhan; }

    void nhap() override {
        ThongBao::nhap();
        do {
            cout << "Nhap SDT: ";
            getline(cin, sdtNhan);
        } while (!Validator::laSDT(sdtNhan));
    }

    void xuat() override {
        cout << "[SMS] " << sdtNhan << " | " << tieuDe
             << " | Phi: " << tinhChiPhi() << " VND\n";
    }

    double tinhChiPhi() override {
        return 500;
    }

    void guiThongBao() override {
        cout << "Dang gui SMS den " << sdtNhan << endl;
    }
};

// ================= PUSH =================
class ThongBaoPush : public ThongBao {
private:
    string deviceID;

public:
    void setDevice(string d) { deviceID = d; }
    string getDevice() { return deviceID; }

    void nhap() override {
        ThongBao::nhap();
        cout << "Nhap Device ID: ";
        getline(cin, deviceID);
    }

    void xuat() override {
        cout << "[PUSH] " << deviceID << " | " << tieuDe
             << " | Phi: " << tinhChiPhi() << " VND\n";
    }

    double tinhChiPhi() override {
        return 100;
    }

    void guiThongBao() override {
        cout << "Dang gui Push den thiet bi " << deviceID << endl;
    }
};

// ================= MAIN =================
int main() {
    vector<ThongBao*> ds;
    int chon;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Email\n2. SMS\n3. Push\n4. Thong ke\n0. Thoat\n";
        cout << "Chon: ";
        cin >> chon;
        cin.ignore();

        ThongBao* tb = nullptr;

        if (chon == 1) tb = new ThongBaoEmail();
        else if (chon == 2) tb = new ThongBaoSMS();
        else if (chon == 3) tb = new ThongBaoPush();

        if (tb) {
            tb->nhap();
            tb->guiThongBao();
            ds.push_back(tb);
        }

        if (chon == 4) {
            double tong = 0;
            cout << "\n===== DANH SACH =====\n";
            for (auto x : ds) {
                x->xuat();
                tong += x->tinhChiPhi();
            }
            cout << "Tong chi phi: " << tong << " VND\n";
        }

    } while (chon != 0);

    for (auto x : ds) delete x;
}