#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits> // Thu vi?n d? dùng numeric_limits

using namespace std;

// --- CLASS S?N PH?M ---
class SanPham {
private:
    int id;
    string tenSP;
    long long gia;

public:
    SanPham(int _id, string _ten, long long _gia) {
        id = _id;
        tenSP = _ten;
        gia = _gia;
    }

    void hienThi() {
        cout << left << setw(10) << id 
             << setw(25) << tenSP 
             << right << setw(15) << gia << " VND" << endl;
    }
};

// --- CLASS QU?N LÝ C?A HÀNG ---
class CuaHang {
private:
    vector<SanPham> danhSach;

public:
    void themSanPham() {
        int id;
        string ten;
        long long gia;

        cout << "\n--- THEM SAN PHAM MOI ---" << endl;
        
        // 1. Nh?p ID (kèm ki?m tra l?i nh?p ch? thay vì s?)
        cout << "Nhap ID: "; 
        while (!(cin >> id)) { // N?u nh?p l?i (ví d? nh?p ch? a)
            cout << ">> Loi: ID phai la so! Nhap lai: ";
            cin.clear(); // Xóa tr?ng thái l?i c?a cin
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Xóa b? nh? d?m
        }
        
        // 2. Xóa b? nh? d?m d? không b? trôi l?nh nh?p tên
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        // 3. Nh?p Tên
        cout << "Nhap Ten SP: "; 
        getline(cin, ten); 
        
        // 4. Nh?p Giá (kèm ki?m tra l?i)
        cout << "Nhap Gia: "; 
        while (!(cin >> gia)) {
            cout << ">> Loi: Gia phai la so! Nhap lai: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        SanPham spMoi(id, ten, gia);
        danhSach.push_back(spMoi);
        
        cout << ">> Da them thanh cong!" << endl;
    }

    void hienThiTatCa() {
        cout << "\n--------------------------------------------------" << endl;
        cout << "DANH SACH SAN PHAM HIEN CO" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << left << setw(10) << "ID" 
             << setw(25) << "TEN SAN PHAM" 
             << right << setw(15) << "GIA" << endl;
        cout << "--------------------------------------------------" << endl;

        if (danhSach.empty()) {
            cout << ">> Kho hang dang trong!" << endl;
        } else {
            for (size_t i = 0; i < danhSach.size(); i++) {
                danhSach[i].hienThi();
            }
        }
        cout << "--------------------------------------------------" << endl;
    }
};

int main() {
    CuaHang shop;
    int luaChon;

    do {
        cout << "\n=== MENU QUAN LY ===" << endl;
        cout << "1. Them san pham" << endl;
        cout << "2. Xem danh sach" << endl;
        cout << "3. Thoat" << endl;
        cout << "Nhap lua chon: ";
        
        // --- FIX L?I VÒNG L?P VÔ H?N T?I ÐÂY ---
        // N?u nh?p sai (nh?p ch? vào bi?n int), cin s? b? l?i.
        // Ðo?n này ki?m tra n?u cin b? l?i thì reset l?i ngay.
        if (!(cin >> luaChon)) {
            cout << ">> Vui long nhap SO (1-3)!" << endl;
            cin.clear(); // Khôi ph?c cin
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Xóa s?ch b? nh? d?m
            luaChon = -1; // Gán giá tr? sai d? vòng l?p ti?p t?c ch?y an toàn
            continue; // Quay l?i d?u vòng l?p
        }
        // ---------------------------------------

        switch (luaChon) {
            case 1:
                shop.themSanPham();
                break;
            case 2:
                shop.hienThiTatCa();
                break;
            case 3:
                cout << "Tam biet!" << endl;
                break;
            default:
                cout << "Chon sai roi, chon lai di!" << endl;
        }
    } while (luaChon != 3);

    return 0;
}
