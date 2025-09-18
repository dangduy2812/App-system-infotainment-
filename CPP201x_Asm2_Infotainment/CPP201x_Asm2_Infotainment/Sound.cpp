#include "Sound.h"
#include <limits>   // numeric_limits
#include <iostream>
#include <iomanip>

using std::cin;
using std::cout;

// Constructor mặc định
Sound::Sound() : Setting(),
media_level(0), call_level(0), navi_level(0), notification_level(0) {
}

// Helper cục bộ: đọc số nguyên >= 0 với prompt giữ nguyên
static int checkInput(const char* prompt) {
    int v;
    for (;;) {
		cout << prompt; // nhập lời nhắc
        if (cin >> v && v >= 0) {
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // xoá buffer
            return v;
        }
        cout << "Nhap sai. Chi nhan so nguyen >= 0.\n";
		cin.clear(); // xoá lỗi
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // xoá buffer
    }
}

// Nhập thông tin Sound (giữ y nguyên lời nhắc)
void Sound::nhapThongTin() {
    media_level = checkInput("Nhap Media Volume Level: ");
    call_level = checkInput("Nhap Call Volume Level: ");
    navi_level = checkInput("Nhap Navigation Volume Level: ");
    notification_level = checkInput("Nhap Notification Volume Level: ");
}

// Xuất thông tin Sound (giữ nguyên độ rộng cột)
void Sound::xuatThongTin() const {
    Setting::xuatThongTin();
    cout << std::setw(8) << call_level
        << std::setw(8) << media_level
        << std::setw(8) << navi_level
        << std::setw(12) << notification_level
        << '\n';
}

// Getter và Setter
int Sound::get_media_level() const { return media_level; } // âm lượng Media
int Sound::get_call_level() const { return call_level; } // âm lượng Call
int Sound::get_navi_level() const { return navi_level; } // âm lượng Navigation
int Sound::get_notification_level() const { return notification_level; } // âm lượng Notification

void Sound::set_media_level(int data) { media_level = data; } // âm lượng Media
void Sound::set_call_level(int data) { call_level = data; } // âm lượng Call
void Sound::set_navi_level(int data) { navi_level = data; } // âm lượng Navigation
void Sound::set_notification_level(int data) { notification_level = data; } // âm lượng Notification
