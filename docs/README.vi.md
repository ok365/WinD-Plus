[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | Tiếng Việt | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Tiện ích Windows gọn nhẹ giúp tùy chỉnh hành vi phím tắt **`Win + D`** trên hệ thống đa màn hình.

- **Trang web chính thức**: https://it365.janqi.com/win-d-plus/
- **Kho lưu trữ GitHub**: https://github.com/ok365/WinD-Plus

Mặc định, nhấn `Win + D` trên Windows sẽ thu nhỏ cửa sổ trên **tất cả** màn hình. **WinD-Plus** cho phép giới hạn `Win + D` chỉ ở màn hình bạn đang làm việc và nhấn lại để khôi phục.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Tính năng

- **Ba chế độ chuyển đổi linh hoạt**
  1. **Màn hình cửa sổ đang mở**: Chỉ thu nhỏ/khôi phục màn hình chứa cửa sổ đang chọn.
  2. **Màn hình con trỏ chuột**: Chỉ thu nhỏ/khôi phục màn hình bên dưới con trỏ chuột.
  3. **Mặc định Windows**: Giữ nguyên hành vi gốc của Windows.
- **Tự động bỏ qua khi chỉ có 1 màn hình**: Khi chỉ kết nối một màn hình, `Win + D` hoạt động trực tiếp qua Windows.
- **Khôi phục thông minh**: Giữ tiêu điểm trên màn hình nền sau khi thu nhỏ để lần nhấn `Win + D` tiếp theo khôi phục đúng màn hình đó.
- **Tích hợp 30 ngôn ngữ**: Tự động nhận diện ngôn ngữ Windows (mặc định tiếng Anh nếu chưa hỗ trợ) và có thể đổi trong giao diện cài đặt.
- **Khay hệ thống & UI hiện đại**: Nhấp chuột trái để ẩn/hiện cài đặt; chuột phải để đổi chế độ, tạm dừng, mở thư mục ứng dụng và khởi động cùng Windows.
- **Di động & Siêu nhẹ**: Viết bằng C++ thuần (Win32 API) với runtime tĩnh (`/MT`), một tệp `.exe` duy nhất dưới 1 MB. Không tạo `config.ini` nếu bạn chưa đổi cài đặt (lưu cạnh `.exe` hoặc trong `%APPDATA%\WinD-Plus\config.ini`).
- **Kiểm tra cập nhật**: Âm thầm kiểm tra GitHub Releases khi khởi động và hiển thị thông báo có thể nhấp khi có bản mới.

## Cách sử dụng

1. Tải `WinD-Plus.exe` từ trang [Releases](https://github.com/ok365/WinD-Plus/releases) hoặc [Trang web chính thức](https://it365.janqi.com/win-d-plus/).
2. Chạy `WinD-Plus.exe` (không cần cài đặt).
3. Chọn chế độ `Win + D` mong muốn từ biểu tượng khay hệ thống hoặc cửa sổ cài đặt.

## Biên dịch từ mã nguồn

Yêu cầu:
- Windows (khuyên dùng 10 / 11; hỗ trợ Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (để chuyển `assets/icon.svg` sang `icon.ico` bằng `@resvg/resvg-js`)

```powershell
# 1. Chuyển đổi icon SVG sang ICO đa kích thước
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Cấu hình và build bản Release (tĩnh /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Tệp thực thi sẽ nằm tại `build/WinD-Plus.exe`.

## Giấy phép & Ghi nhận tác giả

Dự án được phát hành theo giấy phép **GNU General Public License v3.0 (GPL-3.0)** — xem chi tiết tại [LICENSE](../LICENSE).

- Cho phép sử dụng cho mục đích thương mại.
- Mọi chỉnh sửa hoặc phân phối lại (bao gồm tệp nhị phân đã biên dịch) **phải tiếp tục mã nguồn mở theo GPL-3.0** và **giữ nguyên ghi nhận tác giả cùng liên kết trang web chính thức**: https://it365.janqi.com/win-d-plus/
