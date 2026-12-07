# Vehicle Infotainment Settings (C++)

Console app that manages per-vehicle infotainment settings — **Display**, **Sound** and **General** (language, time zone) — for many cars, with input validation, sorting and file persistence.

**Techniques**
- Polymorphism: `Display`, `Sound`, `General` derive from `Setting`; input/output through `Setting*`
- Function pointers / callbacks (`sortVehiclesBy` with `compareByMSCN`, `compareByOwnerName`) and lambdas (`sortLanguage`, `sortTimezone`)
- Generic bubble sort with templates
- Upsert into a `List<VehicleSetting>`; read/write `Setting.txt`, `languages.txt`, `timezones.txt`

## Run
Open `CPP201x_Asm2_Infotainment/CPP201x_Asm2_Infotainment/CPP201x_Asm2_Infotainment.sln` in Visual Studio 2022 (C++17) and press **F5**. Module notes: `CPP201x_Asm2_Infotainment/README.txt`.

---
**VI:** Ứng dụng console quản lý cài đặt infotainment cho nhiều xe (Hiển thị, Âm thanh, Chung: ngôn ngữ, múi giờ): đa hình, con trỏ hàm, lambda, template, đọc/ghi file. Bài tập FUNiX CPP201x.
