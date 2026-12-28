#include "utils.h"
#include <string.h>
#include <ctype.h>
#include <iostream>
#include <stdlib.h>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#endif

using namespace std;

void ChuanHoaTen(char str[]) {
    int n = strlen(str);
    if (n == 0) return;
    
    int i = 0;
    while (i < n && isspace((unsigned char)str[i])) i++;
    
    int j = 0;
    bool spaceFound = false;
    
    while (i < n) {
        if (!isspace((unsigned char)str[i])) {
            if (spaceFound && j > 0) {
                str[j++] = ' ';
            }
            if (j == 0 || str[j - 1] == ' ') {
                str[j++] = toupper((unsigned char)str[i]);
            } else {
                str[j++] = tolower((unsigned char)str[i]);
            }
            spaceFound = false;
        } else {
            spaceFound = true;
        }
        i++;
    }
    
    str[j] = '\0';
}

void ChuanHoaMa(char str[]) {
    int n = strlen(str);
    if (n == 0) return;
    
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (!isspace((unsigned char)str[i])) {
            str[j++] = toupper((unsigned char)str[i]);
        }
    }
    str[j] = '\0';
}

bool KiemTraRong(const char str[]) {
    if (str == nullptr) return true;
    int n = strlen(str);
    if (n == 0) return true;
    for (int i = 0; i < n; i++) {
        if (!isspace((unsigned char)str[i])) return false;
    }
    return true;
}

int NhapSoNguyen(const char thongBao[]) {
    char input[51];
    int val;
    while (true) {
        cout << thongBao;
        cin.getline(input, 51);
        ChuanHoaMa(input); // xóa khoảng trắng
        if (KiemTraRong(input)) {
            cout << "Loi: Khong duoc de trong!\n";
            continue;
        }
        // Kiểm tra từng ký tự: chỉ cho phép số và dấu trừ ở đầu
        bool hopLe = true;
        for (int i = 0; i < (int)strlen(input); i++) {
            if (i == 0 && input[i] == '-') continue;
            if (!isdigit((unsigned char)input[i])) {
                hopLe = false;
                break;
            }
        }
        if (!hopLe || strlen(input) == 0 || (strlen(input) == 1 && input[0] == '-')) {
            cout << "Loi: Vui long nhap so nguyen hop le!\n";
            continue;
        }
        val = atoi(input);
        break;
    }
    return val;
}

bool KiemTraNienKhoaHopLe(const char nk[]) {
    if (nk == nullptr) return false;
    if (strlen(nk) != 9) return false;
    if (nk[4] != '-') return false;
    
    for (int i = 0; i < 9; i++) {
        if (i == 4) continue;
        if (!isdigit((unsigned char)nk[i])) return false;
    }
    
    int y1 = (nk[0] - '0') * 1000 + (nk[1] - '0') * 100 + (nk[2] - '0') * 10 + (nk[3] - '0');
    int y2 = (nk[5] - '0') * 1000 + (nk[6] - '0') * 100 + (nk[7] - '0') * 10 + (nk[8] - '0');
    
    if (y1 < 1900 || y1 > 2100) return false;
    if (y2 != y1 + 1) return false;
    
    return true;
}

void TachVaChuanHoaHoTen(char ho[], char ten[], int maxHoLen, int maxTenLen) {
    if (ho == nullptr || ten == nullptr) return;
    
    // 1. Chuẩn hóa sơ bộ để loại bỏ khoảng trắng dư thừa
    ChuanHoaTen(ho);
    ChuanHoaTen(ten);
    
    int lenTen = strlen(ten);
    // Trường hợp: TÊN rỗng nhưng HỌ có nhiều hơn 1 từ (người dùng nhập cả họ và tên vào ô HỌ)
    if (lenTen == 0) {
        int lenHo = strlen(ho);
        if (lenHo > 0) {
            int lastSpaceHo = -1;
            for (int i = lenHo - 1; i >= 0; i--) {
                if (ho[i] == ' ') {
                    lastSpaceHo = i;
                    break;
                }
            }
            if (lastSpaceHo != -1) {
                strncpy(ten, ho + lastSpaceHo + 1, maxTenLen - 1);
                ten[maxTenLen - 1] = '\0';
                ho[lastSpaceHo] = '\0';
                ChuanHoaTen(ho);
                ChuanHoaTen(ten);
            }
        }
        return;
    }
    
    // 2. Tìm khoảng trắng cuối cùng trong chuỗi TEN
    int lastSpace = -1;
    for (int i = lenTen - 1; i >= 0; i--) {
        if (ten[i] == ' ') {
            lastSpace = i;
            break;
        }
    }
    
    // 3. Nếu TEN có chứa khoảng trắng (nhiều hơn 1 từ)
    // Ví dụ: Nhập TEN = "Văn An" -> Tách "Văn" ghép vào HO, giữ "An" cho TEN
    // Ví dụ: Nhập HỌ = "", TEN = "Nguyễn Văn An" -> "Nguyễn Văn" ghép vào HỌ, giữ "An" cho TEN
    if (lastSpace != -1) {
        char phanDem[128];
        char tenCuoi[64];
        
        int idxDem = 0;
        for (int i = 0; i < lastSpace && idxDem < (int)sizeof(phanDem) - 1; i++) {
            phanDem[idxDem++] = ten[i];
        }
        phanDem[idxDem] = '\0';
        
        int idxTen = 0;
        for (int i = lastSpace + 1; i < lenTen && idxTen < (int)sizeof(tenCuoi) - 1; i++) {
            tenCuoi[idxTen++] = ten[i];
        }
        tenCuoi[idxTen] = '\0';
        
        // Đẩy phanDem sang ho (nếu ho đã có nội dung thì thêm dấu cách ngăn cách)
        int curLenHo = strlen(ho);
        if (curLenHo > 0 && curLenHo < maxHoLen - 1) {
            strncat(ho, " ", maxHoLen - 1 - curLenHo);
        }
        curLenHo = strlen(ho);
        if (curLenHo < maxHoLen - 1) {
            strncat(ho, phanDem, maxHoLen - 1 - curLenHo);
        }
        ho[maxHoLen - 1] = '\0';
        
        // Gán lại tên cuối vào ten
        strncpy(ten, tenCuoi, maxTenLen - 1);
        ten[maxTenLen - 1] = '\0';
        
        // 4. Chuẩn hóa lại cả hai để xóa khoảng trắng thừa và viết hoa chuẩn mực
        ChuanHoaTen(ho);
        ChuanHoaTen(ten);
    }
}

void NhapChuoiTuDongHoa(char buffer[], int maxLen, bool vietHoaChuDau) {
    if (buffer == nullptr || maxLen <= 0) return;

#ifdef _WIN32
    // Nếu stdin bị redirect (chạy test pipe tự động), fallback sang cin.getline
    if (!_isatty(_fileno(stdin))) {
        cin.getline(buffer, maxLen);
        if (vietHoaChuDau) ChuanHoaTen(buffer);
        return;
    }

    int idx = 0;
    while (idx < maxLen - 1) {
        int ch = _getch();
        if (ch == 0 || ch == 224) { // Phím chức năng / mũi tên (2 byte)
            _getch(); // bỏ qua byte thứ hai
            continue;
        }
        
        // Nhấn Enter để kết thúc nhập
        if (ch == '\r' || ch == '\n') {
            cout << "\n";
            break;
        }
        
        // Nhấn Backspace để xóa ký tự
        if (ch == '\b' || ch == 127) {
            if (idx > 0) {
                idx--;
                cout << "\b \b";
            }
            continue;
        }
        
        // Ký tự thông thường có thể in được
        if (isprint((unsigned char)ch)) {
            char c = (char)ch;
            if (vietHoaChuDau) {
                // Viết hoa chữ cái đầu tiên hoặc chữ cái ngay sau dấu cách ngay lúc gõ (Real-time)
                if (idx == 0 || buffer[idx - 1] == ' ') {
                    c = (char)toupper((unsigned char)c);
                }
            }
            buffer[idx++] = c;
            cout << c;
        }
    }
    buffer[idx] = '\0';
#else
    cin.getline(buffer, maxLen);
    if (vietHoaChuDau) ChuanHoaTen(buffer);
#endif
}

// Giải mã 1 ký tự UTF-8 thành Unicode codepoint và tăng con trỏ
static unsigned int DocCodePointUTF8(const unsigned char* &p) {
    unsigned char c = *p;
    if (c == 0) return 0;
    if ((c & 0x80) == 0) {
        p += 1;
        return c;
    }
    if ((c & 0xE0) == 0xC0 && p[1]) {
        unsigned int cp = ((c & 0x1F) << 6) | (p[1] & 0x3F);
        p += 2;
        return cp;
    }
    if ((c & 0xF0) == 0xE0 && p[1] && p[2]) {
        unsigned int cp = ((c & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
        p += 3;
        return cp;
    }
    if ((c & 0xF8) == 0xF0 && p[1] && p[2] && p[3]) {
        unsigned int cp = ((c & 0x07) << 18) | ((p[1] & 0x3F) << 12) | ((p[2] & 0x3F) << 6) | (p[3] & 0x3F);
        p += 4;
        return cp;
    }
    p += 1;
    return c;
}

// Tách codepoint tiếng Việt thành (baseKey theo bảng chữ cái VN, toneKey 0..5)
static void PhanTichKyTuTiengViet(unsigned int cp, int &baseKey, int &toneKey) {
    toneKey = 0; // 0: ngang, 1: huyền, 2: hỏi, 3: ngã, 4: sắc, 5: nặng
    if (cp < 128) {
        int lower = tolower((int)cp);
        baseKey = lower * 4;
        return;
    }

    switch (cp) {
        // a (base 'a' * 4 + 0)
        case 0x00C0: case 0x00E0: baseKey = 'a'*4; toneKey = 1; return; // à
        case 0x1EA2: case 0x1EA3: baseKey = 'a'*4; toneKey = 2; return; // ả
        case 0x00C3: case 0x00E3: baseKey = 'a'*4; toneKey = 3; return; // ã
        case 0x00C1: case 0x00E1: baseKey = 'a'*4; toneKey = 4; return; // á
        case 0x1EA0: case 0x1EA1: baseKey = 'a'*4; toneKey = 5; return; // ạ
        // ă (base 'a' * 4 + 1)
        case 0x0102: case 0x0103: baseKey = 'a'*4 + 1; toneKey = 0; return; // ă
        case 0x1EB0: case 0x1EB1: baseKey = 'a'*4 + 1; toneKey = 1; return; // ằ
        case 0x1EB2: case 0x1EB3: baseKey = 'a'*4 + 1; toneKey = 2; return; // ẳ
        case 0x1EB4: case 0x1EB5: baseKey = 'a'*4 + 1; toneKey = 3; return; // ẵ
        case 0x1EAE: case 0x1EAF: baseKey = 'a'*4 + 1; toneKey = 4; return; // ắ
        case 0x1EB6: case 0x1EB7: baseKey = 'a'*4 + 1; toneKey = 5; return; // ặ
        // â (base 'a' * 4 + 2)
        case 0x00C2: case 0x00E2: baseKey = 'a'*4 + 2; toneKey = 0; return; // â
        case 0x1EA6: case 0x1EA7: baseKey = 'a'*4 + 2; toneKey = 1; return; // ầ
        case 0x1EA8: case 0x1EA9: baseKey = 'a'*4 + 2; toneKey = 2; return; // ẩ
        case 0x1EAA: case 0x1EAB: baseKey = 'a'*4 + 2; toneKey = 3; return; // ẫ
        case 0x1EA4: case 0x1EA5: baseKey = 'a'*4 + 2; toneKey = 4; return; // ấ
        case 0x1EAC: case 0x1EAD: baseKey = 'a'*4 + 2; toneKey = 5; return; // ậ
        // đ (base 'd' * 4 + 1)
        case 0x0110: case 0x0111: baseKey = 'd'*4 + 1; toneKey = 0; return; // đ
        // e (base 'e' * 4 + 0)
        case 0x00C8: case 0x00E8: baseKey = 'e'*4; toneKey = 1; return; // è
        case 0x1EBA: case 0x1EBB: baseKey = 'e'*4; toneKey = 2; return; // ẻ
        case 0x1EBC: case 0x1EBD: baseKey = 'e'*4; toneKey = 3; return; // ẽ
        case 0x00C9: case 0x00E9: baseKey = 'e'*4; toneKey = 4; return; // é
        case 0x1EB8: case 0x1EB9: baseKey = 'e'*4; toneKey = 5; return; // ẹ
        // ê (base 'e' * 4 + 1)
        case 0x00CA: case 0x00EA: baseKey = 'e'*4 + 1; toneKey = 0; return; // ê
        case 0x1EC0: case 0x1EC1: baseKey = 'e'*4 + 1; toneKey = 1; return; // ề
        case 0x1EC2: case 0x1EC3: baseKey = 'e'*4 + 1; toneKey = 2; return; // ể
        case 0x1EC4: case 0x1EC5: baseKey = 'e'*4 + 1; toneKey = 3; return; // ễ
        case 0x1EBE: case 0x1EBF: baseKey = 'e'*4 + 1; toneKey = 4; return; // ế
        case 0x1EC6: case 0x1EC7: baseKey = 'e'*4 + 1; toneKey = 5; return; // ệ
        // i (base 'i' * 4 + 0)
        case 0x00CC: case 0x00EC: baseKey = 'i'*4; toneKey = 1; return; // ì
        case 0x1EC8: case 0x1EC9: baseKey = 'i'*4; toneKey = 2; return; // ỉ
        case 0x0128: case 0x0129: baseKey = 'i'*4; toneKey = 3; return; // ĩ
        case 0x00CD: case 0x00ED: baseKey = 'i'*4; toneKey = 4; return; // í
        case 0x1ECA: case 0x1ECB: baseKey = 'i'*4; toneKey = 5; return; // ị
        // o (base 'o' * 4 + 0)
        case 0x00D2: case 0x00F2: baseKey = 'o'*4; toneKey = 1; return; // ò
        case 0x1ECE: case 0x1ECF: baseKey = 'o'*4; toneKey = 2; return; // ỏ
        case 0x00D5: case 0x00F5: baseKey = 'o'*4; toneKey = 3; return; // õ
        case 0x00D3: case 0x00F3: baseKey = 'o'*4; toneKey = 4; return; // ó
        case 0x1ECC: case 0x1ECD: baseKey = 'o'*4; toneKey = 5; return; // ọ
        // ô (base 'o' * 4 + 1)
        case 0x00D4: case 0x00F4: baseKey = 'o'*4 + 1; toneKey = 0; return; // ô
        case 0x1ED2: case 0x1ED3: baseKey = 'o'*4 + 1; toneKey = 1; return; // ồ
        case 0x1ED4: case 0x1ED5: baseKey = 'o'*4 + 1; toneKey = 2; return; // ổ
        case 0x1ED6: case 0x1ED7: baseKey = 'o'*4 + 1; toneKey = 3; return; // ỗ
        case 0x1ED0: case 0x1ED1: baseKey = 'o'*4 + 1; toneKey = 4; return; // ố
        case 0x1ED8: case 0x1ED9: baseKey = 'o'*4 + 1; toneKey = 5; return; // ộ
        // ơ (base 'o' * 4 + 2)
        case 0x01A0: case 0x01A1: baseKey = 'o'*4 + 2; toneKey = 0; return; // ơ
        case 0x1EDC: case 0x1EDD: baseKey = 'o'*4 + 2; toneKey = 1; return; // ờ
        case 0x1EDE: case 0x1EDF: baseKey = 'o'*4 + 2; toneKey = 2; return; // ở
        case 0x1EE0: case 0x1EE1: baseKey = 'o'*4 + 2; toneKey = 3; return; // ỡ
        case 0x1EDA: case 0x1EDB: baseKey = 'o'*4 + 2; toneKey = 4; return; // ớ
        case 0x1EE2: case 0x1EE3: baseKey = 'o'*4 + 2; toneKey = 5; return; // ợ
        // u (base 'u' * 4 + 0)
        case 0x00D9: case 0x00F9: baseKey = 'u'*4; toneKey = 1; return; // ù
        case 0x1EE6: case 0x1EE7: baseKey = 'u'*4; toneKey = 2; return; // ủ
        case 0x0168: case 0x0169: baseKey = 'u'*4; toneKey = 3; return; // ũ
        case 0x00DA: case 0x00FA: baseKey = 'u'*4; toneKey = 4; return; // ú
        case 0x1EE4: case 0x1EE5: baseKey = 'u'*4; toneKey = 5; return; // ụ
        // ư (base 'u' * 4 + 1)
        case 0x01AF: case 0x01B0: baseKey = 'u'*4 + 1; toneKey = 0; return; // ư
        case 0x1EEA: case 0x1EEB: baseKey = 'u'*4 + 1; toneKey = 1; return; // ừ
        case 0x1EEC: case 0x1EED: baseKey = 'u'*4 + 1; toneKey = 2; return; // ử
        case 0x1EEE: case 0x1EEF: baseKey = 'u'*4 + 1; toneKey = 3; return; // ữ
        case 0x1EE8: case 0x1EE9: baseKey = 'u'*4 + 1; toneKey = 4; return; // ứ
        case 0x1EF0: case 0x1EF1: baseKey = 'u'*4 + 1; toneKey = 5; return; // ự
        // y (base 'y' * 4 + 0)
        case 0x1EF2: case 0x1EF3: baseKey = 'y'*4; toneKey = 1; return; // ỳ
        case 0x1EF6: case 0x1EF7: baseKey = 'y'*4; toneKey = 2; return; // ỷ
        case 0x1EF8: case 0x1EF9: baseKey = 'y'*4; toneKey = 3; return; // ỹ
        case 0x00DD: case 0x00FD: baseKey = 'y'*4; toneKey = 4; return; // ý
        case 0x1EF4: case 0x1EF5: baseKey = 'y'*4; toneKey = 5; return; // ỵ
        default:
            baseKey = (int)cp * 4;
            toneKey = 0;
            return;
    }
}

int SoSanhChuoiTiengViet(const char s1[], const char s2[]) {
    const unsigned char* p1 = (const unsigned char*)s1;
    const unsigned char* p2 = (const unsigned char*)s2;
    int firstToneDiff = 0;

    while (*p1 && *p2) {
        unsigned int cp1 = DocCodePointUTF8(p1);
        unsigned int cp2 = DocCodePointUTF8(p2);
        int b1, t1, b2, t2;
        PhanTichKyTuTiengViet(cp1, b1, t1);
        PhanTichKyTuTiengViet(cp2, b2, t2);
        if (b1 != b2) return (b1 < b2) ? -1 : 1;
        if (firstToneDiff == 0 && t1 != t2) {
            firstToneDiff = (t1 < t2) ? -1 : 1;
        }
    }

    if (*p1 == 0 && *p2 == 0) return firstToneDiff;
    return (*p1 == 0) ? -1 : 1;
}
