#include "Display.h"
#include <regex> //

// === Constructor === 
Display::Display() : Setting() {
    light_level = 0;
    screen_light_level = 0;
    taplo_light_level = 0;
}

// === Destructor ===
Display::~Display() {}

//=== Getter ===
int Display::get_light_level() const {
    return light_level;
}

int Display::get_screen_light_level() const {
    return screen_light_level;
}

int Display::get_taplo_light_level() const {
    return taplo_light_level;
}

// === Setter ===
void Display::set_light_level(int data) {
    light_level = data;
}

void Display::set_screen_light_level(int data) {
    screen_light_level = data;
}

void Display::set_taplo_light_level(int data) {
    taplo_light_level = data;
}

// === Nhập thông tin Display và thông tin chủ xe ===

void Display::nhapThongTin() {
    // === Nhap thong tin DISPLAY ====

    regex re_level("^[0-9]{1,2}$"); // chỉ nhận 1 hoặc 2 chữ số (0..99)

    while (true) {
        cout << "Nhap Light Level (1-99): ";
        string input;
		getline(cin >> ws, input); // đọc cả dòng, bỏ qua khoảng trắng đầu

		if (regex_match(input, re_level)) { // kiểm tra regex 
            int val = stoi(input);
			if (val > 0 && val < 100) { // kiểm tra phạm vi
                light_level = val;
                break;
            }
        }
        cout << "Gia tri khong hop le. Vui long nhap so tu 1 den 99.\n";
    }

    while (true) {
        cout << "Nhap Screen Light Level (1-99): ";
        string input;
		getline(cin >> ws, input); // đọc cả dòng, bỏ qua khoảng trắng đầu

		if (regex_match(input, re_level)) { // kiểm tra regex
            int val = stoi(input);
			if (val > 0 && val < 100) { // kiểm tra phạm vi
                screen_light_level = val;
                break;
            }
        }
        cout << "Gia tri khong hop le. Vui long nhap so tu 1 den 99.\n";
    }

    while (true) {
        cout << "Nhap Taplo Light Level (1-99): ";
        string input;
		getline(cin >> ws, input); // đọc cả dòng, bỏ qua khoảng trắng đầu

		if (regex_match(input, re_level)) { // kiểm tra regex
            int val = stoi(input); 
            if (val > 0 && val < 100) { // kiểm tra phạm vi
                taplo_light_level = val;
                break;
            }
        }
        cout << "Gia tri khong hop le. Vui long nhap so tu 1 den 99.\n";
    }
}
// === Xuất thông tin ===
void Display::xuatThongTin() { 
    Setting::xuatThongTin();
	std::cout << std::setw(10) << light_level // set w=10 cho từng cột
        << std::setw(10) << screen_light_level
        << std::setw(10) << taplo_light_level
        << '\n';
}

