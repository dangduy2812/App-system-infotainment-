1. Môi trường chạy

Ứng dụng được viết bằng C++, chạy trên:

IDE: Visual Studio 2022 (Windows).

Hệ điều hành: Windows 10/11.

Yêu cầu: Bộ thư viện chuẩn C++17 trở lên.

2. Mô tả sơ lược về chương trình
======================================================
=   Vehicle Setting Program 
=   Giới thiệu & cấu trúc chương trình
=   - Quản lý cài đặt xe: Display / Sound / General
=   - Lưu trữ trong List<VehicleSetting> (dsVehicle)
=   - Hỗ trợ nhập, xuất, ghi/đọc file Setting.txt

======================================================
1. Khối Menu & điều hướng
   - menu(), NhapThongTinCaiDat(), XuatThongTinCaiDat()
   - Giao diện nhập / xuất cài đặt xe.

2. Khối File I/O
   - downloadTimeZone(), downloadLanguage(), ghiFileSetting(), readFileSetting()
   - Đọc / ghi Setting.txt, timezones.txt, languages.txt.

3. Khối Validate & Input
   - inputMSCN(), inputOrUpdateCommon()
   - Kiểm tra dữ liệu nhập, định dạng MSCN/Email.

4. Khối Helper
   - findVehicleIndexByKey(), copyCommonTo(), ownerName(), split(), trim()
   - Các hàm phụ trợ tìm kiếm, xử lý chuỗi, sao chép dữ liệu chung.

5. Khối Xuất thông tin
   - printHeaderDisplay(), printHeaderSound(), printHeaderGeneral(), XuatThongTatCaTinCaiDat()
   - In dữ liệu ra bảng.

6. Khối Sort (sắp xếp)
   - bubbleSortGeneric(), sortVehiclesBy(), sortLanguage(), sortTimezone()
   - Dùng template + lambda + function pointer (callback).

7. Khối Upsert & quản lý
   - upsertVehicle()
   - Thêm mới hoặc cập nhật VehicleSetting vào danh sách dsVehicle.

======================================================
=   Kỹ thuật C++ sử dụng
======================================================
- Đa hình (Polymorphism): Display, Sound, General kế thừa từ Setting
  → gọi nhapThongTin(), xuatThongTin() qua con trỏ Setting*.
- Function pointer / callback: sortVehiclesBy() dùng compareByMSCN / compareByOwnerName.
- Lambda: sortLanguage(), sortTimezone() dùng lambda comparator.
- nullptr: báo hiệu module (Display/Sound/General) chưa tồn tại.
======================================================

3. Thông tin người viết chương trình

Họ tên: Nguyễn Phan Duy Đăng
Email: dangnpdfx58839@funix.edu.vn
Mã học viên (MHV): dangnpdfx58839
Môn học: CPP201x