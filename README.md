# ⏰ TimeKeep - Smart Alarm & Timer Manager

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)
![License](https://img.shields.io/badge/license-MIT-green)

**TimeKeep** adalah aplikasi alarm dan timer desktop yang powerful dan mudah digunakan untuk Windows. Dibangun dengan C++ native menggunakan Win32 API untuk performa maksimal dan footprint minimal.

## 🎯 Mengapa TimeKeep?

TimeKeep dirancang khusus untuk pengguna yang membutuhkan **banyak alarm dan timer** dalam satu aplikasi, namun tetap **ringan dan efisien**:

### 💪 Keunggulan Native Windows App

- **🎈 Ultra Ringan**: File executable hanya ~600 KB - lebih kecil dari 1 foto!
- **⚡ Memory Efisien**: Konsumsi RAM < 10 MB bahkan dengan puluhan alarm aktif
- **💾 Hemat Storage**: Total HD space < 2 MB (termasuk data JSON)
- **🚀 Instant Launch**: Tidak ada delay startup seperti Electron apps
- **🔋 Low CPU Usage**: Tidak membebani CPU bahkan saat idle
- **📦 No Dependencies**: Tidak perlu runtime tambahan (Node.js, .NET, dll)

### 🎨 Perbandingan dengan Aplikasi Lain

| Feature                          | TimeKeep     | Electron Apps | Web Apps |
| -------------------------------- | ------------ | ------------- | -------- |
| **File Size**              | ~600 KB      | ~100+ MB      | N/A      |
| **RAM Usage**              | < 10 MB      | 100-500 MB    | Varies   |
| **Startup Time**           | Instant      | 2-5 seconds   | N/A      |
| **Multiple Alarms/Timers** | ✅ Unlimited | ✅ Yes        | ✅ Yes   |
| **Native Performance**     | ✅ Yes       | ❌ No         | ❌ No    |
| **Offline Mode**           | ✅ 100%      | ✅ Yes        | ❌ No    |

TimeKeep adalah solusi sempurna untuk yang ingin **produktivitas maksimal** dengan **resource minimal**!

## ✨ Fitur Utama

### 🔔 Alarm

- ✅ **Kelola Alarm**: Tambah, edit, dan hapus alarm dengan mudah
- ✅ **Toggle On/Off**: Aktifkan/nonaktifkan alarm tanpa menghapus
- ✅ **Pengulangan Fleksibel**: Atur alarm untuk berulang di hari tertentu (Senin-Minggu)
- ✅ **Alarm Sekali**: Buat alarm yang hanya berbunyi sekali
- ✅ **Notifikasi Suara**: Bunyi alarm yang jelas dengan notifikasi visual
- ✅ **Double-Click Edit**: Klik 2x pada alarm untuk langsung edit

### ⏱️ Timer

- ✅ **Countdown Timer**: Timer mundur
- ✅ **Start/Stop/Pause**: Kontrol penuh terhadap timer
- ✅ **Multiple Timers**: Jalankan beberapa timer sekaligus
- ✅ **Update Real-time**: Countdown smooth setiap 100ms

### 💾 Data Persistence

- ✅ **Auto-Save**: Data alarm dan timer tersimpan otomatis
- ✅ **JSON Storage**: Format data yang mudah dibaca dan di-backup
- ✅ **Restore State**: Timer dan alarm ter-restore saat aplikasi dibuka kembali

## 📋 System Requirements

- **OS**: Windows 10 atau lebih baru
- **Runtime**: Windows SDK 10.0 atau lebih baru
- **Display**: Resolusi minimum 800x750

## 🛠️ Build Requirements

- **CMake**: 3.15 atau lebih baru
- **Compiler**: Visual Studio 2022 (atau 2019)
- **Workload**: Desktop development with C++

## 🚀 Cara Compile

### Metode 1: Menggunakan Build Script (Recommended)

#### Windows Batch (Paling Mudah)

```cmd
build.bat
```

#### PowerShell

```powershell
.\build.ps1
```

Build script akan otomatis:

1. Hapus folder `build` lama
2. Buat folder `build` baru
3. Run CMake configuration
4. Compile Release build

### Metode 2: Manual Build

#### Visual Studio 2022

```bash
# 1. Buat direktori build
mkdir build
cd build

# 2. Generate Visual Studio project
cmake -G "Visual Studio 17 2022" ..

# 3. Build aplikasi Release
cmake --build . --config Release
```

#### Visual Studio 2019

```bash
cmake -G "Visual Studio 16 2019" -A x64 ..
cmake --build . --config Release
```

### Metode 3: Menggunakan MinGW (Alternative)

```bash
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

## 📖 Cara Menggunakan

### Menjalankan Aplikasi

```cmd
.\build\Release\TimeKeep.exe
```

### Mengelola Alarm

1. **Tambah Alarm Baru**

   - Isi jam (0-23) dan menit (0-59)
   - Ketik label untuk alarm (misal: "Bangun Pagi")
   - Centang hari untuk pengulangan (opsional)
   - Klik **➕ Tambah**
2. **Edit Alarm**

   - Double-click alarm di list untuk load ke form
   - Ubah waktu/label/hari sesuai keinginan
   - Klik **✏️ Edit**
3. **Toggle Alarm**

   - Pilih alarm di list
   - Klik **� On/Off** untuk aktifkan/nonaktifkan
4. **Hapus Alarm**

   - Pilih alarm di list
   - Klik **🗑️ Hapus**

### Menggunakan Timer

1. **Tambah Timer**

   - Isi menit dan detik
   - Ketik label (opsional)
   - Klik **+ Timer**
2. **Kontrol Timer**

   - **Start**: Mulai countdown timer
   - **Stop**: Hentikan dan reset timer
   - Timer akan berbunyi saat selesai

## 📁 Struktur Proyek

```
alarm-desktop/
├── src/
│   ├── main.cpp                    # Entry point
│   ├── AlarmWindow.h/cpp           # Main window & UI
│   ├── AlarmManager.h/cpp          # Alarm management
│   ├── Alarm.h/cpp                 # Alarm data model
│   ├── TimerManager.h/cpp          # Timer management
│   ├── Timer.h/cpp                 # Timer data model
│   └── NotificationSystem.h/cpp    # Notification & sound
├── resources/
│   ├── app.rc                      # Resource file
│   ├── app.ico                     # Application icon
│   ├── app.png                     # Source icon (PNG)
│   └── app.manifest                # Application manifest
├── external/
│   └── json.hpp                    # nlohmann/json library
├── build.bat                       # Build script (Batch)
├── build.ps1                       # Build script (PowerShell)
├── CMakeLists.txt                  # CMake configuration
└── README.md                       # Documentation
```

## 🔧 Dependencies

### Build-time

- **CMake**: Build system generator
- **C++ Compiler**: MSVC (Visual Studio) atau MinGW GCC

### Runtime

- **Windows API Libraries**:
  - `user32.lib` - User Interface
  - `gdi32.lib` - Graphics Device Interface
  - `comctl32.lib` - Common Controls (ListView)
  - `winmm.lib` - Multimedia (Sound)
  - `comdlg32.lib` - Common Dialogs

### External Libraries

- **nlohmann/json** (v3.11.3) - Single-header JSON library
  - Already included in `external/json.hpp`
  - No installation needed

## 💾 Data Storage

### File Lokasi

- **Alarm**: `alarms.json` (di folder executable)
- **Timer**: `timers.json` (di folder executable)

### Format Data

Data disimpan dalam format JSON yang human-readable:

```json
{
  "alarms": [
    {
      "id": 1,
      "hour": 7,
      "minute": 30,
      "label": "Bangun Pagi",
      "enabled": true,
      "monday": true,
      "tuesday": true,
      ...
    }
  ]
}
```

## 🎯 Version Information

- **Product Name**: TimeKeep
- **Version**: 1.0.0.0
- **Description**: TimeKeep - Smart Alarm & Timer Manager
- **Author**: Giant RJ

## 🐛 Troubleshooting

### Build Errors

**Error: CMake not found**

```bash
# Install CMake dari https://cmake.org/download/
# Atau gunakan chocolatey:
choco install cmake
```

**Error: Visual Studio not found**

```bash
# Install Visual Studio 2022 Community
# Include workload: Desktop development with C++
```

**Error: Cannot open file 'TimeKeep.exe'**

- Close aplikasi yang sedang berjalan
- Atau gunakan build script yang otomatis handle ini

### Runtime Issues

**Icon tidak muncul di Task Manager**

- Sudah diperbaiki di v1.0.0
- Menggunakan `WNDCLASSEXW` dengan `hIconSm`

**Timer terasa lambat**

- Sudah diperbaiki di v1.0.0
- Update interval 100ms untuk presisi tinggi

**Alarm tidak berbunyi**

- Cek volume sistem
- Pastikan aplikasi tidak di-mute
- Aplikasi menggunakan Windows system beep sebagai fallback

**Data hilang setelah update**

- Backup file `alarms.json` dan `timers.json` sebelum update
- File tersimpan di folder yang sama dengan executable

## 📝 License

MIT License - Bebas digunakan dan dimodifikasi

## 👨‍💻 Author

**Giant RJ**

---

## 🌟 Features Roadmap

- [ ] Dark mode theme
- [ ] Snooze functionality
- [ ] Custom sound untuk alarm
- [ ] System tray integration
- [ ] Multiple alarm sounds
- [ ] Export/Import settings

---

**Made with C++ • Win32 API • CMake**
