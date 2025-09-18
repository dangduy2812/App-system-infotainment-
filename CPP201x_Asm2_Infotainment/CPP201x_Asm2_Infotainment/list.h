#ifndef LIST_H_
#define LIST_H_

#include <stdexcept>
#include <utility>   // std::swap

/* NOTE:
Lớp template danh sách tĩnh, dùng để lưu tối đa 100 phần tử kiểu T
- Dùng để lưu danh sách các VehicleSetting (List<VehicleSetting>)
- Có các hàm cơ bản: add, get, set, size, hoán đổi
- Hỗ trợ kiểm soát ngoại lệ: tràn danh sách, chỉ số sai
*/

template<class T>
class List {
private:
    T   elements_[100];  // mảng lưu các phần tử kiểu T, kích thước cố định 100
    int index_;          // số phần tử hiện tại

public:
    List() : index_(0) {}         // khởi tạo, danh sách rỗng
    ~List() = default;            // để mặc định, không làm gì (tránh delete sai nếu T là con trỏ)

    // Thêm phần tử mới vào cuối danh sách
    void add(const T& item) {
        if (index_ >= 100) throw std::overflow_error("List day");
        elements_[index_++] = item;
    }

    // Truy cập phần tử tại vị trí pos (có thể sửa)
    T& get(int pos) {
        if (pos < 0 || pos >= index_) throw std::out_of_range("Vi tri khong hop le");
        return elements_[pos];
    }

    // Truy cập phần tử tại vị trí pos (chỉ đọc)
    const T& get(int pos) const {
        if (pos < 0 || pos >= index_) throw std::out_of_range("Vi tri khong hop le");
        return elements_[pos];
    }

    // Gán giá trị mới cho phần tử tại vị trí pos
    void set(int pos, const T& item) {
        if (pos < 0 || pos >= index_) throw std::out_of_range("Vi tri khong hop le");
        elements_[pos] = item;
    }

    // Trả về số lượng phần tử hiện có
    int size() const { return index_; }

    // Hoán đổi vị trí 2 phần tử tại vị trí i và j (dùng trong sort)
    void Sap_Xep(int i, int j) {
        if (i < 0 || j < 0 || i >= index_ || j >= index_)
            throw std::out_of_range("Chi so swap khong hop le");
        std::swap(elements_[i], elements_[j]);
    }
};

#endif // LIST_H_
