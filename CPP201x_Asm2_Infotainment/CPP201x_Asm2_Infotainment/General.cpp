// General.cpp - Cài đặt cho lớp General (thuộc Setting), xử lý timeZone và language

#include "General.h"
#include "CommonInfo.h"

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <limits>
#include <cctype>  // dùng cho isspace

using std::cout;
using std::cin;
using std::left;
using std::setw;

// Biến global (từ main)
extern std::vector<CommonInfo> timezoneList;  // danh sách múi giờ
extern std::vector<CommonInfo> languageList;  // danh sách ngôn ngữ

// Constructor
General::General() : Setting(), timeZone(), language() {}  // khởi tạo rỗng

// Helper: in danh sách 2 cột
static void printTwoColumns(const std::vector<CommonInfo>& list,
    int col1WidthName, int col1WidthIdx,
    int col2WidthName, int col2WidthIdx)
{
    int n = static_cast<int>(list.size());     // số lượng phần tử
    int half = (n + 1) / 2;                    // chia đôi danh sách (trái/phải)

    for (int i = 0; i < half; ++i) {
        int leftIdx = i;
        int rightIdx = i + half;

        // Cột trái
        cout << left // Thiết lập canh trái cho toàn bộ dòng in
			<< setw(col1WidthIdx) << std::to_string(leftIdx + 1) + ". " // số thứ tự
			<< setw(col1WidthName) << list[leftIdx].getName(); // tên mục

        // Cột phải (nếu còn)
        if (rightIdx < n) {
            cout << left
                << setw(col2WidthIdx) << std::to_string(rightIdx + 1) + ". "
                << setw(col2WidthName) << list[rightIdx].getName();
        }

        cout << '\n';
    }
}

// Helper: chọn số thứ tự (trả về index 0-based)
static int readChoiceIndex(const char* prompt, int maxIdxInclusive) {
    int choice;
    while (true) {
        cout << prompt;
		if (cin >> choice && choice >= 1 && choice <= maxIdxInclusive) { // kiểm tra hợp lệ
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // xoá buffer
            return choice - 1;  // trả về chỉ số 0-based
        }
        cout << "Lua chon khong hop le. Nhap lai.\n";
        cin.clear();  // xoá lỗi
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // xoá buffer
    }
}

// Hàm nhập thông tin General
void General::nhapThongTin() {
    // === Chọn Timezone ===
    cout << "\n-- LUA CHON TIMEZONE --\n";
    printTwoColumns(timezoneList, 58, 5, 58, 5);  // in danh sách timezone 2 cột

    int tzIndex = readChoiceIndex("Chon so thu tu timezone: ", static_cast<int>(timezoneList.size())); // chọn index 0-based từ người dùng

    std::string rawTz = timezoneList[tzIndex].getName();  // lấy chuỗi gốc từ danh sách timezone, dạng "GMT+07:00 / Hanoi"

    // giữ lại phần trước dấu '/'
    auto slashPos = rawTz.find('/');                     // auto là kiểu số nguyên không âm, dùng để lưu chỉ số vị trí trong chuỗi
	// . find là hàm thành viên của lớp std::string
    // trả về vị trí của ký tự đầu tiên tìm thấy, hoặc npos nếu không tìm thấy

    if (slashPos != std::string::npos)
        rawTz = rawTz.substr(0, slashPos);                 // nếu có dấu '/', chỉ giữ phần trước dấu đó

    // xóa khoảng trắng bên phải
    while (!rawTz.empty() && std::isspace(rawTz.back()))  // kiểm tra ký tự cuối là khoảng trắng
        rawTz.pop_back();                                  // xoá từng ký tự khoảng trắng từ cuối chuỗi
	// . back() trả về tham chiếu đến ký tự cuối cùng của chuỗi
	// . pop_back() xoá ký tự cuối cùng của chuỗi. Cả 2 đầu là 1 hàm thành viên của std::string


    timeZone = rawTz;    // gán kết quả đã xử lý vào biến timeZone
    system("cls");       // xóa màn hình console để hiển thị tiếp phần language


    // === Chọn Language ===
    cout << "\n-- LUA CHON LANGUAGE --\n";
    printTwoColumns(languageList, 38, 5, 38, 5);  // in danh sách language 2 cột 

	int langIndex = readChoiceIndex("Chon so thu tu language: ", static_cast<int>(languageList.size())); // chọn index 0-based từ người dùng
    language = languageList[langIndex].getName();  // lưu tên ngôn ngữ

    system("cls");
}

// Hàm xuất thông tin General
void General::xuatThongTin() const {
    Setting::xuatThongTin();  // in phần chung
    cout << setw(20) << timeZone    // in timezone
        << setw(10) << language    // in language
        << '\n';
}


// Getter / Setter
std::string General::get_language() const { return language; }
std::string General::get_timeZone() const { return timeZone; }

void General::set_language(std::string data) { language = std::move(data); } // dùng move để tránh copy chuỗi tiết kiệm bộ nhớ
void General::set_timeZone(std::string data) { timeZone = std::move(data); }
