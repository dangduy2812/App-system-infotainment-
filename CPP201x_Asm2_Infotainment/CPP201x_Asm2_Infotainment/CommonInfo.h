#ifndef COMMON_H_
#define COMMON_H_

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

/* NOTE: 
Lưu 1 mục trong danh sách lựa chọn như language, timezone
- Dùng khi nhập setting General: hiển thị danh sách chọn ngôn ngữ và múi giờ
- Gắn vào biến global: languageList, timezoneList
*/ 

class CommonInfo {
public:

    // === Constructor & Destructor ===
    CommonInfo(string num, string name) {
        this->number = num;
        this->name = name;
    }

    ~CommonInfo() {}  // không làm gì

    // === Getter / Setter ===
    string getNumber() const { return number; }        // trả về mã số (1, 2, ...)
    string getName() const { return name; }            // trả về tên mục (English)

    void setNumber(string data) { number = data; }     // gán mã số
    void setName(string data) { name = data; }         // gán tên mục

    // === Hiển thị thông tin 1 dòng ===
    void printData(int i) const {
        cout << setw(2) << i << ": " << setw(15) << number << name << endl;
    }
    // in ra định dạng: "1:  1       English"

private:
    string number;  // 1
    string name;    // English
};

#endif // COMMON_H_
