#include "VehicleSetting.h"
// Khởi tạo mặc định: tất cả con trỏ nullptr, personal_key rỗng
VehicleSetting::VehicleSetting()
    : display(nullptr), sound(nullptr), general(nullptr), personal_key("") {}
// Constructor có tham số: gán các module cài đặt, tự lấy personal_key
VehicleSetting::VehicleSetting(Display* d, Sound* s, General* g)
    : display(d), sound(s), general(g) {
    if (d) personal_key = d->getPersonalKey(); // ưu tiên lấy từ Display
    else if (s) personal_key = s->getPersonalKey();  // hoặc Sound
    else if (g) personal_key = g->getPersonalKey();// hoặc General 
    else personal_key.clear(); // nếu không có gì thì rỗng
}

// ===== Getter / Setter =====
void VehicleSetting::setDisplay(Display* d) { display = d; }  // gán con trỏ Display
void VehicleSetting::setSound(Sound* s)     { sound   = s; }// gán con trỏ Sound
void VehicleSetting::setGeneral(General* g) { general = g; }  // gán con trỏ General

Display* VehicleSetting::getDisplay() const { return display; } // trả về con trỏ Display
Sound*   VehicleSetting::getSound()   const { return sound; }  // trả về con trỏ Sound
General* VehicleSetting::getGeneral() const { return general; } // trả về con trỏ General

void VehicleSetting::setPersonalKey(std::string key) { personal_key = std::move(key); }// gán mã xe
std::string VehicleSetting::getPersonalKey() const   { return personal_key; }    // lấy mã xe
