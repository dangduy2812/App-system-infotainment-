#include <iostream>
#include <fstream>
#include <iomanip>
#include <regex>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>

#include "General.h"
#include "Display.h"
#include "Sound.h"
#include "CommonInfo.h"
#include "list.h"
#include "VehicleSetting.h"

/* NOTE:
File main.cpp – Chương trình chính
-Đây là điểm vào(entry point) của ứng dụng.
- Chứa toàn bộ hàm điều hướng menu, nhập / xuất dữ liệu,
đọc / ghi file, validate, sắp xếp.
- Điều phối chương trình (UI console + I/O file)
*/

using namespace std;

List<VehicleSetting> dsVehicle;          // danh sách xe
vector<CommonInfo> timezoneList;         // danh mục Timezone
vector<CommonInfo> languageList;         // danh mục Language

// ==== VALIDATION REGEX CHO COMMON ====
static const std::regex reMSCN(R"(^\d{8}$)"); // đúng 8 chữ số
static const std::regex reEmail(R"(^[A-Za-z0-9_]{3,}@[A-Za-z0-9]{3,8}\.[A-Za-z]{3,}$)"); // email hợp lệ

// 1) Menu & màn hình điều hướng
int  menu();
void NhapThongTinCaiDat();   // MH-2
void XuatThongTinCaiDat();   // MH-3
void XuatThongTatCaTinCaiDat();// in tất cả thông tin cài đặt

// 2) File I/O
void downloadTimeZone();// tải Timezone từ file timezone.txt
void downloadLanguage();// tải Language từ file language.txt
void readFileSetting();// đọc file setting.txt vào dsVehicle
void ghiFileSetting();// ghi dsVehicle vào file setting.txt

// 3) Helpers chung
int  findVehicleIndexByKey(const std::string& key);// tìm xe theo MSCN, trả về index hoặc -1 nếu không tìm thấy
bool inputMSCN(std::string& outputMSCN); // check & input MSCN
void inputOrUpdateCommon(VehicleSetting& v);// nhập hoặc cập nhật phần chung 
void copyCommonTo(Setting* s, const VehicleSetting& v); // copy phần chung từ VehicleSetting sang Setting*
void reloadList(); // tải lại danh sách Language từ file và sắp xếp

// 4) In tiêu đề bảng
void printHeaderDisplay();// in tiêu đề bảng Display (Owner , MSCN , ... light, screen, taplo)
void printHeaderSound(); // in tiêu đề bảng Sound ( Owner , MSCN , ... volume, bass, treble)
void printHeaderGeneral(); // in tiêu đề bảng General ( Owner , MSCN , ... timezone, language)

// 5) Sort
using VehiclePred = bool (*)(const VehicleSetting&, const VehicleSetting&); // Khai báo kiểu con trỏ hàm so sánh 2 VehicleSetting

void sortVehiclesBy(bool byName); // Hàm sắp xếp chính: byName=true thì theo tên, ngược lại theo MSCN
void sortTimezone(); // sắp xếp Timezone (giảm dần)
void sortLanguage(); // sắp xếp Language theo tên (A->Z)

/*
upsertVehicle() : Nếu xe đã tồn tại (theo PersonalKey) thì update, nếu chưa thì add mới .
*/
static void upsertVehicle(const VehicleSetting& vehicle) {
    int idx = findVehicleIndexByKey(vehicle.getPersonalKey());
    if (idx >= 0) {
        dsVehicle.set(idx, vehicle);
        std::cout << " -> Thong tin xe da duoc cap nhat\n";
    }
    else {
        dsVehicle.add(vehicle);
        std::cout << " -> Xe moi da duoc them\n";
    }
    ghiFileSetting();
}

int main() {
    cout << R"(
 _   _  ______     _______   _    _   ____   _   _    _______      ______  _    _  _   _   _____  __   __  
| | | ||  ____|   |__   __| | |  | | / __ \ | \ | |  /  _____|    |  ____|| |  | || \ | | |_   _| \ \ / /
| |_| || |__         | |    | |__| || |  | ||  \| |  |  |  __     | |__   | |  | ||  \| |   | |    \ V / 
|  _  ||  __|        | |    |  __  || |  | || . ` |  |  | |_ |    |  __|  | |  | || . ` |   | |     > <  
| | | || |____       | |    | |  | || |__| || |\  |  |  |__| |    | |     | |__| || |\  |  _| |_   / . \ 
|_| |_||______|      |_|    |_|  |_| \____/ |_| \_|   \______|    |_|      \____/ |_| \_| |_____| /_/ \_\ 
                                                       ___________                        
                                              __..--""""           """"--..__              
                                          _.-"""""""""""-----...      ______ `.            
                                       .-"                      l ,-""    \ "-.`.          
                                    .-"                         ; ;        ;   \ ""--.._   
                                  .'                           : :         |    ;      .l  
                            _.._.'                             ; ;  ___    |    ;    .' :  
                           (  .'                              : :  :   ".  :..-'   .'    ; 
                            )'                                | ;  ; __.'-"(     .'  .--.: 
                    ___...-'""""----....____          ______.-' :-/.'       \_.-'  .' .-.\l
            __..--""                        """"""""""          /\"          ;    / .gs./\;
        _.-"                                                   /  ;          |   . d$P"Tb  
     .-""-,                       ____                        /   |          :   ;:$$   $; 
   .'     ;                    ,""    ""--..__               /    :          |   $$$;   :$ 
  /"-._  /                     ;       ____..-'    .-"""-.  /     :          ;  _$$$;   :$ 
 :     ""--.._          ___....+---""""          .'  _._  \/      |         _:-" $$$;   :$ 
 ;                                              /  .d$$$b./       ;      .-".'   :$$$   $P 
:            .----...____                      :  dP' `T$P        |   .-" .' _.gd$$$$b_d$' 
;    __...---|    bug    |----....____         | :$     $b        : .'   (.-"  `T$$$$$$P'  
;  .';       '----...____;       /    "-.      ; $;     :$;_____..-"  .-"                  
: /  :                          /        \__..-':$       $$ ;-.    .-"                     
 Y    ;                        /          ;     $;       :$;|  `.-"                        
 :    :                       /           |     $$       $$;:.-"                           
 '$$$ggggp...____            /            :     :$;     :$$                                
  $$$$$$$$$$$$   """"----...:________....gggg$$$$$$     $$;                                
  'T$$$$$$$$P'                           T$$$$$$$$$b._.d$P                                 
    `T$$$$P'                              T$$$$$$$$$$$$$P                                  
                                           `T$$$$$$$$$P'

    )" << endl;
    system("pause");
    system("cls");
    // =================================
    downloadLanguage();// tải Language
    downloadTimeZone(); // tải Timezone
    readFileSetting();  // tải danh sách xe từ file setting.txt

    int selection = 0;
    do {
        selection = menu();
        switch (selection) {
        case 1: NhapThongTinCaiDat(); break;
        case 2: XuatThongTinCaiDat(); break;
        case 3: std::cout << "Tam biet!\n";  break;
        default: std::cout << "Lua chon khong hop le!\n";
        }
    } while (selection != 3);

    return 0;
}
// Hàm hiển thị menu chính và nhận lựa chọn
int menu() {
    // MH-1: Menu chính
    while (true) {
        system("cls");
        std::string input;
        std::cout << "\n--- SELECT MENU ---\n";
        std::cout << "1. Input setting information\n";
        std::cout << "2. Print setting information\n";
        std::cout << "3. Exit\n";
        std::cout << "Your selection: ";
        // Đọc cả dòng, tránh lỗi nếu nhập Ctrl+Z
        if (!std::getline(std::cin, input)) {
            std::cin.clear();
            continue;
        }
        // Kiểm tra regex
        static const std::regex re("^[1-3]$");
        if (std::regex_match(input, re)) {
            int selection = input[0] - '0';
            system("cls");
            return selection;
        }
        // Không hợp lệ
        std::cout << "Please enter a number from 1 to 3!\n";
        system("pause");
        system("cls");
    }
}

// === NHẬP THÔNG TIN CÀI ĐẶT
void NhapThongTinCaiDat() {
    while (true) {
        system("cls");
        std::string input;
        std::cout << "\n--- SELECT MENU ---\n";
        std::cout << "1. Display setting\n";
        std::cout << "2. Sound setting\n";
        std::cout << "3. General setting\n";
        std::cout << "4. All (Display + Sound + General)\n";
        std::cout << "0. Exit\n";
        std::cout << "==============================\n";
        std::cout << "Your selection: ";
        // Đọc cả dòng, tránh lỗi nếu nhập Ctrl+Z
        if (!std::getline(std::cin, input)) { std::cin.clear(); continue; }
        static const std::regex re("^[0-4]$");
        // Kiểm tra regex
        if (!std::regex_match(input, re)) {
            std::cout << "Please enter 0-4!\n";// regex chỉ nhận 0-4
            system("pause");
            system("cls");

            continue;
        }
        // Chuyển sang số nguyên
        int sel = stoi(input);
        if (sel == 0) return;

        // ==== 1) MSCN trước ====
        std::string mscn;
        if (!inputMSCN(mscn)) return;
        int idx = findVehicleIndexByKey(mscn);
        bool existed = (idx >= 0);

        // Xác định vị trí chèn
        int carIndex;
        if (existed) {
            carIndex = idx + 1;                // xe cũ, dùng vị trí sẵn có
        }
        else {
            carIndex = dsVehicle.size() + 1;   // xe mới, là dòng tiếp theo
        }
        VehicleSetting vehicle;
        if (existed) {
            vehicle = dsVehicle.get(idx);
            // MH-2.1 (display, sound , general) : Xe đã tồn tại, hỏi có cập nhật phần chung không 
            system("cls");
            std::cout << "--- Input "
                << (sel == 1 ? "Display" : (sel == 2 ? "Sound" : "General"))
                << " setting ---\n";
            
            cout << "Car index: " << carIndex << "\n";
            // Hỏi có cập nhật phần chung không
            while (true) {
                std::string ans;
                std::cout << "->Ban co muon cap nhat thong tin chung khong (Owner/email/...)? (Y/N): ";
                std::getline(std::cin, ans);// đọc cả dòng, tránh lỗi nếu nhập Ctrl+Z


                if (!ans.empty()) {
                    char c = std::tolower(ans[0]);// chuyển ký tự đầu thành chữ thường
                    if (c == 'y') {
                        inputOrUpdateCommon(vehicle);
                        break;   // cập nhật rồi THOÁT vòng lặp
                    }
                    else if (c == 'n') {
                        break;   // không cập nhật và cũng THOÁT vòng lặp
                    }
                }
                std::cout << "Vui long chi nhap Y/y hoac N/n!\n";
            }
        }
        else {
            vehicle.setPersonalKey(mscn);
            system("cls");
            // MH-2.2 (display, sound , general) : Xe mới, nhập phần chung luôn
            std::cout << "--- Input "
                << (sel == 1 ? "Display" : (sel == 2 ? "Sound" : "General"))
                << " setting ---\n";
            
            cout << "Car index: " << carIndex << "\n";
            std::cout << "MSCN chua ton tai. Tien hanh nhap thong tin...\n";
            inputOrUpdateCommon(vehicle);
        }

        // ==== 2) Nhập phần chi tiết ====
        switch (sel) {
        case 1: { // Display
            Setting* s = new Display();// tạo đối tượng Display bằng con trỏ Setting* (đa hình)
            copyCommonTo(s, vehicle);// copy phần chung từ vehicle sang s 
            s->nhapThongTin();// gọi hàm nhập thông tin (đa hình)
            vehicle.setDisplay(static_cast<Display*>(s));// gán con trỏ về đúng kiểu Display*
            break;
        }
        case 2: { // Sound  
            Setting* s = new Sound();// tạo đối tượng Display bằng con trỏ Setting* (đa hình)
            copyCommonTo(s, vehicle);// copy phần chung từ vehicle sang s 
            s->nhapThongTin();// gọi hàm nhập thông tin (đa hình)
            vehicle.setSound(static_cast<Sound*>(s));// gán con trỏ về đúng kiểu Display*
            break;
        }
        case 3: { // General tương tự trên
            // Hỏi có sort danh mục trước khi hiển thị không
            std::string sortAns;
            while (true) {
                std::cout << "Ban co muon sap xep danh sach Timezone/Language truoc khi hien thi?\n";
                std::cout << "1. Co\n";
                std::cout << "2. Khong\n";
                std::cout << "Lua chon cua ban (1-2): ";

                if (!std::getline(std::cin, sortAns)) { std::cin.clear(); continue; }// Đọc cả dòng, tránh lỗi nếu nhập Ctrl+Z
                if (std::regex_match(sortAns, std::regex("^[1-2]$"))) break;// regex nhận 1 và 2 
                std::cout << "Lua chon khong hop le, vui long nhap 1 hoac 2!\n";
            }
            if (sortAns == "1") {
                sortLanguage();// gọi sort Lang
                sortTimezone();// gọi sort TZ
            }
            else {
                reloadList();   // đạt lại list
            }
            // tạo đối tượng
            Setting* s = new General();
            copyCommonTo(s, vehicle);
            s->nhapThongTin();
            vehicle.setGeneral(static_cast<General*>(s));
            break;
        }
        case 4: { // All
            cout << "---Input All setting---\n";
            cout << "Car index: " << carIndex << "\n";
            std::string sortAns;
        
            // Display
            {
                Setting* s = new Display();
                copyCommonTo(s, vehicle);
                s->nhapThongTin();
                vehicle.setDisplay(static_cast<Display*>(s));
            }
            // Sound
            {
                Setting* s = new Sound();
                copyCommonTo(s, vehicle);
                s->nhapThongTin();
                vehicle.setSound(static_cast<Sound*>(s));
            }
            // General
            {
                std::cout << "Ban co muon sap xep danh sach Timezone/Language (y/n) khong ? ";
                std::getline(std::cin, sortAns);
                if (!sortAns.empty() && std::tolower(sortAns[0]) == 'y') {
                    sortLanguage();
                    sortTimezone();
                }
                Setting* s = new General();
                copyCommonTo(s, vehicle);
                s->nhapThongTin();
                vehicle.setGeneral(static_cast<General*>(s));
            }
            break;
        }
        default: break;
        }

        // ==== 3) Upsert ====
        upsertVehicle(vehicle);

        // Hỏi tiếp
        std::string cont;
        while (true) {
            std::cout << "Ban co muon tiep tuc nhap thong tin cho xe (Y/N)? ";
            if (!std::getline(std::cin, cont) || cont.empty()) { 
                std::cout << "Vui long nhap Y hoac N.\n";
                continue;
            }
            char c = std::tolower(cont[0]);
            if (c == 'y') {
                // tiếp tục xử lý
                break;
            }
            if (c == 'n') {
                return; // thoát chương trình hoặc hàm
            }
            std::cout << "Vui long nhap Y hoac N.\n";
        }
    }
}

void XuatThongTinCaiDat() {
    while (true) {
        system("cls");
        std::string input;

        std::cout << "===== SELECT MENU =====\n";
        std::cout << "1. Display\n";
        std::cout << "2. Sound\n";
        std::cout << "3. General\n";
        std::cout << "4. All\n";
        std::cout << "0. exit\n";
        std::cout << "==============================\n";
        std::cout << "Your selection: ";
        // Đọc 1 dòng từ bàn phím vào biến input
        if (!std::getline(std::cin, input))
        {
            std::cin.clear();// Xóa trạng thái lỗi của cin (ví dụ EOF, failbit)
            continue;  // Quay lại vòng lặp, yêu cầu nhập lại
        }
        // check regex
        if (!std::regex_match(input, std::regex("^[0-4]$"))) {
            std::cout << "Please enter 0-4!\n";
            system("pause");
            continue;
        }

        int sel = std::stoi(input);

        if (sel == 0) return;// ko chạy code bên dưới
        // Hỏi sắp xếp theo MSCN hay tên chủ xe
        if (dsVehicle.size() == 0) {
            std::cout << "Danh sach rong. Ban chua nhap thong tin xe nao.\n";
            system("pause");
            return;
        }
        int choice;
        bool byName = false;// mặc định là ko xếo
        while (true) {
            std::string sortChoice;
            std::cout << "Sap xep theo" << endl;
            std::cout << "(1) MSCN " << endl;
            std::cout << "(2) Ten chu xe" << endl;
            std::cout << "Lua chon cua ban (1-2): ";
            std::getline(std::cin, sortChoice);
            // check regex
            if (std::regex_match(sortChoice, std::regex("^[1-2]$"))) {
                choice = std::stoi(sortChoice);
                byName = (choice == 2);
                break; // nhập đúng thì thoát vòng lặp
            }
            std::cout << "Lua chon khong hop le! Vui long nhap 1 hoac 2.\n";
        }
        sortVehiclesBy(byName);  // Gọi hàm sort mới: true=theo tên, false=theo MSCN

        // MH - 3: Xuất thông tin theo lựa chọn
        switch (sel) {
        case 0: return;// Thoát menu xuất
        case 1: { // Xuất Display
            cout << "\n--- Output Display setting ---\n";
            printHeaderDisplay();        // In tiêu đề bảng Display
            bool printed = false;        // Cờ kiểm tra đã in dữ liệu chưa

            // Duyệt toàn bộ danh sách xe
            for (int i = 0; i < dsVehicle.size(); ++i) {
                const auto& v = dsVehicle.get(i);
                // Kiểm tra: nếu v.getDisplay() != nullptr
               // nghĩa là người dùng đã nhập thông tin Display cho xe này
                if (v.getDisplay()) { v.getDisplay()->xuatThongTin(); printed = true; }// Xuất thông tin chi tiết
            }// Nếu không có xe nào có Display
            if (!printed) std::cout << "Ban chua nhap thong tin cho tinh nang Display.\n";
            break;
        }
        case 2: {// Xuất Sound
            cout << "\n--- Output Sound setting ---\n";
            printHeaderSound();
            bool printed = false;
            for (int i = 0; i < dsVehicle.size(); ++i) {
                const auto& v = dsVehicle.get(i);
                // Kiểm tra: nếu v.getSound() != nullptr
               // chứng tỏ đã nhập Sound cho xe này
                if (v.getSound()) { v.getSound()->xuatThongTin(); printed = true; }
            }
            if (!printed) std::cout << "Ban chua nhap thong tin cho tinh nang Sound.\n";
            break;
        }
        case 3: { // Xuất General
            cout << "\n--- Output General setting ---\n";
            printHeaderGeneral();
            bool printed = false;
            for (int i = 0; i < dsVehicle.size(); ++i) {
                const auto& v = dsVehicle.get(i);
              // Kiểm tra: nếu v.getGeneral() != nullptr

                if (v.getGeneral()) { v.getGeneral()->xuatThongTin(); printed = true; }
            }
            if (!printed) std::cout << "Ban chua nhap thong tin cho tinh nang General.\n";
            break;
        }
        case 4: {
            // Xuất All
            // - Nếu module nullptr -> in "-" hoặc số 0 mặc định
            XuatThongTatCaTinCaiDat();
            break;
        }
        default:
            std::cout << "Lua chon khong hop le!\n";
            break;
        }

        std::cout << std::endl;
        system("pause");
    }
}
// hàm xuất tất cà thông tin 
void XuatThongTatCaTinCaiDat() {
    // khai báo std cục bộ 
    using std::cout;
    using std::left;
    using std::setw; 
    // kiểm tra thông tin 
    if (dsVehicle.size() == 0) {
        cout << "Ban chua nhap bat ky thong tin nao.\n";
        return;
    }
    // MH - 3.1 : toàn bộ setting
    cout << "--- All setting ---\n";
    cout << left
        << setw(18) << "Owner name"
        << setw(30) << "Email"
        << setw(14) << "Key number"
        << setw(12) << "ODO number"
        << setw(19) << "Remind service (km)"
        << setw(7) << "Light"
        << setw(13) << "Screen light"
        << setw(12) << "Taplo light"
        << setw(7) << "Media"
        << setw(6) << "Call"
        << setw(11) << "Navigation"
        << setw(13) << "Notification"
        << setw(12) << "Timezone"
        << setw(10) << "Language"
        << '\n';
    // xuất thông tin 
    for (int i = 0; i < dsVehicle.size(); ++i) {              // Lặp qua toàn bộ danh sách xe
        const auto& v = dsVehicle.get(i);                     // Lấy ra từng VehicleSetting

        const Setting* com = nullptr;                         // Biến tạm để giữ thông tin Common

        // lấy Common để xuất (Ưu tiên lấy Display/Sound/General) 
        if (v.getDisplay()) com = v.getDisplay();
        else if (v.getSound()) com = v.getSound();       
        else if (v.getGeneral()) com = v.getGeneral();
        // con trỏ riêng (Display/Sound/General)
        const Display* d = v.getDisplay();                    
        const Sound* so = v.getSound();                       
        const General* g = v.getGeneral();                   

        // ===== Lấy thông tin chung (Owner/Email/Key/ODO/Remind) =====

        std::string owner = com ? com->getCarName() : "-";    // Nếu có com thì lấy tên, không thì "-"
        std::string email = com ? com->getEmail() : "-";      // Email, nếu chưa có thì "-"
        std::string key = v.getPersonalKey();                 // Mã MSCN lấy trực tiếp từ VehicleSetting

        int odo = com ? com->getODO() : 0;                    // Số km ODO, mặc định = 0 nếu chưa nhập
        int remind = com ? com->getServiceRemind() : 0;       // Số km nhắc bảo dưỡng, mặc định = 0

        // ===== Lấy thông tin Display =====
        int light = d ? d->get_light_level() : 0;            // Độ sáng chung, nếu chưa nhập thì 0
        int screen = d ? d->get_screen_light_level() : 0;     // Độ sáng màn hình
        int taplo = d ? d->get_taplo_light_level() : 0;      // Độ sáng taplo

        // ===== Lấy thông tin Sound =====
        int media = so ? so->get_media_level() : 0;          // Âm lượng media
        int callv = so ? so->get_call_level() : 0;           // Âm lượng gọi điện
        int navi = so ? so->get_navi_level() : 0;           // Âm lượng điều hướng
        int notif = so ? so->get_notification_level() : 0;   // Âm lượng thông báo

        // ===== Lấy thông tin General =====
        std::string tz = "-";                                 // Múi giờ, mặc định "-"
        std::string lang = "-";                               // Ngôn ngữ, mặc định "-"
        if (g) {
            if (!g->get_timeZone().empty()) tz = g->get_timeZone(); // Nếu có thì lấy Timezone
            if (!g->get_language().empty()) lang = g->get_language(); // Nếu có thì lấy Language
        }

        // ===== In ra bảng theo từng cột cố định độ rộng =====
        cout << left                                           // Căn trái toàn bộ cột
            << setw(18) << owner                               // In tên chủ xe, rộng 18 ký tự
            << setw(30) << email                               // In email, rộng 30 ký tự
            << setw(14) << key                                 // In MSCN, rộng 14 ký tự
            << setw(12) << odo                                 // In số ODO, rộng 12 ký tự
            << setw(19) << remind                              // In số km nhắc bảo dưỡng, rộng 19 ký tự
            << setw(7) << light                               // In độ sáng, rộng 7 ký tự
            << setw(13) << screen                              // In độ sáng màn hình
            << setw(12) << taplo                               // In độ sáng taplo
            << setw(7) << media                               // In âm lượng media
            << setw(6) << callv                               // In âm lượng gọi điện
            << setw(11) << navi                                // In âm lượng điều hướng
            << setw(13) << notif                               // In âm lượng thông báo
            << setw(12) << tz                                  // In Timezone
            << setw(15) << lang                                // In Language
            << '\n';                                           // Xuống dòng cho xe tiếp theo
    }
}

// === Trim & Split  ===

// Hàm trim: xóa khoảng trắng thừa ở đầu và cuối chuỗi
static inline std::string trim(std::string s) {
    int a = s.find_first_not_of(" \t\r\n");    // tìm vị trí ký tự đầu tiên KHÔNG phải khoảng trắng
    int b = s.find_last_not_of(" \t\r\n");     // tìm vị trí ký tự cuối cùng KHÔNG phải khoảng trắng
    if (a == std::string::npos) return "";     // nếu toàn chuỗi chỉ có khoảng trắng -> trả về ""
    return s.substr(a, b - a + 1);             // cắt từ vị trí a đến b (bao gồm cả b)
}

// Hàm split: tách chuỗi theo ký tự phân cách 'delim'
static std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> out;              // mảng kết quả
    std::string cur;                           // chuỗi tạm giữ từng token
    for (char c : s) {                         // duyệt từng ký tự trong chuỗi
        if (c == delim) {                      // nếu gặp ký tự phân cách
            out.push_back(cur);                // đưa token hiện tại vào vector
            cur.clear();                       // reset để chuẩn bị cho token mới
        }
        else cur.push_back(c);                 // nếu không phải phân cách -> thêm vào token hiện tại
    }
    out.push_back(cur);                        // sau vòng lặp, thêm token cuối cùng vào
    return out;                                // trả về danh sách token
}

// Hàm đọc danh sách TimeZone từ file timezones.txt
void downloadTimeZone() {
    std::ifstream fin("timezones.txt");                // Mở file timezones.txt để đọc
    if (!fin) {                                        // Nếu chưa có file (lần chạy đầu)
        std::ofstream fout("timezones.txt");           // Tạo mới file timezones.txt để ghi
        const char* defaults[] = { 
          "(GMT-12:00) /  International Date Line West","(GMT-11:00) /  Midway Island, Samoa",
          "(GMT-10:00) /  Hawaii","(GMT-09:00) /  Alaska","(GMT-08:00) /  Tijuana, Baja California",
          "(GMT-07:00) /  Chihuahua, La Paz, Mazatlan - New","(GMT-06:00) /  Guadalajara, Mexico City, Monterrey - New",
          "(GMT-05:00) /  Eastern Time (US and Canada)","(GMT-04:00) /  Atlantic Time (Canada)",
          "(GMT-03:30) /  Newfoundland","(GMT-02:00) /  Mid-Atlantic",
          "(GMT-01:00) /  Azores","(GMT-00:00) /  Monrovia, Reykjavik","(GMT+01:00) /  Belgrade, Bratislava, Budapest, Ljubljana, Prague",
          "(GMT+02:00) /  Minsk","(GMT+03:00) /  Moscow, St. Petersburg, Volgograd",
          "(GMT+04:00) /  Abu Dhabi, Muscat","(GMT+04:30) /  Kabul","(GMT+05:00) /  Tashkent",
          "(GMT+05:30) /  Chennai, Kolkata, Mumbai, New Delhi","(GMT+05:45) /  Kathmandu",
          "(GMT+06:00) /  Astana, Dhaka","(GMT+06:30) /  Yangon (Rangoon) ",
          "(GMT+07:00) /  Bangkok, Hanoi, Jakarta","(GMT+08:00) /  Beijing, Chongqing, Hong Kong, Urumqi","(GMT+08:00) /  Irkutsk, Ulaanbaatar",
          "(GMT+09:00) /  Seoul","(GMT+09:30) /  Adelaide",
          "(GMT+10:00) /  Canberra, Melbourne, Sydney","(GMT+11:00) /  Magadan, Solomon Islands, New Caledonia",
          "(GMT+12:00) /  Fiji, Kamchatka, Marshall Is.","(GMT+13:00) /  Nuku'alofa"
        };
        for (auto s : defaults) fout << s << "\n";     // Ghi từng timezone vào file
        fout.close();                                  // Đóng file sau khi ghi xong

        fin.open("timezones.txt");                     // Mở lại file để đọc
        if (!fin) {                                    // Nếu vẫn không mở được
            std::cerr << "Khong the tao file timezones.txt\n";
            return;                                    // Thoát hàm
        }
    }

    std::string line;
    int count = 1;                                     // Đếm số thứ tự cho từng timezone
    while (std::getline(fin, line)) {                  // Đọc từng dòng trong file
        timezoneList.push_back(CommonInfo{             // Thêm vào danh sách timezoneList
            std::to_string(count++), line              // number = count, name = nội dung dòng
            });
    }
    fin.close();                                       // Đóng file sau khi đọc xong
}

// Hàm đọc danh sách Language từ file languages.txt
void downloadLanguage() {
    std::ifstream fin("languages.txt");                 // Mở file languages.txt để đọc
    if (!fin) {                                         // Nếu chưa có file (lần chạy đầu)
        std::ofstream fout("languages.txt");            // Tạo mới file languages.txt
        const char* defaults[] = {         
           "1 / Mandarin (entire branch)","2 / Spanish","3 / English","4 / Hindi","5 / Arabic","6 / Portuguese",
           "7 / Bengali","8 / Russian","9 / Japanese","10 / Punjabi","11 / German","12 / Javanese",
           "13 / Wu (inc. Shanghainese)","14 / Malay (inc. Indonesian and Malaysian)","15 / Telugu","16 / Vietnamese",
           "17 / Korean","18 / French","19 / Marathi","20 / Tamil","21 / Urdu","22 / Turkish",
           "23 / Italian","24 / Yue (inc. Cantonese)","25 / Thai","26 / Gujarati","27 / Jin","28 / Southern Min","29 / Persian","30 / Polish"
        };
        for (auto s : defaults) fout << s << "\n";      // Ghi từng dòng ngôn ngữ vào file
        fout.close();                                   // Đóng file sau khi ghi xong

        fin.open("languages.txt");                      // Mở lại file để đọc
        if (!fin) {                                     // Nếu vẫn không mở được thì báo lỗi
            std::cerr << "Khong the tao file languages.txt\n";
            return;
        }
    }
    // đọc file lang
    std::string line;
    while (std::getline(fin, line)) {                   // Đọc từng dòng trong file
        int pos = line.find('/');                       // Tìm ký tự '/' để tách số thứ tự và tên
        if (pos != std::string::npos) {                 // Nếu tìm thấy '/'

            std::string number = trim(line.substr(0, pos));   // lấy từ đầu đến pos ('/') : num
            std::string name = trim(line.substr(pos + 1));  // Lấy từ pos ('/') đến hết : name

            languageList.push_back(CommonInfo(number, name)); // Thêm vào danh sách languageList
        }
    }
    fin.close();                                        // Đóng file sau khi đọc xong
}

//================================
//=== KHỐI HÀM ĐỌC VÀ GHI FILE ===
//================================

// --- GHI toàn bộ thông tin ra file Setting.txt ---
void ghiFileSetting() {
    ofstream fout("Setting.txt");                        // Mở file để ghi (ghi đè toàn bộ)
    if (!fout.is_open()) {
        cerr << "Loi: Khong mo duoc file Setting.txt de ghi.\n";
        return;                                          // Nếu không mở được thì thoát
    }

    for (int i = 0; i < dsVehicle.size(); ++i) {         // Duyệt từng xe trong danh sách
        const auto& v = dsVehicle.get(i);

        // Lấy Common Info từ 1 module bất kỳ (ưu tiên Display -> Sound -> General)
        Setting* s = nullptr;
        if (v.getDisplay()) s = v.getDisplay();
        else if (v.getSound()) s = v.getSound();
        else if (v.getGeneral()) s = v.getGeneral();

        // Nếu có Setting thì lấy thông tin, nếu không thì mặc định rỗng/0
        std::string name = s ? s->getCarName() : "";
        std::string mail = s ? s->getEmail() : "";
        std::string msc = v.getPersonalKey();
        int odo = s ? s->getODO() : 0;
        int remind = s ? s->getServiceRemind() : 0;

        // --- Ghi phần Common ---
        fout << "Common:" << name << ";" << mail << ";"
            << msc << ";" << odo << ";" << remind << " | ";

        // --- Ghi phần General ---
        if (v.getGeneral()) {
            const General* gg = v.getGeneral();
            std::string lang = gg->get_language();
            std::string tz = gg->get_timeZone();

            // Nếu cả lang và tz đều rỗng -> ghi N/A
            if (lang.empty() && tz.empty())
                fout << "General:N/A | ";
            else
                fout << "General:" << lang << ";" << tz << " | ";
        }
        else {
            fout << "General:N/A | ";
        }

        // --- Ghi phần Sound ---
        if (v.getSound())
            fout << "Sound:"
            << v.getSound()->get_call_level() << ";"
            << v.getSound()->get_media_level() << ";"
            << v.getSound()->get_navi_level() << ";"
            << v.getSound()->get_notification_level() << " | ";
        else
            fout << "Sound:N/A | ";

        // --- Ghi phần Display ---
        if (v.getDisplay())
            fout << "Display:"
            << v.getDisplay()->get_light_level() << ";"
            << v.getDisplay()->get_screen_light_level() << ";"
            << v.getDisplay()->get_taplo_light_level();
        else
            fout << "Display:N/A";

        fout << "\n";                                    // Xuống dòng cho xe tiếp theo
    }
    fout.close();                                        // Đóng file sau khi ghi xong
}
// --- ĐỌC dữ liệu từ file Setting.txt và nạp vào dsVehicle ---
void readFileSetting() {
    std::ifstream fin("Setting.txt");                    // Mở file để đọc
    if (!fin.is_open()) return;                          // Nếu không mở được thì thoát

    std::string line;
    while (std::getline(fin, line)) {                    // Đọc từng dòng trong file
        if (trim(line).empty()) continue;                // Bỏ qua dòng trống

        // --- Tách thành 4 phần: Common | General | Sound | Display ---
        auto sections = split(line, '|');

        std::string commonPart, genPart, soundPart, dispPart;   // Biến tạm giữ nội dung từng phần

        for (auto& sec : sections) {
            auto s = trim(sec);                                 // Xóa khoảng trắng thừa

            if (s.find("Common:") == 0)                         // Nếu chuỗi bắt đầu bằng "Common:"
                commonPart = trim(s.substr(7));                 // Bỏ "Common:" (7 ký tự) -> lấy dữ liệu phía sau

            else if (s.find("General:") == 0)                   // Nếu chuỗi bắt đầu bằng "General:"
                genPart = trim(s.substr(8));                    // Bỏ "General:" (8 ký tự) -> lấy dữ liệu phía sau

            else if (s.find("Sound:") == 0)                     // Nếu chuỗi bắt đầu bằng "Sound:"
                soundPart = trim(s.substr(6));                  // Bỏ "Sound:" (6 ký tự) -> lấy dữ liệu phía sau

            else if (s.find("Display:") == 0)                   // Nếu chuỗi bắt đầu bằng "Display:"
                dispPart = trim(s.substr(8));                   // Bỏ "Display:" (8 ký tự) -> lấy dữ liệu phía sau
        }

        // --- Biến chung để gán vào tất cả module ---
        std::string msc, name, mail;
        int odo = 0, remind = 0;

        // --- Parse phần Common ---

        if (!commonPart.empty() && commonPart != "N/A") {    // Nếu phần Common không rỗng và không phải "N/A"
            auto c = split(commonPart, ';');                 // Tách chuỗi Common thành nhiều phần nhỏ bằng dấu ';'

            if (c.size() >= 5) {                             // Đảm bảo có ít nhất 5 trường dữ liệu
                name = trim(c[0]);                         // Trường 1: Tên chủ xe
                mail = trim(c[1]);                         // Trường 2: Email
                msc = trim(c[2]);                         // Trường 3: Mã số cá nhân (MSCN)
                odo = std::stoi(trim(c[3]));              // Trường 4: Số km ODO (chuyển string -> int)
                remind = std::stoi(trim(c[4]));              // Trường 5: Km nhắc bảo dưỡng (chuyển string -> int)
            }
        }

        // --- Tạo đối tượng General nếu có dữ liệu ---
        General* g = nullptr; // tạo nullpoiter
        if (!genPart.empty() && genPart != "N/A" && genPart != "N/A;N/A") {
            auto v = split(genPart, ';');
            g = new General(); // g biến tạm giữ đối tượng General khi parse từ file
            // phần chung 
            g->setCarName(name);
            g->setEmail(mail);
            g->setPersonalKey(msc);
            g->setODO(odo);
            g->setServiceRemind(remind);
            // phần lang và Tz
            if (v.size() >= 1 && v[0] != "N/A") g->set_language(trim(v[0])); // loại bỏ khoản trắng tại [0] (lang)
            if (v.size() >= 2 && v[1] != "N/A") g->set_timeZone(trim(v[1])); // loại bỏ khoản trắng tại [1] (tz)
        }

        // --- Tạo đối tượng Sound nếu có dữ liệu ---
        Sound* s = nullptr;
        if (!soundPart.empty() && soundPart != "N/A") {
            auto v = split(soundPart, ';');
            if (v.size() >= 4) {
                s = new Sound(); //  s biến tạm giữ đối tượng Sound khi parse từ file
                // phần chung 
                s->setCarName(name);
                s->setEmail(mail);
                s->setPersonalKey(msc);
                s->setODO(odo);
                s->setServiceRemind(remind);
                // phần riêng
                s->set_call_level(std::stoi(trim(v[0])));
                s->set_media_level(std::stoi(trim(v[1])));
                s->set_navi_level(std::stoi(trim(v[2])));
                s->set_notification_level(std::stoi(trim(v[3])));
            }
        }

        // --- Tạo đối tượng Display nếu có dữ liệu ---
        Display* d = nullptr;
        if (!dispPart.empty() && dispPart != "N/A") {
            auto v = split(dispPart, ';');
            if (v.size() >= 3) {
                d = new Display();  //  d biến tạm giữ đối tượng Sound khi parse từ file
                // phần chung
                d->setCarName(name);
                d->setEmail(mail);
                d->setPersonalKey(msc);
                d->setODO(odo);
                // phần riêng
                d->setServiceRemind(remind);
                d->set_light_level(std::stoi(trim(v[0])));
                d->set_screen_light_level(std::stoi(trim(v[1])));
                d->set_taplo_light_level(std::stoi(trim(v[2])));
            }
        }

        // --- Gộp các module vào 1 VehicleSetting ---
        if (!msc.empty()) {                              // Nếu có mã số cá nhân (MSCN) hợp lệ
            VehicleSetting vs;                           // Tạo 1 object VehicleSetting mới (xe mới)

            vs.setPersonalKey(msc);                      // Gán MSCN cho xe (khóa định danh duy nhất)

            if (d) vs.setDisplay(d);                     // Nếu có module Display (khác nullptr) -> gắn vào xe
            if (s) vs.setSound(s);                       // Nếu có module Sound   (khác nullptr) -> gắn vào xe
            if (g) vs.setGeneral(g);                     // Nếu có module General (khác nullptr) -> gắn vào xe

            dsVehicle.add(vs);                           // Thêm xe này vào danh sách chính dsVehicle
        }

    }

    fin.close();                                         // Đóng file sau khi đọc xong
}

// Helper: lệnh tìm kiếm 
int findVehicleIndexByKey(const std::string& key) {
    for (int i = 0; i < dsVehicle.size(); ++i) // duyện từng phần trong 
        if (dsVehicle.get(i).getPersonalKey() == key) return i;
    return -1;
}
//=========================
//=== KHỐI HÀM VALIDATE ===
//=========================

// Hàm nhập và kiểm tra mã số cá nhân (MSCN)
bool inputMSCN(std::string& out_mscn) {
    std::string s;
    while (true) {
        std::cout << "Nhap ma so ca nhan (8 chu so): ";
        if (!std::getline(std::cin, s)) {          // Đọc nguyên dòng từ bàn phím
            std::cin.clear();                      // Nếu lỗi -> reset trạng thái
            continue;                              // Quay lại nhập lại
        };
        if (std::regex_match(s, reMSCN))           // Kiểm tra bằng regex (đúng 8 chữ số)
        {
            out_mscn = s;                          // Gán giá trị ra biến kết quả
            return true;                           // Hợp lệ -> thoát hàm
        };
        std::cout << "MSCN khong hop le. Vui long nhap 8 chu so!\n";
    }
}

// Hàm nhập hoặc cập nhật thông tin chung (Owner/Email/ODO/Remind)
void inputOrUpdateCommon(VehicleSetting& v) {
    // --- Biến tạm ---
    std::string name, email, line;   // chuỗi để lưu Owner, Email, nhập ODO/Remind
    int odo = 0, remind = 0;         // số km ODO và km nhắc bảo dưỡng

    // ===== Nhập tên chủ xe =====
    while (true) {
        std::cout << "Owner name : ";
        std::getline(std::cin, name);
        name = trim(name);              // bỏ khoảng trắng đầu/cuối
        if (!name.empty()) break;       // nếu không rỗng thì thoát
        std::cout << "Ten khong duoc rong!\n";
    }

    // ===== Nhập email =====
    while (true) {
        std::cout << "Email (abc@xyz.com): ";
        std::getline(std::cin, email);
        if (std::regex_match(email, reEmail)) break;   // kiểm tra định dạng email bằng regex
        std::cout << "Email khong dung dinh dang!\n"; // báo lỗi nếu sai
    }

    // ===== Nhập ODO (>=0) =====
    while (true) {
        std::cout << "ODO Number (>=0): ";
        std::getline(std::cin, line);

        // kiểm tra: không rỗng và toàn ký tự số
        if (!line.empty() && std::all_of(line.begin(), line.end(), ::isdigit)) {
            try {
                odo = std::stoi(line);   // chuyển string -> int
                if (odo >= 0) break;     // nếu số hợp lệ thì thoát vòng lặp
            }
            catch (...) {                // nếu stoi() ném lỗi (chuỗi không hợp lệ)
                std::cout << "Gia tri khong hop le. Vui long nhap so nguyen >= 0.\n";
            }
        }
        std::cout << "Gia tri khong hop le. Vui long nhap so nguyen >= 0.\n";
    }

    // ===== Nhập số km nhắc bảo dưỡng (>=0) =====
    while (true) {
        std::cout << "Remind service(km >=0): ";
        std::getline(std::cin, line);

        if (!line.empty() && std::all_of(line.begin(), line.end(), ::isdigit)) {
            try {
                remind = std::stoi(line);   // chuyển sang số nguyên
                if (remind >= 0)            // hợp lệ -> thoát
                    break;
            }
            catch (...) {}                  // stoi() lỗi thì bỏ qua
        }
        std::cout << "Gia tri khong hop le. Vui long nhap so nguyen >= 0.\n";
    }

    // ===== Cập nhật thông tin chung vào Setting con =====
    Setting* tgt = nullptr;
    if (v.getDisplay())
        tgt = v.getDisplay();      // ưu tiên gán vào Display nếu có
    else if (v.getSound())
        tgt = v.getSound();        // nếu không thì Sound
    else if (v.getGeneral())
        tgt = v.getGeneral();      // nếu không thì General
    else {
        // Nếu chưa có module nào, tạo mới 1 General để chứa Common Info
        General* gtmp = new General();
        gtmp->setCarName(name);
        gtmp->setEmail(email); 
        gtmp->setODO(odo);
        gtmp->setServiceRemind(remind);
        gtmp->setPersonalKey(v.getPersonalKey());
        v.setGeneral(gtmp);        // gán module General này cho VehicleSetting
        return;                    // xong rồi thì kết thúc
    }

    // Nếu đã có module sẵn thì chỉ cần cập nhật lại dữ liệu
    tgt->setCarName(name);
    tgt->setEmail(email);
    tgt->setODO(odo);
    tgt->setServiceRemind(remind);
}


// Hàm phụ trợ công cụ
// copy thông tin chung từ một Setting con bất kỳ (ưu tiên Display -> Sound -> General) sang Setting s
void copyCommonTo(Setting* s, const VehicleSetting& v) {

    Setting* base = nullptr;                       // Con trỏ tạm để trỏ vào module chứa Common Info
    if (v.getDisplay())
        base = v.getDisplay();                     // Ưu tiên lấy Display nếu có
    else if (v.getSound())
        base = v.getSound();                       // Nếu không có Display, lấy Sound
    else if (v.getGeneral())
        base = v.getGeneral();                     // Nếu không có cả Display/Sound, lấy General

    s->setPersonalKey(v.getPersonalKey());         // Gán mã số cá nhân từ VehicleSetting sang Setting mới

    if (base) {                                    // Nếu tìm thấy module chứa Common Info
        s->setCarName(base->getCarName());         // Copy tên chủ xe
        s->setEmail(base->getEmail());             // Copy email
        s->setODO(base->getODO());                 // Copy số km ODO
        s->setServiceRemind(base->getServiceRemind()); // Copy số km nhắc bảo dưỡng
    }
}
// Trả về con trỏ Setting chứa Common Info (ưu tiên Display -> Sound -> General)
// phục vụ cho các hàm so sánh (sort), in dữ liệu, hoặc xử lý chung
static const Setting* getCommonSetting(const VehicleSetting& v) {
    if (v.getDisplay()) return v.getDisplay();
    if (v.getSound())   return v.getSound();
    if (v.getGeneral()) return v.getGeneral();
    return nullptr;
}

//==============================
//== NHÓM HÀM XUẤT THÔNG TIN  ==
//==============================
// === In Header Display ===
void printHeaderDisplay() {
    using std::setw;
    std::cout << std::left
        << setw(20) << "Owner"
        << setw(12) << "MSCN"
        << setw(28) << "Email"
        << setw(10) << "ODO"
        << setw(12) << "Remind"
        << setw(10) << "Light"
        << setw(10) << "Screen"
        << setw(10) << "Taplo" << '\n';
}
// === In Header Sound ===
void printHeaderSound() {
    using std::setw;
    std::cout << std::left
        << setw(20) << "Owner"
        << setw(12) << "MSCN"
        << setw(28) << "Email"
        << setw(10) << "ODO"
        << setw(12) << "Remind"
        << setw(8) << "Call"
        << setw(8) << "Media"
        << setw(8) << "Navi"
        << setw(12) << "Notify" << '\n';
}
// === In Header General ===
void printHeaderGeneral() {
    using std::setw;
    std::cout << std::left
        << setw(20) << "Owner"
        << setw(12) << "MSCN"
        << setw(28) << "Email"
        << setw(10) << "ODO"
        << setw(12) << "Remind"
        << setw(20) << "Timezone"
        << setw(10) << "Language" << '\n';
}

// Bubble-sort theo MSCN hoặc tên chủ xe
// ===== SORT VEHICLE bằng callback (function pointer) =====    
// Hàm bubble sort template
template <typename T, typename Compare>
void bubbleSortGeneric(List<T>& list, Compare cmp) {
    int n = list.size();                          // lấy kích thước danh sách
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            const T& a = list.get(j);             // phần tử thứ j
            const T& b = list.get(j + 1);         // phần tử thứ j+1
            if (cmp(b, a)) {                      // nếu b < a theo tiêu chí so sánh
                list.Sap_Xep(j, j + 1);           // đổi chỗ 2 phần tử
            }
        }
    }
}

// Overload cho std::vector<T> (dùng với vector chuẩn của STL)
template <typename T, typename Compare>
void bubbleSortGeneric(std::vector<T>& list, Compare cmp) {
    int n = static_cast<int>(list.size());        // lấy kích thước vector
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            if (cmp(list[j + 1], list[j])) {      // nếu phần tử sau < phần tử trước
                std::swap(list[j], list[j + 1]);  // đổi chỗ bằng swap chuẩn
            }
        }
    }
}

// Comparator: so sánh theo MSCN (PersonalKey) tăng dần
bool compareByMSCN(const VehicleSetting& a, const VehicleSetting& b) {
    return a.getPersonalKey() < b.getPersonalKey();
}

// Comparator: so sánh theo tên chủ xe tăng dần
bool compareByOwnerName(const VehicleSetting& a, const VehicleSetting& b) {
    std::string na, nb;
    if (auto sa = getCommonSetting(a)) na = sa->getCarName(); // lấy tên chủ xe từ a
    if (auto sb = getCommonSetting(b)) nb = sb->getCarName(); // lấy tên chủ xe từ b
    return na < nb;                                          // so sánh chuỗi A-Z
}

// Hàm sắp xếp danh sách dsVehicle theo tên hoặc MSCN
// byName = true  -> sort theo tên chủ xe
// byName = false -> sort theo MSCN
void sortVehiclesBy(bool byName) {
    bubbleSortGeneric(dsVehicle, byName ? compareByOwnerName : compareByMSCN);
}

// ===== SORT LANGUAGE/TIMEZONE =====

// Sắp xếp danh sách ngôn ngữ theo tên A-Z
void sortLanguage() {
    bubbleSortGeneric(languageList, [](const CommonInfo& a, const CommonInfo& b) {
        return a.getName() < b.getName();         // so sánh chuỗi tên ngôn ngữ
        });
}

// Hàm phụ trợ: phân tích chuỗi timezone để lấy phần số (ví dụ "GMT+07:00" -> +7)
int parseTimezone(const std::string& tz) {
    auto pos = tz.find("GMT");                  // tìm vị trí chuỗi "GMT"
    if (pos == std::string::npos) return 0;       // nếu không tìm thấy -> mặc định 0

    std::string offset = tz.substr(pos + 3);      // lấy phần phía sau "GMT" (vd: "+07:00")
    return std::stoi(offset);                     // chuyển thành số nguyên (+7 hoặc -3)
}

// Sắp xếp timezone
void sortTimezone() {
    bubbleSortGeneric(timezoneList, [](const CommonInfo& a, const CommonInfo& b) {
        return parseTimezone(a.getName()) > parseTimezone(b.getName());
        });
}

// Khôi phục danh sách ngôn ngữ và timezone về trạng thái ban đầu

void reloadList() {
    languageList.clear();
    downloadLanguage();       // tải lại ngôn ngữ từ languages.txt
    timezoneList.clear();
    downloadTimeZone();       // tải lại timezone từ timezones.txt
}