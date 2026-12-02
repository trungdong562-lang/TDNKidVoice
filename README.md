# TDN Kid Voice (VST3, JUCE)

Plugin đổi giọng thời gian thực: nâng cao độ kèm formant để ra giọng trẻ con / chipmunk.
Không dùng AI, không cần model, không bắt chước giọng ai.

## Tham số
- Pitch: -24 đến +24 bán cung (mặc định +7). Giọng trẻ con thường quanh +5 đến +12.
- Mix: trộn giọng gốc và giọng đã đổi.
- Output dB: âm lượng ra.

## Cách hoạt động
Bộ đổi cao độ hai đầu đọc (`PitchShifter.h`, header-only, không cấp phát, không khoá).
Cao độ và formant đổi cùng nhau nên giọng nam nâng lên sẽ nghe nhỏ và trong như giọng trẻ.
Độ trễ khoảng 20 ms, plugin tự báo cho DAW.

## Build
Cần CMake 3.22+ và C++17.

    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

File .vst3 nằm trong `build/TDNKidVoice_artefacts/`.

## Thư mục optional_ai
Khung chạy model AI (ONNX) viết trước đó, hiện không nằm trong bản build.

## Build tự động trên GitHub
Đẩy mã lên GitHub, vào tab **Actions**, chạy workflow **Build VST3**. Xong thì tải file `.vst3`
ở mục **Artifacts** cuối trang (có bản Windows và macOS).
