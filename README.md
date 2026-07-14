# Roblox Safe Overlay V2

V2 được làm lại để gọn hơn và dễ thoát hơn.

## Điểm khác với bản cũ

- Mặc định chỉ hiện một bảng nhỏ ở góc trên bên phải.
- Không vẽ particles trên toàn màn hình.
- Ẩn khỏi taskbar và Alt+Tab bằng kiểu cửa sổ tool window.
- Có biểu tượng ở khay hệ thống.
- Nhấn chuột phải biểu tượng khay để:
  - Show/Hide overlay
  - Settings
  - Exit
- Có bảng Settings trong overlay.
- Bật/tắt riêng:
  - Đồng hồ
  - FPS của overlay
  - CPU/RAM/Pin
  - Hiển thị phím
  - Thời lượng phiên
  - Shader
  - Theo cửa sổ Roblox
- Chỉnh:
  - Theme
  - Opacity
  - Scale
  - 4 góc màn hình
  - Kéo thả vị trí tự do
- Tự lưu vào `overlay_config.ini` cạnh file `.exe`.
- Không có console đen khi chạy bản Release/Debug bằng MSVC.
- Không inject DLL, không đọc bộ nhớ Roblox, không ESP/aimbot.

## Phím nóng

| Phím | Chức năng |
|---|---|
| `F7` | Mở khóa/kéo bảng rồi khóa lại |
| `F8` | Mở/đóng Settings |
| `F9` | Ẩn/hiện overlay |
| `F10` | Đổi theme nhanh |
| `F11` | Bật/tắt bám cửa sổ Roblox |
| `F12` | Thoát hoàn toàn |
| `Esc` | Đóng Settings hoặc hủy chế độ kéo |

## Build bằng Visual Studio

1. Giải nén project.
2. Trong Visual Studio:
   - `File → Open → Folder`
   - Chọn đúng thư mục chứa `CMakeLists.txt`.
3. Chờ CMake generation hoàn tất.
4. Chọn `Build → Build All`.
5. Trong `Select Startup Item`, chọn:
   - `RobloxSafeOverlayV2.exe`
6. Nhấn `Ctrl + F5`.

CMake sẽ tải raylib ở lần build đầu, nên Git for Windows cần được cài.

## File exe

Bản Debug thường nằm ở:

```text
out\build\x64-Debug\RobloxSafeOverlayV2.exe
```

Bản Release thường nằm ở:

```text
out\build\x64-Release\RobloxSafeOverlayV2.exe
```

Thư mục `shaders` sẽ được chép tự động cạnh file `.exe`.

Khi mang sang thư mục khác, giữ cấu trúc:

```text
RobloxSafeOverlayV2.exe
shaders/
    aurora.fs
```

## Chạy với Roblox

1. Mở Roblox ở Windowed hoặc Borderless.
2. Chạy `RobloxSafeOverlayV2.exe`.
3. Chấm trạng thái chuyển xanh và hiện `ATTACHED` khi tìm thấy Roblox.
4. Nhấn `F8` để chỉnh giao diện.
5. Nhấn `F12` hoặc dùng biểu tượng khay hệ thống để thoát.

Overlay chỉ nằm phía trên Roblox. Nó không chạy bên trong, không thay đổi dữ liệu game và không đọc thông tin nhân vật.
