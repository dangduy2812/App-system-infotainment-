#include "Setting.h"
#include <regex>      // dùng cho kiểm tra định dạng input
#include <limits>     // dùng cho std::numeric_limits
#include <iostream>
#include <iomanip>

using std::cin;
using std::cout;
// Constructor 
Setting::Setting()
    : car_name(""), personal_key(""), email(""), odo(0), service_remind(0) {
}


// Các hàm kiểm tra hợp lệ
bool Setting::isValidPersonalKey(const std::string& s) {
	static const std::regex re(R"(^\d{8}$)"); // đúng 8 chữ số \d là chữ số, {8} là đúng 8 lần $ là kết thúc chuỗi
    return std::regex_match(s, re);
}

bool Setting::isValidEmail(const std::string& s) {
    // Trước @: >=3 [A-Za-z0-9_]
    // Sau @ : 3..8 [A-Za-z0-9]
    // Đuôi  : >=3 [A-Za-z]
    static const std::regex re(R"(^[A-Za-z0-9_]{3,}@[A-Za-z0-9]{3,8}\.[A-Za-z]{3,}$)");
    return std::regex_match(s, re);
}


// ===== Getter =====
std::string Setting::getCarName()     const { return car_name; }
std::string Setting::getPersonalKey() const { return personal_key; }
std::string Setting::getEmail()       const { return email; }
int Setting::getODO()         const { return odo; }
int Setting::getServiceRemind() const { return service_remind; }

// ===== Setter =====
void Setting::setCarName(const std::string& v) { car_name = v; }
void Setting::setPersonalKey(const std::string& v) { personal_key = v; }
void Setting::setEmail(const std::string& v) { email = v; }
void Setting::setODO(int v) { odo = v; }
void Setting::setServiceRemind(int v) { service_remind = v; }


// ===== Nhập/ Xuất phần Common =====
void Setting::nhapThongTin() {
    // Tên chủ xe (nhận cả khoảng trắng)
    cout << "Nhap ten chu xe: ";
    std::string name;
    std::getline(cin >> std::ws, name);
    setCarName(name);

    // Mã số cá nhân 8 chữ số
    std::string key;
    do {
        cout << "Nhap ma so ca nhan (8 chu so): ";
        std::getline(cin >> std::ws, key);
        if (!isValidPersonalKey(key)) cout << "MSCN khong hop le! Vui long nhap 8 chu so.\n";
    } while (!isValidPersonalKey(key));
    setPersonalKey(key);

    // Email hợp lệ
    std::string mail;
    do {
        cout << "Nhap email (abc@xyz.com): ";
        std::getline(cin >> std::ws, mail);
        if (!isValidEmail(mail)) cout << "Email khong dung dinh dang!\n";
    } while (!isValidEmail(mail));
    setEmail(mail);

    // ODO (>=0)
    int odo_val;
    while (true) {
        cout << "Nhap ODO (>=0): ";
        if (cin >> odo_val && odo_val >= 0) { setODO(odo_val); break; }
        cout << "Loi: Vui long nhap so nguyen >= 0.\n";
		cin.clear(); // xoá lỗi
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // xoá buffer
    }

    // Service remind (>=0)
    int remind_val;
    while (true) {
        cout << "Nhap so km toi han bao duong (>=0): ";
        if (cin >> remind_val && remind_val >= 0) { setServiceRemind(remind_val); break; }
        cout << "Loi: Vui long nhap so nguyen >= 0.\n";
		cin.clear(); // xoá lỗi
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // xoá buffer
    }

    // Dọn phần còn lại của dòng
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
// In phần Common theo cột 
void Setting::xuatThongTin() const {
    cout << std::left
        << std::setw(20) << getCarName() // xuat ten chu xe 
		<< std::setw(12) << getPersonalKey() // xuat ma so ca nhan
		<< std::setw(28) << getEmail() // xuat email
		<< std::setw(10) << getODO() // xuat ODO
		<< std::setw(12) << getServiceRemind(); // xuat remind 
}
