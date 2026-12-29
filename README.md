# ESP32 RC Robot Control

โค้ด Arduino (ESP32) สำหรับควบคุมหุ่นยนต์ผ่านจอย Bluetooth (Bluepad32) พร้อมการควบคุมมอเตอร์ 2 ข้าง (Tank Drive / D-Pad), ระบบเบรกแบบ Active Brake และ Servo รองรับทั้ง ESP32 Arduino Core 2.x และ 3.x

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

> **หมายเหตุ:** เมื่อหยุด (`speed == 0`) หรือจอยหลุดการเชื่อมต่อ ระบบจะส่ง PWM สูงสุด (`MAX_PWM`) ไปยังทั้งสองขาของมอเตอร์ (Active Brake / Short Brake) เพื่อช่วยให้หุ่นหยุดทันทีโดยไม่ไหล

### Servo (50 Hz — ใช้ Timer 0 และ 1)
| ฟังก์ชัน | GPIO Pin |
| --- | --- |
| Servo 1 (`SV1_PIN` - ใช้งานหลัก) | `13` |
| Servo 2 (`SV2_PIN` - สำรอง) | `14` |
| Servo 3 (`SV3_PIN` - สำรอง) | `23` |

## การควบคุมผ่านจอย (Gamepad)

- **Left Stick (แกน Y):** ควบคุมความเร็วมอเตอร์ซ้าย (`leftSpeed`)
- **Right Stick (แกน RY):** ควบคุมความเร็วมอเตอร์ขวา (`rightSpeed`)
- **D-Pad:** เดินหน้า / ถอยหลัง (`MODIFIED_PWM_FB = 160`) และเลี้ยวซ้าย / ขวา (`MODIFIED_PWM_Turn = 180`)
- **R1:** ตั้งมุม Servo กลับไปยังตำแหน่งเริ่มต้น (`ang_init`)
- **R2:** ตั้งมุม Servo ไปยังตำแหน่งปลายทาง (`ang_final`)

## การติดตั้งและใช้งาน

1. **ติดตั้งไดรเวอร์ USB (สำหรับ Windows):**
   - แตกไฟล์ `CP210x_Windows_Drivers.zip` และติดตั้งไดรเวอร์ CP210x หากคอมพิวเตอร์มองไม่เห็นพอร์ต COM ของบอร์ด ESP32
2. **ติดตั้งบอร์ด ESP32 + Bluepad32 ใน Arduino IDE:**
   - เปิด **File → Preferences** และเพิ่ม URL นี้ใน **Additional Boards Manager URLs**:
     ```text
     https://raw.githubusercontent.com/ricardoquesada/esp32-arduino-lib-builder/master/bluepad32_files/package_esp32_bluepad32_index.json
     ```
   - เปิด **Boards Manager** ค้นหา `esp32_bluepad32` แล้วกดติดตั้ง
3. **ติดตั้ง Library `ESP32Servo`:**
   - คัดลอกโฟลเดอร์ `Arduino/libraries/ESP32Servo` ไปไว้ในโฟลเดอร์ `Arduino/libraries` ของเครื่อง (หรือติดตั้งผ่าน Library Manager)
4. **ตั้งค่าจอย (MAC Address Lock):**
   - เปิด Serial Monitor ที่ความเร็ว `115200` baud แล้วเชื่อมต่อจอยเพื่อดูค่า `Controller MAC: {...}`
   - นำค่า MAC Address มาใส่ใน `FIXED_ADDR` ในไฟล์ `Arduino/esp_32_rc_full_function/esp_32_rc_full_function.ino`
   - หากต้องการอนุญาตให้จอยใดก็ได้เชื่อมต่อ ให้ใส่คอมเมนต์หน้า `#define USE_FIXED_ADDR`
5. **ปรับจูนค่าพารามิเตอร์ (Tuning):**
   - `ang_init`, `ang_final`: มุมเริ่มต้นและมุมปลายทางของ Servo 1 (0–180 องศา)
   - `DEADZONE`: ระยะฟรีของก้าน Analog (ค่าเริ่มต้น `3`; หากปล่อยก้านแล้วล้อยังหมุนเบาๆ ให้เพิ่มเป็นประมาณ `15`–`25`)
   - `MAX_PWM`, `MODIFIED_PWM_FB`, `MODIFIED_PWM_Turn`: ความเร็วสูงสุดและความเร็วเมื่อกด D-Pad
6. เปิดไฟล์ `Arduino/esp_32_rc_full_function/esp_32_rc_full_function.ino` ด้วย Arduino IDE เลือกบอร์ด (ภายใต้ `esp32_bluepad32`) และพอร์ต แล้วกด **Upload**
