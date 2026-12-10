# Phần cứng — linh kiện, sơ đồ chân, đấu nối

Tài liệu này mô tả **phần cứng thật đang có**, kế thừa nguyên từ bản DACN. Số chân
lấy từ `firmware/*/include/Config.h` — đó là nguồn sự thật; bảng dưới đây phải khớp
với code. Đổi chân trong code thì sửa tài liệu này cùng commit.

```
                      ┌──────────────────────── Oi-Net (Wi-Fi 2.4 GHz, Pi phát) ───────────────────────┐
                      │                                                                                │
  Node 1 · ESP32-S3 ──┤  mic INMP441 · lux VEML7700 · 4 nút · ma trận LED 16×16 (qua SN74AHCT125N)    │
  Node 2 · ESP32    ──┤  radar LD2410 · LED trên bo (mô phỏng đèn cổng) · nút BOOT                    │
  Node 3 · ESP32    ──┤  2 servo pan/tilt · LED công suất 1 W qua MOSFET   (G4 — đề xuất, chưa lắp)   │
                      │                                                                                │
  Hub · Pi 5        ──┴── camera CSI · dây mạng về router nhà                                          ┘
```

---

## 1. Danh mục linh kiện

| Node | Linh kiện | SL | Ghi chú |
|---|---|---|---|
| 1 | **ESP32-S3-DevKitC-1** (flash 16 MB, PSRAM 8 MB OPI) | 1 | `board = esp32-s3-devkitc-1`, `memory_type = qio_opi` |
| 1 | Micro số **INMP441** (I2S) | 1 | Chạy 3,3 V |
| 1 | Cảm biến ánh sáng **VEML7700** (I2C, địa chỉ `0x10`) | 1 | Bo 5 chân VIN · 3Vo · GND · SCL · SDA — dùng 4, bỏ trống 3Vo |
| 1 | Ma trận LED **WS2812B 16×16** (256 bóng) | 1 | 5 V, tối đa ~15 A khi trắng 100 % |
| 1 | IC đệm **SN74AHCT125N** (DIP-14) | 1 | Nâng tín hiệu dữ liệu LED 3,3 V → 5 V |
| 1 | Nút nhấn nhả (tactile) | 4 | Bật-tắt, tăng, giảm, đổi màu |
| 1 | Nguồn tổ ong **5 V – 20 A** | 1 | Chỉ cấp cho ma trận LED và IC đệm |
| 1 | Tụ hoá ≥ 1000 µF / ≥ 6,3 V · điện trở 330 Ω · tụ gốm 100 nF | 1 mỗi loại | Khuyến nghị — xem mục 2.3 |
| 1 | *(tuỳ chọn)* LED chỉ thị "đang nghe" + điện trở 330 Ω | 1 | Code có hỗ trợ (GPIO 3) |
| 2 | **ESP32 DevKit** (ESP32-WROOM-32) | 1 | `board = esp32dev` |
| 2 | Radar mmWave **HLK-LD2410** (24 GHz, UART) | 1 | Cần 5 V |
| 3 *(đề xuất)* | **ESP32 DevKit** (ESP32-WROOM-32) | 1 | `board = esp32dev` — đã khai báo trong `platformio.ini` |
| 3 *(đề xuất)* | Servo **MG90S** (bánh răng kim loại) + giá pan/tilt | 2 | Pan (xoay ngang) và tilt (gật lên xuống). SG90 dùng được nhưng rung và rơ hơn |
| 3 *(đề xuất)* | LED công suất **1 W trắng ấm** gắn đế nhôm + thấu kính 15–30° | 1 | Thấu kính mới tạo ra vệt "rọi"; không có thì ánh sáng loe rộng |
| 3 *(đề xuất)* | MOSFET kênh N mức logic **IRLZ44N** (TO-220) | 1 | Đóng cắt và băm xung (PWM) cho LED |
| 3 *(đề xuất)* | Điện trở **5,6 Ω / 1 W** · 100 Ω · 10 kΩ | 1 mỗi loại | Hạn dòng LED · cổng MOSFET · kéo xuống |
| 3 *(đề xuất)* | Nguồn **5 V – 3 A** (adapter) + tụ hoá 470–1000 µF / ≥ 6,3 V | 1 | Servo giật dòng lúc khởi động — không lấy nguồn servo từ chân 3V3/5V của ESP32 |
| Hub | **Raspberry Pi 5** (4 GB) + nguồn 27 W + tản nhiệt chủ động | 1 | |
| Hub | **Camera Module v1.3** (cảm biến OV5647, 5 MP) | 1 | Không phải Camera Module 3 |
| Hub | Cáp camera **15 → 22 chân** (loại dành cho Pi 5) | 1 | Camera v1.3 có đầu 15 chân rộng, Pi 5 có cổng 22 chân hẹp |
| Hub | Thẻ microSD ≥ 32 GB, dây mạng LAN | 1 | |

**Không có relay.** Đèn cổng của Node 2 được mô phỏng bằng LED có sẵn trên bo
ESP32 (GPIO 2) — xem mục 3 và mục 7.

**Node 3 chưa có phần cứng.** Các dòng ghi *(đề xuất)* là cấu hình gợi ý cho giai
đoạn G4 (đèn rọi — phần *cắt được* của đề tài), chưa mua, chưa lắp, chưa có code.
Chốt linh kiện thật thì sửa các dòng này và mục 4.

---

## 2. Node 1 — ESP32-S3 (phòng)

### 2.1 Bảng đấu nối

| Linh kiện | Chân linh kiện | Nối tới | Ghi chú |
|---|---|---|---|
| **INMP441** | VDD | **3V3** | Không cấp 5 V |
| | GND | GND | |
| | SCK | **GPIO 41** | Xung bit I2S |
| | WS | **GPIO 42** | Chọn kênh I2S |
| | SD | **GPIO 2** | Dữ liệu âm thanh |
| | L/R | **GND** | Kênh trái — code đọc `I2S_CHANNEL_FMT_ONLY_LEFT` |
| **VEML7700** (bo 5 chân) | VIN | **3V3** | Chân cấp nguồn **vào**, nhận 3–5 V. Cấp 3V3 để SDA/SCL kéo lên đúng 3,3 V |
| | 3Vo | **để trống** | Chân **ra** của mạch ổn áp trên bo — không nối vào đâu, nhất là không nối vào 3V3 của ESP32 |
| | GND | GND | |
| | SDA | **GPIO 8** | |
| | SCL | **GPIO 9** | |
| **Nút bật-tắt** | chân 1 / chân 2 | **GPIO 4** / GND | Dùng điện trở kéo lên nội — không cần điện trở ngoài |
| **Nút tăng sáng** | | **GPIO 5** / GND | Nhấn = LOW |
| **Nút giảm sáng** | | **GPIO 6** / GND | |
| **Nút đổi màu** | | **GPIO 7** / GND | |
| **Ma trận LED** — dây nguồn to | đỏ / đen | V+ / V− **nguồn tổ ong** | Nối thẳng, **không** qua breadboard, không lấy từ chân 5V của ESP32 |
| **Ma trận LED** — đầu cắm 3 chân (đầu **vào**) | 5V | **Chân 14** SN74AHCT125N | Lấy 5 V cho IC từ đây — xem 2.2 |
| | GND | **Chân 7** SN74AHCT125N **và GND ESP32** | Đây là chỗ nối mass chung |
| | DIN | 330 Ω ← **chân 3** SN74AHCT125N | Chân 2 của IC nhận **GPIO 48** |
| *(tuỳ chọn)* LED chỉ thị | anode → 330 Ω → | **GPIO 3** | cathode → GND |
| **ESP32-S3** | Cổng USB | Laptop hoặc cốc sạc 5 V | Nguồn "tĩnh", tách khỏi nguồn LED |

> Nếu micro chỉ trả về toàn số 0 dù đã nói vào: thử đổi L/R từ GND sang 3V3. Một số
> phiên bản driver I2S của ESP32 đảo hai kênh.

### 2.2 Nối ma trận LED và SN74AHCT125N

Ma trận WS2812B 16×16 có **hai loại dây**:

- **Hai dây nguồn to** (đỏ = +5V, đen = GND): nối thẳng vào cọc V+ / V− của nguồn tổ
  ong. Dòng lớn (tới hơn chục ampe) chỉ đi trên hai dây này.
- **Đầu cắm 3 chân nhỏ** `5V – GND – DIN`: dùng cho tín hiệu. Chân 5V và GND của đầu cắm
  này **nối thông bên trong** với hai dây nguồn to, nên khi nguồn tổ ong đã nối vào ma
  trận thì hai chân này cũng đã có 5 V. Ta tận dụng chúng để nuôi IC đệm — không cần
  kéo thêm dây từ nguồn tổ ong ra breadboard.

```
  Nguồn tổ ong 5 V                     Ma trận WS2812B 16×16
  ┌──────────┐  dây đỏ to (đã nối)     ┌──────────────────────────────────────┐
  │  V+  ────┼─────────────────────────┤ +5V                                  │
  │  V−  ────┼─────────────────────────┤ GND                                  │
  └──────────┘  dây đen to (đã nối)    │    ⊥ tụ ≥ 1000 µF giữa +5V và GND    │
                                       │                                      │
                                       │ Đầu cắm 3 chân ở đầu VÀO (DIN):      │
                                       │   5V  ──────────► IC chân 14 (VCC)   │
                                       │   GND ──────────► IC chân 7  (GND) ──┼──► GND ESP32-S3
                                       │   DIN ◄── 330 Ω ◄─ IC chân 3 (1Y)    │
                                       └──────────────────────────────────────┘
                                         GPIO 48 ESP32-S3 ──► IC chân 2 (1A)
```

Ba điểm dễ sai:

1. **Cắm đúng đầu vào.** Ma trận có hai đầu cắm 3 chân giống hệt nhau ở hai góc: một
   đầu ghi **DIN** (vào), một đầu ghi **DOUT** (ra, để nối tiếp tấm sau). Cắm nhầm vào
   DOUT thì LED không sáng gì cả. Xem chữ in trên bo hoặc mũi tên chỉ chiều dữ liệu.
2. **Dây GND của đầu cắm phải về tới ESP32.** Nối GND ở chân 7 của IC sang một chân
   GND của ESP32-S3 (qua hàng GND của breadboard). Đây là dây mass chung ở mục 2.3.
3. **Không nối chân 5V của đầu cắm vào chân 5V của ESP32.** Chân 5V đó chỉ đi tới chân
   14 của IC. ESP32 vẫn lấy điện riêng qua cổng USB.

Màu dây của đầu cắm khác nhau giữa các hãng (thường đỏ = 5V, trắng hoặc đen = GND,
xanh = DIN). Luôn đọc chữ in trên bo, không đoán theo màu.

#### Vì sao cần IC đệm

ESP32-S3 xuất mức logic 3,3 V. WS2812B chạy 5 V và yêu cầu mức cao ≥ 0,7 × VDD
= 3,5 V — tức 3,3 V nằm **dưới ngưỡng**. Nó có thể vẫn chạy trên bàn thử rồi lỗi
lúc trời nóng hay dây dài. SN74AHCT125N dùng ngưỡng TTL (mức cao ≥ 2 V) nên nhận
được 3,3 V, và xuất ra 5 V sạch.

```
                       SN74AHCT125N — nhìn từ trên, khấc chữ U hướng lên
                            ┌─────┬──┬─────┐
  GND ──────────────── 1OE  │ 1   └──┘  14 │  VCC ──── 5V đầu cắm ma trận
  GPIO 48 (ESP32-S3) ── 1A  │ 2         13 │  4OE ──── GND
  DIN ma trận ◄─ 330 Ω ─ 1Y │ 3         12 │  4A  ──── GND
  GND ──────────────── 2OE  │ 4         11 │  4Y       (để trống)
  GND ───────────────── 2A  │ 5         10 │  3OE ──── GND
  (để trống) ────────── 2Y  │ 6          9 │  3A  ──── GND
  GND đầu cắm + ESP32 ─ GND │ 7          8 │  3Y       (để trống)
                            └──────────────┘
```

| Chân IC | Tên | Nối tới | Vì sao |
|---|---|---|---|
| 14 | VCC | **5V** của đầu cắm 3 chân ma trận | IC phải chạy 5 V thì đầu ra mới là 5 V. IC chỉ tốn vài mA nên dây nhỏ của đầu cắm là đủ |
| 7 | GND | **GND** của đầu cắm **và** GND ESP32-S3 | Điểm nối mass chung |
| 1 | 1OE | **GND** | Chân cho phép tích cực mức thấp — nối GND để kênh 1 luôn bật |
| 2 | 1A | **GPIO 48** | Đầu vào 3,3 V |
| 3 | 1Y | **330 Ω → DIN** ma trận | Điện trở giảm phản xạ tín hiệu và bảo vệ bóng đầu tiên |
| 4, 5, 9, 10, 12, 13 | đầu vào kênh 2–4 | **GND** | Đầu vào CMOS để hở sẽ trôi mức, gây dao động và nóng IC |
| 6, 8, 11 | đầu ra kênh 2–4 | để trống | |

Thêm **tụ gốm 100 nF** giữa chân 14 và chân 7, đặt sát IC.

> Trên một số bản ESP32-S3-DevKitC-1 (v1.0), LED RGB có sẵn trên bo cũng nối vào
> GPIO 48. Khi đó LED trên bo sáng theo bóng đầu tiên của ma trận — không phải lỗi.

### 2.3 Nguồn và ba quy tắc điện

Hai đường nguồn tách biệt, đúng thiết kế DACN:

| Đường | Cấp cho | Vì sao tách |
|---|---|---|
| USB 5 V ("nguồn tĩnh") | ESP32-S3, mic, cảm biến lux (qua 3V3 của bo) | Mic cần nguồn sạch để nhận dạng giọng nói |
| Nguồn tổ ong 5 V – 20 A | Ma trận LED, SN74AHCT125N | LED kéo dòng lớn và nhiễu xung, không để lẫn vào khối AI |

1. **Mass chung.** GND của ma trận (cũng là GND nguồn tổ ong) **phải** nối với GND của
   ESP32-S3 — làm qua chân GND của đầu cắm 3 chân như mục 2.2. Không nối thì tín hiệu
   dữ liệu không có mốc tham chiếu, LED sáng loạn — triệu chứng trông y hệt lỗi phần mềm.
2. **Tụ ≥ 1000 µF** giữa +5V và GND, đúng cực tính (chân dài / không có vạch là +),
   đặt ở chỗ hai dây nguồn to nối vào ma trận hoặc ngay cọc nguồn tổ ong. Dập xung
   dòng lúc bật nguồn, tránh hỏng bóng đầu.
3. **Cấp điện hai đầu ma trận** nếu dây nguồn dài. Ma trận có dây nguồn ở cả hai đầu;
   cấp một đầu thì bóng cuối tối và ngả vàng khi sáng cao.

Firmware tự giới hạn công suất ở **5 V / 16 A**
(`OI_PSU_VOLTS`, `OI_PSU_MILLIAMPS` trong `firmware/common/include/oi_state.h`),
chừa biên so với nguồn 20 A.

---

## 3. Node 2 — ESP32 (cổng)

| Linh kiện | Chân linh kiện | Nối tới | Ghi chú |
|---|---|---|---|
| **LD2410** | VCC | **5V** (chân VIN) | Radar cần 5 V; cấp 3,3 V sẽ chập chờn |
| | GND | GND | |
| | TX | **GPIO 16** (RX2) | **Đấu chéo** — TX radar vào RX ESP32 |
| | RX | **GPIO 17** (TX2) | UART2, 256000 baud |
| | OUT | để trống | Code đọc qua UART, không dùng chân này |
| **Đèn cổng** | — | **GPIO 2** | **LED xanh có sẵn trên bo.** HIGH = sáng. Không cần nối dây |
| **Nút BOOT** | — | **GPIO 0** | Có sẵn trên bo. Nhấn nhả: test 10 s · giữ 5 s: chế độ thủ công |
| **ESP32** | Cổng USB | Laptop hoặc cốc sạc 5 V | |

Node 2 **không có cảm biến ánh sáng riêng**. Nó nhận số lux của Node 1 qua MQTT
để biết trời đã đủ tối chưa; số lux cũ quá 5 phút thì bỏ điều kiện này (vẫn bật đèn
khi có người).

Radar đấu thẳng (TX–TX) là lỗi phổ biến nhất: radar không phản hồi, log báo khởi
tạo thất bại.

---

## 4. Node 3 — ESP32 (đèn rọi pan/tilt) · *đề xuất cho G4*

Hub dùng camera tìm vị trí người, đổi toạ độ ảnh thành hai góc (pan, tilt) theo bảng
hiệu chuẩn (`tools/calibration/`), rồi gửi xuống Node 3 qua MQTT (khoá `pan`, `tilt`,
`trk` trong `oi_protocol.h`). Node 3 chỉ làm phần cơ: quay servo tới góc đó và chỉnh
độ sáng LED. Mất hub thì Node 3 giữ nguyên góc cuối và về chế độ nền.

### 4.1 Bảng đấu nối

| Linh kiện | Chân linh kiện | Nối tới | Ghi chú |
|---|---|---|---|
| **Servo pan** | Nâu (GND) | GND chung | |
| | Đỏ (V+) | **+5V nguồn 3 A** | Không lấy từ ESP32 |
| | Cam (tín hiệu) | **GPIO 18** | Xung 50 Hz, 500–2400 µs (thư viện ESP32Servo) |
| **Servo tilt** | Nâu / Đỏ | GND chung / **+5V nguồn 3 A** | |
| | Cam (tín hiệu) | **GPIO 19** | |
| **IRLZ44N** | G (cổng, chân trái) | 100 Ω → **GPIO 25** | Thêm 10 kΩ từ G xuống GND để LED tắt khi ESP32 đang khởi động |
| | D (máng, chân giữa) | Cực **−** của LED | |
| | S (nguồn, chân phải) | GND chung | |
| **LED 1 W** | Cực **+** | 5,6 Ω / 1 W → **+5V** | Dòng ≈ (5 − 3,2) / 5,6 ≈ 320 mA, dưới mức 350 mA của LED |
| **Tụ 470–1000 µF** | + / − | +5V / GND, sát đầu cắm servo | Chống sụt áp làm ESP32 khởi động lại khi servo giật |
| **ESP32** | VIN / GND | **+5V / GND nguồn 3 A** | Hoặc cắm USB khi nạp code — khi đó vẫn phải nối GND chung |

Thứ tự chân IRLZ44N tính khi nhìn mặt có chữ, chân chĩa xuống: **G – D – S**.

### 4.2 Vì sao chọn như vậy

- **GPIO 18, 19, 25** đều không phải chân strapping và không dính flash (GPIO 6–11),
  nên không ảnh hưởng việc nạp firmware như GPIO 2 ở Node 2.
- **MOSFET thay vì relay**: đèn rọi cần chỉnh độ sáng mượt (PWM ~5 kHz), relay chỉ bật/tắt
  được và kêu lạch cạch. IRLZ44N mở được ở 3,3 V với dòng vài trăm mA.
- **Tín hiệu servo 3,3 V** đủ cho MG90S/SG90 trong thực tế. Nếu servo giật lung tung dù
  nguồn đủ, đưa tín hiệu qua một kênh đệm 5 V (ví dụ một kênh SN74AHCT125N còn trống).
- **Nguồn riêng 5 V – 3 A**: mỗi MG90S có thể kéo ~700 mA lúc kẹt, cộng LED 320 mA.
  Cổng USB của laptop (500–900 mA) không gánh nổi.

### 4.3 Khi chốt phần cứng

1. Sửa các dòng *(đề xuất)* ở mục 1 và bảng 4.1 theo linh kiện thật.
2. Tạo `firmware/node3_spotlight/include/Config.h` với `PIN_SERVO_PAN`, `PIN_SERVO_TILT`,
   `PIN_SPOT_LED` khớp bảng trên — từ lúc đó Config.h là nguồn sự thật như hai node kia.
3. Giới hạn góc servo trong code theo giá pan/tilt thật để không kéo căng dây.

---

## 5. Hub — Raspberry Pi 5

| Bộ phận | Nối tới | Ghi chú |
|---|---|---|
| Camera v1.3 (OV5647) | Cổng camera của Pi 5 qua cáp 15 → 22 chân | **Chỉ dùng cổng đang chạy** — xem dưới |
| Dây mạng | Router nhà | Pi ra Internet và laptop SSH vào qua đường này |
| Wi-Fi | Pi tự **phát** mạng `Oi-Net` (192.168.50.1) | Hai node ESP32 nối vào đây |
| Nguồn | USB-C 5 V / 5 A (27 W) | Nguồn yếu gây lỗi thẻ nhớ và camera khó đoán |

**Cổng camera:** Pi 5 có hai cổng `CAM/DISP 0` và `CAM/DISP 1`. Ngày 08/11/2026 một
cổng đã hỏng đường dữ liệu — Pi vẫn đọc được tên cảm biến nhưng luôn báo
`Camera frontend has timed out`. Cổng đang chạy là cổng mà
`rpicam-hello --list-cameras` báo đường dẫn `.../rp1/i2c@80000/ov5647@36`.
Đổi sang cổng kia mà gặp lại lỗi trên thì đó là cổng hỏng, không phải cáp.

> **Không bao giờ cắm, rút hay chạm vào cáp camera khi Pi đang có điện.** Luôn
> `sudo poweroff`, đợi đèn xanh tắt, rút nguồn rồi mới thao tác.

---

## 6. Các chân cần lưu ý

| Chân | Node | Vấn đề | Hiện trạng |
|---|---|---|---|
| GPIO 3 | 1 | Chân strapping của ESP32-S3 (chọn nguồn JTAG) | LED chỉ thị nối được, nhưng nếu kéo lên/xuống mạnh lúc khởi động có thể đổi chế độ JTAG. Nên chuyển sang chân khác khi rảnh |
| GPIO 2 | 2 | Chân strapping của ESP32 — phải ở mức thấp hoặc hở khi vào chế độ nạp | LED trên bo không ảnh hưởng. **Nếu sau này gắn tải ngoài vào chân này, có thể không nạp được firmware** |
| GPIO 0 | 2 | Chân strapping (giữ LOW lúc bật = vào chế độ nạp) | Chính là nút BOOT — đúng chức năng |
| GPIO 48 | 1 | Trùng LED RGB trên bo ở một số phiên bản DevKitC-1 | Vô hại |

---

## 7. Khác biệt so với báo cáo DACN

Báo cáo DACN có hai chỗ không khớp với phần cứng thật; tài liệu này theo phần cứng thật.

| Nội dung | Báo cáo DACN | Thực tế |
|---|---|---|
| Đầu ra đèn cổng Node 2 | Mục 3.2.4 ghi "LED tích hợp sẵn trên mạch"; mục 3.5.1 và 4.1 lại ghi "relay" | **LED trên bo, không có relay** |
| IC đệm dữ liệu LED | Mục 3.2.4 nhắc "IC đệm (Buffer IC)" nhưng không ghi tên | **SN74AHCT125N** |
| Camera | Không có (DACN chưa có hub) | Camera v1.3 OV5647 trên Pi 5 |
| Đèn rọi (Node 3) | Không có | Thêm mới ở ĐATN, giai đoạn G4 — mục 4 |

### Nếu ĐATN cần đèn cổng thật

Giữ nguyên cấu hình hiện tại (LED trên bo) là đủ để chứng minh luật cục bộ của
Node 2. Nếu sau này muốn điều khiển đèn thật:

- Dùng module relay **kích mức cao** (code hiện tại: HIGH = bật), hoặc MOSFET logic
  mức thấp cho đèn LED 12 V.
- **Chuyển sang một chân không phải strapping** (ví dụ GPIO 23, 25 hay 26) bằng cách
  đổi `PIN_GATE_LED` trong `firmware/node2_gate/include/Config.h` — tránh lỗi nạp
  firmware ở mục 6.
- Cập nhật lại tài liệu này trong cùng commit.
