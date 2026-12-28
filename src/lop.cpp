#include "lop.h"
#include "sinhvien.h"
#include "utils.h"
#include "rang_buoc.h"
#include <iostream>
#include <string.h>
#include <iomanip>

using namespace std;

void KhoiTaoDanhSachLop(DS_LOPSV &ds) {
    ds.n = 0;
    for (int i = 0; i < MAX_LOPSV; i++) {
        ds.nodes[i].FirstSV = nullptr;
    }
}

int TimLop(const DS_LOPSV &ds, const char MALOP[]) {
    // Mảng ds.nodes luôn được duy trì tăng dần theo MALOP -> Tìm kiếm nhị phân O(log N)
    int left = 0, right = ds.n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = stricmp(ds.nodes[mid].MALOP, MALOP);
        if (cmp == 0) return mid;
        if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

bool ThemLop(DS_LOPSV &ds, LOPSV lop) {
    if (ds.n >= MAX_LOPSV) {
        cout << "[!] Loi: Danh sach lop da day (toi da " << MAX_LOPSV << " lop)!\n";
        return false;
    }
    
    // Kiểm tra rỗng TRƯỚC khi chuẩn hóa để tránh chuẩn hóa chuỗi rỗng vô ích
    if (KiemTraRong(lop.MALOP)) {
        cout << "[!] Loi: Ma lop khong duoc de trong!\n";
        return false;
    }
    if (KiemTraRong(lop.TENLOP)) {
        cout << "[!] Loi: Ten lop khong duoc de trong!\n";
        return false;
    }

    ChuanHoaMa(lop.MALOP);
    ChuanHoaTen(lop.TENLOP);
    
    if (TimLop(ds, lop.MALOP) != -1) {
        cout << "[!] Loi: Ma lop '" << lop.MALOP << "' da ton tai!\n";
        return false;
    }
    
    // Chèn có thứ tự tăng dần theo MALOP để hỗ trợ Binary Search O(log N)
    int pos = ds.n;
    while (pos > 0 && stricmp(ds.nodes[pos - 1].MALOP, lop.MALOP) > 0) {
        ds.nodes[pos] = ds.nodes[pos - 1];
        pos--;
    }

    strcpy(ds.nodes[pos].MALOP, lop.MALOP);
    strcpy(ds.nodes[pos].TENLOP, lop.TENLOP);
    ds.nodes[pos].FirstSV = nullptr;
    
    ds.n++;
    cout << "[OK] Da them lop '" << lop.MALOP << "' thanh cong!\n";
    return true;
}

bool SuaLop(DS_LOPSV &ds, const char MALOP[], const char TENLOP_MOI[]) {
    if (KiemTraRong(MALOP)) {
        cout << "[!] Loi: Ma lop khong duoc de trong!\n";
        return false;
    }
    if (KiemTraRong(TENLOP_MOI)) {
        cout << "[!] Loi: Ten lop khong duoc de trong!\n";
        return false;
    }

    char ma[16];
    strcpy(ma, MALOP);
    ChuanHoaMa(ma);
    int idx = TimLop(ds, ma);
    if (idx == -1) {
        cout << "[!] Loi: Khong tim thay lop co ma '" << ma << "'!\n";
        return false;
    }
    
    char tenMoi[51];
    strcpy(tenMoi, TENLOP_MOI);
    ChuanHoaTen(tenMoi);
    
    strcpy(ds.nodes[idx].TENLOP, tenMoi);
    cout << "[OK] Da cap nhat ten lop '" << ma << "' thanh cong!\n";
    return true;
}

void InDanhSachLop(const DS_LOPSV &ds) {
    if (ds.n == 0) {
        cout << "[!] Danh sach lop rong!\n";
        return;
    }
    
    int stt = 1;
    cout << "\n--- DANH SACH LOP ---\n";
    cout << setw(5) << left << "STT"
         << setw(15) << left << "MALOP" 
         << setw(40) << left << "TEN LOP"
         << setw(10) << left << "SI SO" << endl;
    cout << "-----------------------------------------------------------------------\n";
    
    for (int i = 0; i < ds.n; i++) {
        cout << setw(5) << left << stt++
             << setw(15) << left << ds.nodes[i].MALOP 
             << setw(40) << left << ds.nodes[i].TENLOP
             << setw(10) << left << DemSV(ds.nodes[i].FirstSV) << endl;
    }
    cout << "=> Tong cong: " << ds.n << " lop.\n";
}

void GiaiPhongDSLop(DS_LOPSV &ds) {
    for (int i = 0; i < ds.n; i++) {
        GiaiPhongDSSV(ds.nodes[i].FirstSV);
    }
    ds.n = 0;
}

bool XoaLop(DS_LOPSV &ds, const char MALOP[], const DS_LopTC &dsltc) {
    char ma[16];
    strcpy(ma, MALOP);
    ChuanHoaMa(ma);
    int idx = TimLop(ds, ma);
    if (idx == -1) {
        cout << "[!] Loi: Khong tim thay lop co ma '" << ma << "'!\n";
        return false;
    }
    
    // Ràng buộc 1: Lớp còn sinh viên không?
    if (ds.nodes[idx].FirstSV != nullptr) {
        int soSV = DemSV(ds.nodes[idx].FirstSV);
        cout << "[!] Khong the xoa! Lop '" << ma << "' dang co " << soSV << " sinh vien.\n";
        cout << "[!] Vui long xoa het sinh vien cua lop truoc khi xoa lop.\n";
        return false;
    }
    
    // Ràng buộc 2: Sinh viên trong lớp có đang đăng ký tín chỉ không
    int soDK = DemDangKyByLop(dsltc, ds.nodes[idx].FirstSV);
    if (soDK > 0) {
        cout << "[!] Khong the xoa! Co " << soDK << " dang ky tin chi lien quan den sinh vien lop nay.\n";
        InRangBuocLop(dsltc, ds.nodes[idx].FirstSV);
        return false;
    }
    
    // Xóa lớp: Giải phóng DSSV và dồn các phần tử trong mảng đặc
    GiaiPhongDSSV(ds.nodes[idx].FirstSV);
    
    for (int i = idx; i < ds.n - 1; i++) {
        ds.nodes[i] = ds.nodes[i + 1];
    }
    ds.nodes[ds.n - 1].FirstSV = nullptr;
    ds.n--;
    
    cout << "[OK] Da xoa lop '" << ma << "' thanh cong!\n";
    return true;
}
