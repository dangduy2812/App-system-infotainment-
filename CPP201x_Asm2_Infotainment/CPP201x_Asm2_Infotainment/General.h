#ifndef GENERAL_H_
#define GENERAL_H_

#include "Setting.h"
#include <string>
#include <iostream>
#include <iomanip>
#include <vector>

/* NOTE:
Cài đặt cho lớp General – dùng để nhập và xuất ngôn ngữ (language) và múi giờ (timeZone)
- Kế thừa từ Setting
- Dùng khi nhập phần General trong cài đặt xe
- Lấy danh sách từ: languageList, timezoneList (biến toàn cục)
*/

class CommonInfo; 

class General : public Setting {
public:
	// === Constructor & Destructor ===
    General();
    ~General() override = default;
	// === Nhập / Xuất thông tin ===
    void nhapThongTin() override;
    void xuatThongTin() const override;
	// === Getter / Setter ===
    std::string get_language() const;
    std::string get_timeZone() const;
    void set_timeZone(std::string data);
    void set_language(std::string data);

private:
	std::string timeZone; // múi giờ
	std::string language; // ngôn ngữ
};

#endif // GENERAL_H_
