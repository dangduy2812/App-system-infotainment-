#ifndef SETTING_H_
#define SETTING_H_

#include <iostream>
#include <iomanip>
#include <string>

/* NOTE:
Cài đặt cho lớp Setting – lớp cơ sở chứa thông tin chung của xe
- Gồm tên chủ xe, mã số cá nhân, email, số ODO và số km bảo dưỡng
- Các lớp Display, Sound, General kế thừa từ đây
- Dùng để nhập và xuất phần thông tin chung của mỗi vehicle
*/

class Setting {
public:
    Setting();
    virtual ~Setting() = default;

    // Nhập/Xuất phần THÔNG TIN CHUNG
    virtual void nhapThongTin();           // lớp con gọi xong rồi nhập phần riêng
    virtual void xuatThongTin() const;     // in sẵn Common theo cột

    // Getter (const-correct)
    std::string getCarName() const;
    std::string getPersonalKey() const;
    std::string getEmail() const;
    int getODO() const;
    int getServiceRemind() const;

    // Setter
    void setCarName(const std::string& v);
    void setPersonalKey(const std::string& v);
    void setEmail(const std::string& v);
    void setODO(int v);
    void setServiceRemind(int v);

private:
    // Validate helpers
    static bool isValidPersonalKey(const std::string& s); // đúng 8 chữ số
    static bool isValidEmail(const std::string& s);       // abc@xyz.tld (đuôi >= 3)

    // Dữ liệu chung
    std::string car_name;        // Tên chủ xe
    std::string personal_key;    // Mã số cá nhân (8 chữ số)
    std::string email;           // Email hợp lệ
    int odo;             // Số km đã đi
    int service_remind;  // Km tới hạn bảo dưỡng
};

#endif /* SETTING_H_ */
