# Địa chỉ các trang của hệ thống Oi

Mọi trang đều chạy trên Pi 5 (hostname `oi`). Dashboard tự lấy địa chỉ từ thanh
địa chỉ trình duyệt (`location.hostname`) để nối MQTT và luồng camera, nên **mở
bằng địa chỉ nào thì mọi thứ khác đi theo địa chỉ đó** — chỉ cần đổi phần đầu.

## Danh sách trang

| Trang | Đường dẫn (thay `<PI>` bằng địa chỉ ở mục dưới) | Ghi chú |
|---|---|---|
| Dashboard | `http://<PI>/` | Trang chính: đèn, trạng thái node, camera |
| Luồng camera (MJPEG) | `http://<PI>:8090/stream.mjpg` | Dịch vụ `oi-vision` (systemd, chạy native) |
| Kiểm tra camera | `http://<PI>:8090/health` | Trả lời nhanh: vision còn sống không |
| Node-RED | `http://<PI>:1880/` | Công cụ gỡ lỗi; chỉ có khi container `nodered` được bật |
| MQTT qua WebSocket | `ws://<PI>:9001` | Dashboard dùng; không mở bằng trình duyệt |
| MQTT (node ESP32) | `<PI>:1883` | Node 1, Node 2 nối vào `192.168.50.1:1883` |
| SSH | `ssh oi@<PI>` | Quản trị |

## Trường hợp 1 — dùng mạng từ Pi (Wi-Fi Oi-Net)

Nối laptop/điện thoại vào Wi-Fi **Oi-Net**. Địa chỉ Pi luôn cố định:

```
<PI> = 192.168.50.1
```

- Dashboard: http://192.168.50.1/
- Camera: http://192.168.50.1:8090/stream.mjpg
- Health: http://192.168.50.1:8090/health

Đây là cách nên dùng khi demo/bảo vệ: không phụ thuộc mạng trường, node ESP32
cũng ở chung mạng này. Khi nối Oi-Net, thiết bị **không** có Internet trừ khi Pi
đang cắm dây mạng ra ngoài.

## Trường hợp 2 — dùng mạng có Internet (router / dây mạng)

Laptop và Pi ở chung một mạng có Internet (Wi-Fi nhà, hoặc dây LAN từ laptop
chia sẻ mạng). Địa chỉ Pi do DHCP cấp nên **có thể đổi**; thử theo thứ tự:

1. `<PI> = oi.local` (mDNS — thường chạy được trên Linux/macOS/điện thoại)
2. Dây LAN cắm thẳng laptop (chia sẻ mạng NetworkManager): `<PI> = 10.42.0.105`
   (đo ngày 2026-12-08)
3. Qua router nhà: tìm thiết bị tên `oi` trong trang quản lý router
   (trước đây là `192.168.51.123`)

Ví dụ với `oi.local`:

- Dashboard: http://oi.local/
- Camera: http://oi.local:8090/stream.mjpg
- Health: http://oi.local:8090/health

Tìm lại IP thật của Pi: SSH vào rồi chạy `hostname -I`.

> **Lưu ý:** "Internet" ở đây nghĩa là cùng mạng LAN với Pi. Hệ thống **chưa**
> mở ra Internet công cộng (không có tunnel/port-forward) — từ mạng khác ở ngoài
> thì không vào được, và theo [07-security.md](07-security.md) cũng không nên.

## Camera dùng chung với dự án bãi xe

Camera chỉ một tiến trình được giữ. Dự án bãi xe (Cloud-Course) dùng dịch vụ
`pi-vision`; hệ chiếu sáng dùng `oi-vision`. Chỉ bật một trong hai:

```bash
# Trả camera cho hệ chiếu sáng
sudo systemctl disable --now pi-vision
sudo systemctl enable --now oi-vision

# Trả camera cho bãi xe
sudo systemctl disable --now oi-vision
sudo systemctl enable --now pi-vision
```
