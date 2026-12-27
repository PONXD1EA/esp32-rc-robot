# ESP32 RC Robot Control

โค้ด Arduino (ESP32) สำหรับควบคุมหุ่นยนต์ผ่านจอย Bluetooth (Bluepad32) พร้อมการควบคุมมอเตอร์ 2 ข้าง (Tank Drive / D-Pad) และ Servo

## โครงสร้างไฟล์

```text
.
├── Arduino/
│   ├── esp_32_rc_full_function/
│   │   └── esp_32_rc_full_function.ino   # โค้ดหลักควบคุมหุ่นยนต์บน ESP32
│   └── libraries/
│       └── ESP32Servo/                   # Library ESP32Servo v3.1.3
└── CP210x_Windows_Drivers.zip            # ไดรเวอร์ USB-to-UART (CP210x) สำหรับ Windows
```

## การต่อขา (Pinout)

### มอเตอร์ (LEDC PWM 2000 Hz, 8-bit)
| ฟังก์ชัน | GPIO Pin | LEDC Channel |
| --- | --- | --- |
| Left Motor Forward (`L_IN1`) | `19` | `4` |
| Left Motor Reverse (`L_IN2`) | `26` | `5` |
| Right Motor Forward (`R_IN3`) | `27` | `6` |
| Right Motor Reverse (`R_IN4`) | `33` | `7` |

### Servo (50 Hz)
| ฟังก์ชัน | GPIO Pin |
| --- | --- |
| Servo 1 (`SV1_PIN` - ใช้งานหลัก) | `13` |
| Servo 2 (`SV2_PIN`) | `14` |
| Servo 3 (`SV3_PIN`) | `23` |

## การควบคุมผ่านจอย (Gamepad)

- **Left Stick (แกน Y):** ควบคุมความเร็วมอเตอร์ซ้าย (`leftSpeed`)
- **Right Stick (แกน RY):** ควบคุมความเร็วมอเตอร์ขวา (`rightSpeed`)
- **D-Pad:** เดินหน้า / ถอยหลัง (`MODIFIED_PWM_FB = 160`) และเลี้ยวซ้าย / ขวา (`MODIFIED_PWM_Turn = 180`)
- **R1:** ตั้งมุม Servo กลับไปยังตำแหน่งเริ่มต้น (`ang_init`)
- **R2:** ตั้งมุม Servo ไปยังตำแหน่งปลายทาง (`ang_final`)

## การติดตั้งและใช้งาน

1. **ติดตั้งไดรเวอร์ USB (สำหรับ Windows):** แตกไฟล์ `CP210x_Windows_Drivers.zip` และติดตั้งไดรเวอร์ CP210x หากคอมพิวเตอร์มองไม่เห็นพอร์ต COM ของบอร์ด ESP32
2. **ติดตั้งบอร์ดและ Library ใน Arduino IDE:**
   - ติดตั้งบอร์ด **ESP32 + Bluepad32** (`esp32_bluepad32`) ตามคู่มือของ Bluepad32
   - คัดลอกโฟลเดอร์ `Arduino/libraries/ESP32Servo` ไปไว้ในโฟลเดอร์ `Arduino/libraries` ของเครื่อง (หรือติดตั้งผ่าน Library Manager)
3. **ตั้งค่าจอย (MAC Address):**
   - แก้ไข `FIXED_ADDR` และค่ามุม `ang_init`, `ang_final` ในไฟล์ `Arduino/esp_32_rc_full_function/esp_32_rc_full_function.ino` ให้ตรงกับจอยและหุ่นยนต์ที่ใช้งาน
4. เปิดไฟล์ `Arduino/esp_32_rc_full_function/esp_32_rc_full_function.ino` ด้วย Arduino IDE เลือกบอร์ดและพอร์ต แล้วกด **Upload**
