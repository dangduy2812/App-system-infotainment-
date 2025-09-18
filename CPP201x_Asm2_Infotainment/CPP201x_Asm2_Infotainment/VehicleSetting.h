#ifndef VEHICLESETTING_H_
#define VEHICLESETTING_H_

#include <string>
#include "Display.h"
#include "Sound.h"
#include "General.h"
/* NOTE:
Lớp VehicleSetting – đại diện cho 1 xe, chứa tất cả cài đặt riêng
- Gồm 3 thành phần con: Display, Sound, General
- Mỗi thành phần là con trỏ đến 1 đối tượng kế thừa từ Setting
- Chứa thêm personal_key để xác định xe (lấy từ Display/Sound/General)
*/

class VehicleSetting {
private:
    // khai báo 
    Display* display;
    Sound* sound;
    General* general;
    std::string personal_key;

public:
    // === Constructor & Destructor ===
    VehicleSetting();
    VehicleSetting(Display* d, Sound* s, General* g);
    ~VehicleSetting() = default;   
    // === Getter/Setter ===
    void setDisplay(Display* d);
    void setSound(Sound* s);
    void setGeneral(General* g);

    Display* getDisplay() const;
    Sound* getSound()   const;
    General* getGeneral() const;

    void setPersonalKey(std::string key);
    std::string getPersonalKey() const; 
};

#endif // VEHICLESETTING_H_
