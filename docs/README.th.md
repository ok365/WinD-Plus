[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | ไทย | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

เครื่องมือขนาดเล็กสำหรับ Windows เพื่อปรับแต่งการทำงานของปุ่มลัด **`Win + D`** บนระบบหลายหน้าจอ

- **เว็บไซต์ทางการ**: https://it365.janqi.com/win-d-plus/
- **GitHub Repository**: https://github.com/ok365/WinD-Plus

โดยปกติ การกด `Win + D` บน Windows จะย่อหน้าต่างบน **ทุกหน้าจอ** พร้อมกัน **WinD-Plus** ช่วยให้คุณจำกัด `Win + D` เฉพาะหน้าจอที่คุณกำลังใช้งานอยู่ และกดซ้ำเพื่อกู้คืนหน้าต่างเหล่านั้น

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## คุณสมบัติ

- **3 โหมดที่สลับใช้งานได้**
  1. **จอภาพของหน้าต่างที่ใช้งานอยู่**: ย่อ/กู้คืนเฉพาะจอที่มีหน้าต่างที่โฟกัสอยู่
  2. **จอภาพที่เคอร์เซอร์เมาส์อยู่**: ย่อ/กู้คืนเฉพาะจอที่อยู่ใต้ตัวชี้เมาส์
  3. **ค่าเริ่มต้นของ Windows**: ปล่อยให้ `Win + D` ทำงานตามปกติของ Windows
- **ข้ามอัตโนมัติเมื่อมีจอเดียว**: หากเชื่อมต่อเพียง 1 จอ `Win + D` จะทำงานผ่าน Windows โดยตรง
- **การกู้คืนอัจฉริยะ**: รักษาโฟกัสไว้ที่เดสก์ท็อปหลังย่อหน้าต่าง เพื่อให้การกด `Win + D` ครั้งที่สองกู้คืนจอเดิมได้อย่างถูกต้อง
- **รองรับ 30 ภาษาในตัว**: ตรวจจับภาษาของ Windows อัตโนมัติ (ใช้ภาษาอังกฤษหากไม่รองรับ) และเปลี่ยนได้ในหน้าตั้งค่า
- **ถาดระบบและ UI ทันสมัย**: คลิกซ้ายเพื่อแสดง/ซ่อนหน้าตั้งค่า คลิกขวาเพื่อเปลี่ยนโหมด หยุดชั่วคราว เปิดโฟลเดอร์โปรแกรม หรือเปิดพร้อม Windows
- **พกพาสะดวกและขนาดเล็ก**: พัฒนาด้วย C++ (Win32 API) แบบ Static `/MT` ไฟล์ `.exe` เดี่ยวขนาดไม่ถึง 1 MB ไม่สร้าง `config.ini` จนกว่าคุณจะเปลี่ยนการตั้งค่า (บันทึกข้าง `.exe` หรือใน `%APPDATA%\WinD-Plus\config.ini`)
- **ตรวจสอบอัปเดต**: ตรวจสอบ GitHub Releases เบื้องหลังเมื่อเปิดโปรแกรม และแจ้งเตือนเมื่อมีเวอร์ชันใหม่

## วิธีใช้งาน

1. ดาวน์โหลด `WinD-Plus.exe` จากหน้า [Releases](https://github.com/ok365/WinD-Plus/releases) หรือ [เว็บไซต์ทางการ](https://it365.janqi.com/win-d-plus/)
2. เปิดใช้งาน `WinD-Plus.exe` (ไม่ต้องติดตั้ง)
3. เลือกโหมด `Win + D` ที่ต้องการจากไอคอนถาดระบบหรือหน้าต่างตั้งค่า

## คอมไพล์จากซอร์สโค้ด

สิ่งที่ต้องใช้:
- Windows (แนะนำ 10 / 11; รองรับ Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (สำหรับแปลง `assets/icon.svg` เป็น `icon.ico` ผ่าน `@resvg/resvg-js`)

```powershell
# 1. แปลงไอคอน SVG เป็น ICO หลายขนาด
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. ตั้งค่าและบิลด์ Release (Static /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

ไฟล์ที่ได้จะอยู่ที่ `build/WinD-Plus.exe`

## ใบอนุญาตและการอ้างอิง

โปรเจกต์นี้เผยแพร่ภายใต้ **GNU General Public License v3.0 (GPL-3.0)** — ดูรายละเอียดที่ [LICENSE](../LICENSE)

- อนุญาตให้นำไปใช้ในเชิงพาณิชย์ได้
- การดัดแปลงหรือแจกจ่ายซ้ำใดๆ (รวมถึงไฟล์ไบนารี) **ต้องเปิดเผยซอร์สโค้ดภายใต้ GPL-3.0** และ **ต้องคงการอ้างอิงถึงผู้พัฒนาเดิมและเว็บไซต์ทางการ**: https://it365.janqi.com/win-d-plus/
