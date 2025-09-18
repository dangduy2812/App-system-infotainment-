#ifndef SOUND_H_
#define SOUND_H_

#include "Setting.h"
#include <string>
#include <iostream>
#include <iomanip>

/* NOTE:
Cài đặt cho lớp Sound – lưu thông tin âm lượng của các chức năng xe
- Kế thừa từ lớp Setting (chứa thông tin chủ xe)
- Quản lý 4 thông số âm thanh: Media, Call, Navigation, Notification
- Dùng khi nhập hoặc xuất phần Sound trong chương trình
*/

class Sound : public Setting {
public:
	// Constructor & Destructor
    Sound();
    ~Sound() override = default;
	// Nhập / Xuất thông tin Sound
    void nhapThongTin() override;
    void xuatThongTin() const override;
	// Getter / Setter
    int  get_media_level() const;
    int  get_call_level() const;
    int  get_navi_level() const;
    int  get_notification_level() const;

    void set_media_level(int data);
    void set_call_level(int data);
    void set_navi_level(int data);
    void set_notification_level(int data);

private:
	int media_level; // âm lượng Media
	int call_level; // âm lượng Call
	int navi_level; // âm lượng Navigation
	int notification_level; // âm lượng Notification
};

#endif // SOUND_H_
