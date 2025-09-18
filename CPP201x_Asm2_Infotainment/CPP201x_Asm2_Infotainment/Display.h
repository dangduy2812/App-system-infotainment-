#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "Setting.h"
#include <iostream>
#include <string>
using namespace std;

/* NOTE:
Lưu thông tin cài đặt hiển thị cho xe (Display setting)
- Kế thừa từ lớp Setting
- Quản lý 3 thông số: brightness, contrast, light level
- Dùng khi người dùng chọn nhập hoặc xuất thông tin Display
*/

class Display : public Setting{

public:
	// === Constructor ===
	Display();
	// === Destructor ===
	~Display();
	// === Nhập / Xuất thông tin ===
	void nhapThongTin();
	void xuatThongTin();
	// === Getter / Setter ===
	int get_light_level()const;
	int get_screen_light_level()const;
	int get_taplo_light_level()const;

	void set_light_level(int data);
	void set_screen_light_level(int data);
	void set_taplo_light_level(int data);
private:
	
	int light_level; // độ sáng
	int screen_light_level; // độ tương phản
	int taplo_light_level; // độ sáng taplo
};

#endif /* DISPLAY_H_ */

