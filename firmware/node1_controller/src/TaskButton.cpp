/**
 * TaskButton.cpp — Bốn nút bấm vật lý.
 *
 * THAY ĐỔI SO VỚI BẢN DACN (G1.1)
 * Trước đây task này đọc rồi ghi thẳng vào biến toàn cục dùng chung giữa hai
 * nhân. Giờ nó chỉ *mô tả ý định* và gửi qua hàng đợi. Hệ quả có thật, không
 * phải chỉ cho gọn: khi giữ nút tăng sáng, mỗi 50 ms gửi một lệnh "+5" thay vì
 * "đặt bằng 105" — nên dù TaskLED đang bận vẽ khung hình, không nhịp tăng nào
 * bị nuốt mất do hai bên cùng đọc một giá trị cũ.
 *
 * CHỐNG DỘI (16/11/2026)
 * Bản trước đọc thẳng mức chân mỗi lần quét:
 *   · nút bật-tắt và đổi màu kích hoạt lại mỗi 200 ms khi còn giữ → giữ nút
 *     bật-tắt là đèn chớp tắt/bật liên tục;
 *   · nút tăng/giảm không chống dội, tiếp điểm nảy lúc nhấn hay nhả bị tính
 *     thành một cú bấm mới.
 * Giờ mỗi nút đi qua một bộ lọc: mức chân phải ổn định DEBOUNCE_MS mới được
 * công nhận, và bật-tắt/đổi màu chỉ kích hoạt ở cạnh nhấn xuống.
 *
 * Nút bấm là lớp phòng thủ cuối cùng (mức suy giảm L3: mất Wi-Fi hoàn toàn),
 * nên task này không phụ thuộc vào mạng, hub hay AI.
 */
#include <Arduino.h>

#include "Config.h"
#include "oi_cmdbus.h"

static const unsigned long DEBOUNCE_MS = 30;    // mức chân phải giữ nguyên chừng này
static const unsigned long HOLD_DELAY  = 500;   // giữ quá mức này là "nhấn giữ"
static const unsigned long HOLD_SPEED  = 50;    // nhịp lặp khi đang giữ
static const int16_t       CLICK_STEP  = 15;
static const int16_t       HOLD_STEP   = 5;

// Một nút đã chống dội. `pressed` là trạng thái đã công nhận, không phải mức
// chân tức thời.
struct Button {
    uint8_t       pin;
    bool          raw;          // mức đọc lần trước (true = đang nhấn)
    bool          pressed;      // trạng thái đã ổn định
    unsigned long rawSince;     // thời điểm `raw` đổi lần cuối
    unsigned long pressTime;    // lúc được công nhận là nhấn
    unsigned long lastRepeat;
};

/** Cập nhật bộ lọc; trả về true đúng một lần ở cạnh nhấn xuống. */
static bool updateButton(Button &b, unsigned long now) {
    bool r = digitalRead(b.pin) == LOW;
    if (r != b.raw) {
        b.raw      = r;
        b.rawSince = now;
    }
    if (b.raw != b.pressed && now - b.rawSince >= DEBOUNCE_MS) {
        b.pressed = b.raw;
        if (b.pressed) {
            b.pressTime  = now;
            b.lastRepeat = now;
            return true;
        }
    }
    return false;
}

static void serviceHold(Button &b, int8_t dir, unsigned long now) {
    if (updateButton(b, now)) {
        oiCmdPostAdjust(dir * CLICK_STEP, OI_SRC_BUTTON);
    } else if (b.pressed && now - b.pressTime > HOLD_DELAY &&
               now - b.lastRepeat >= HOLD_SPEED) {
        b.lastRepeat = now;
        oiCmdPostAdjust(dir * HOLD_STEP, OI_SRC_BUTTON);
    }
}

void TaskButton(void *pvParameters) {
    Serial.println("🔘 TaskButton: 4 nút vật lý đã sẵn sàng.");

    pinMode(PIN_BTN_TOGGLE, INPUT_PULLUP);
    pinMode(PIN_BTN_UP,     INPUT_PULLUP);
    pinMode(PIN_BTN_DOWN,   INPUT_PULLUP);
    pinMode(PIN_BTN_COLOR,  INPUT_PULLUP);

    Button toggle = {PIN_BTN_TOGGLE, false, false, 0, 0, 0};
    Button color  = {PIN_BTN_COLOR,  false, false, 0, 0, 0};
    Button up     = {PIN_BTN_UP,     false, false, 0, 0, 0};
    Button down   = {PIN_BTN_DOWN,   false, false, 0, 0, 0};

    for (;;) {
        unsigned long now = millis();

        if (updateButton(toggle, now)) oiCmdPostSimple(OI_CMD_TOGGLE, OI_SRC_BUTTON);
        if (updateButton(color, now))  oiCmdPostSimple(OI_CMD_NEXT_COLOR, OI_SRC_BUTTON);

        serviceHold(up,   +1, now);
        serviceHold(down, -1, now);

        vTaskDelay(BUTTON_SCAN_MS / portTICK_PERIOD_MS);
    }
}
