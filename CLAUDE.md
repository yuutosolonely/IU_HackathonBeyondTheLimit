# IT Hackathon 2026 – "Beyond the Limit" (HCMIU – ĐHQG-HCM)

Context tổng hợp từ tài liệu BTC. Nguồn: `01 - Hồ sơ đăng ký IT Hackathon.doc`, `02 - Đề thi IT Hackathon 2026.docx`, thể lệ (Google Docs "03 - Thể lệ IT Hackathon", đã chép đầy đủ vào **`THELE_IT_HACKATHON_2026.md`** – đọc file đó khi cần chi tiết điều khoản). `Thelecuocthi.txt.txt` chỉ chứa link Google Docs của thể lệ.

## Tổng quan
- Đơn vị tổ chức: Đoàn – Hội Sinh viên Khoa CNTT, Trường Đại học Quốc tế – ĐHQG-HCM (email ityouthunion@iuyouth.edu.vn, fanpage https://www.facebook.com/cseiu.info). Nhà tài trợ: PPJ Group (Phong Phú International JSC).
- Văn bản gốc: Kế hoạch 08-KH/ĐTN-CNTT ngày 30/11/2026; thể lệ + đề thi ban hành 02/12/2026.
- Đối tượng: sinh viên hệ chính quy các trường ĐH/CĐ tại Việt Nam; **đội 3–5 người**, mỗi người chỉ 1 đội; miễn phí; được đổi tối đa 2 thành viên trước khi chốt danh sách Chung kết.
- Cấu trúc: **Vòng loại** → **Vòng Chung kết** (tối đa **10 đội** vào chung kết).
  - Sản phẩm Chung kết **bắt buộc kế thừa** từ Vòng loại + "phát triển thêm" (công bố trước Chung kết). Kiến trúc Vòng loại cần dễ mở rộng.
- Link: demo/checker/vẽ SVG https://it-hackathon-2026.vercel.app/ · dataset https://github.com/miqua2308/ITHackathon.git · đề https://bit.ly/TaiLieuITHackathon2026

## Lịch (dự kiến, giờ VN)
- 03/12 – **20/12/2026 23:59**: đăng ký trực tuyến (chỉ qua kênh trên fanpage khoa).
- **21/12**: Vòng loại – thể lệ ghi BGK chấm "ý tưởng sơ bộ"; **user xác nhận chấm theo kết quả bài toán**. Chọn tối đa 10 đội.
- 22/12: công bố danh sách + hướng dẫn kỹ thuật/AI có trách nhiệm/dữ liệu/SHTT.
- **26/12 08:00**: khai mạc, công bố đề Chung kết. **Thi 24+ giờ**: 09:00 26/12 → 11:00 27/12. **Nộp bài trước 11:15 27/12**. Thuyết trình 13:00, trao giải 14:30 27/12.
- BTC báo trước ≥ 1 ngày nếu đổi lịch.

## Chung kết – luật chơi (tóm tắt)
- **(Sửa 18/12 15:53)** Chỉ phần mã **"phát triển thêm"** bắt buộc viết trong 24+ giờ; mã Vòng loại được kế thừa (bản cũ ghi *mọi dòng mã* của sản phẩm Chung kết). Được dùng "**dataset do NTT cung cấp**" (bản cũ: "tài nguyên do NTT cung cấp").
- Repo mới tạo **sau** khi công bố đề; cấp quyền đọc cho BTC; commit thường xuyên (khuyến nghị ≥ mỗi 2 giờ); tag phiên bản chính thức lúc hết giờ. → Chuẩn bị mã Vòng loại gọn, có README, để copy vào repo mới và ghi rõ trong khai báo đâu là mã kế thừa.
- Mã có sẵn chỉ được dùng nếu công khai trước ngày khai mạc và khai báo đầy đủ (không tính điểm sáng tạo/kỹ thuật). Cấm nhờ người ngoài viết mã, nộp sản phẩm đã thi cuộc khác.
- **Được dùng AI** nhưng phải khai báo trung thực theo mẫu BTC; phải tuân thủ Luật AI 134/2025 (gắn nhãn nội dung AI, không deepfake, không nhập dữ liệu cá nhân/bí mật vào AI ngoài). Dữ liệu: chỉ dùng công khai hợp pháp, do BTC/NTT cấp, giả lập, hoặc có đồng ý rõ ràng; cấm scraping trái phép.
- Nộp: link repo + README, slide ≤ 12 trang, video demo ≤ 3 phút. Thuyết trình 5 phút + hỏi đáp 3 phút. Ít nhất 1 thành viên có mặt tại khu thi suốt thời gian thi.
- Chấm (100đ): Sáng tạo 20 · Kỹ thuật & AI 25 · Khả thi & giá trị 20 · Sản phẩm & demo 15 · Thuyết trình 10 · AI có trách nhiệm 10. Bằng điểm ưu tiên tiêu chí 2 → 1 → 6.
- Giải: Nhất 15,5tr · Nhì 5,5tr ×2 · Ba 2,5tr ×3 · 3 giải phụ 1,1tr (Ý tưởng sáng tạo, Được yêu thích nhất, NTT bình chọn); thuế TNCN 10% phần > 20tr; nhận giải trong 30 ngày. Nhất/Nhì/Ba ưu tiên ươm tạo/thực tập của NTT.
- SHTT thuộc đội (đồng tác giả); NTT có quyền ưu tiên đàm phán 60 ngày sau khi công bố kết quả (đội được từ chối). BTC/NTT được dùng tên SP, ảnh, slide, video để truyền thông 24 tháng (không gồm mã nguồn).
- Vi phạm: nhắc nhở → trừ 5–15đ (tái phạm, không commit, trễ < 15 phút) → trừ đến 30đ/truất quyền (không khai báo AI/mã có sẵn) → truất quyền, thu hồi giải (gian lận, đạo nhái). Khiếu nại trong 24 giờ, BTC trả lời trong 7 ngày làm việc.

## Điểm cần xác minh với BTC
- **User xác nhận (18/12): Vòng loại chấm theo kết quả bài toán** (n bộ / WA trên checker), dù thể lệ ghi "chấm ý tưởng sơ bộ". Hồ sơ Mẫu S1 vẫn phải nộp qua form trước 20/12 23:59. Chưa rõ kênh nộp sản phẩm/kết quả Vòng loại (form chỉ có ô tải 1 file hồ sơ) → đưa bảng kết quả + link repo vào mục B3/B6 của hồ sơ.
- Đội thi đã đủ thành viên và có đủ thông tin cá nhân (user giữ; không ghi vào repo public).
- Nền tảng nộp bài, mẫu khai báo AI, đề "phát triển thêm" của Chung kết: chưa công bố.
- Thể lệ còn chỗ trống "[Tên trường]" ở vài điều khoản.
- Điều 9 (bản sửa) cho kế thừa mã Vòng loại nhưng vẫn yêu cầu "repo mới sau khi công bố đề" và Điều 9.2 nói mã có sẵn phải công khai trước khai mạc + khai báo → hỏi BTC: mã Vòng loại có cần public trước 26/12 không, và có bị trừ điểm sáng tạo/kỹ thuật không.
- Thể lệ là file sống: BTC đã sửa 1 lần (18/12 15:53). Kiểm tra lại ngày sửa trong thư mục Drive trước mỗi mốc.

## Đề Vòng loại: bài toán Nesting 2D (sơ đồ cắt vải)
Xếp **nhiều bộ rập hoàn chỉnh nhất** lên 1 tấm vải chữ nhật → tối thiểu vải thừa.

**Đầu vào** (JSON): `{"L":6000,"W":1500,"pieces":[{"id","quantity","vertices":[[x,y],...]} | {"id","quantity","radius"}]}`
- L = 6000 mm, W = 1500 mm (số nguyên). Khe cắt g = 1 mm cố định (không ghi trong file).
- Mỗi mảnh: đa giác đơn (có thể lõm, không lỗ, đỉnh ngược chiều kim đồng hồ, tối đa 6 chữ số thập phân) hoặc hình tròn (bán kính nguyên ≥ 1).
- Giới hạn: ≤ 30 loại mảnh/bộ, ≤ 40 mảnh/bộ, đa giác 3–256 đỉnh. Dữ liệu huấn luyện: 6–16 loại, 8–40 mảnh, 4–96 đỉnh; rập quần thật.
- Ảnh gương của mảnh khác = loại riêng; **không bao giờ cần lật**.

**Đầu ra** (JSON): `{"placements":[{"set_id":int,"piece_id":str,"vertices":[[x,y],...]} | {"set_id","piece_id","center":[x,y]}]}`
- `vertices` cùng số lượng & thứ tự với đầu vào; hình tròn chỉ nộp `center`. Không cần ghi góc xoay. Không nộp SVG/ảnh.
- `n` = số `set_id` khác nhau; mỗi bộ phải đủ mọi loại mảnh đúng `quantity`, thiếu 1 đỉnh/1 mảnh → bộ đó không tính.
- Danh sách rỗng vẫn hợp lệ (n = 0, WA = L×W).

**Ràng buộc hình học** (checker dùng double, ε = 1e-6 mm)
- Hệ tọa độ: x sang phải theo L, y lên theo W, gốc (0,0) ở góc dưới-trái; góc dương ngược chiều kim đồng hồ. (Trục y SVG hướng xuống – cần đảo.)
- Mỗi mảnh = xoay θ ∈ [0, 2π) tùy ý + tịnh tiến, **không lật**: Qi = T + Rot(θ)·Pi. Checker khớp bằng trung bình đỉnh + phép quay số phức; mọi đỉnh lệch bản khớp ≤ ε.
- Nằm trọn trong [0,L]×[0,W] (chạm mép được; khe không áp dụng với mép vải).
- Khoảng cách Euclid nhỏ nhất giữa 2 mảnh bất kỳ (kể cả cùng bộ) ≥ 1 mm. Giao/chạm/lồng nhau = vi phạm; đúng 1 mm vẫn hợp lệ. Mảnh được nằm trong chỗ lõm của mảnh khác.
- Khuyến nghị: in ≥ 9 chữ số thập phân, chừa biên an toàn > ε.
- **Chỉ 1 vi phạm khe có thể khiến bộ bị loại / n = 0** → luôn kiểm tra lại bằng hình học vector (Shapely hoặc tương đương) trước khi nộp. Không tin ảnh bitmap (sai số biên có thể > 1 mm); hình tròn xấp xỉ bằng đa giác sẽ lệch hình tròn thật.

**Chấm điểm**
- WA = L×W − n×A_bộ (mm²); WA nhỏ nhất ⇔ n lớn nhất. Hai WA chênh < 0,01 mm² coi là bằng nhau → xếp theo thời gian chạy (cách đo công bố sau).
- Chạy tối đa **2 phút / bộ test**. Test không hợp lệ hoặc quá giờ: WA = L×W (vẫn cộng vào tổng).
- Xếp hạng từng bộ test theo WA nhỏ nhất, xếp hạng chung theo tổng WA.

**Được / không được**
- Được: chuyển input sang bất kỳ biểu diễn nào (SVG, bitmap, lưới ô, đa giác xấp xỉ, Shapely…) để tìm lời giải.
- Không được: nhận diện bộ test (tên file, hash, kích thước) để trả bố cục dựng sẵn; truy cập mạng khi chạy. Lời giải phải tính từ dữ liệu đầu vào.

**Hướng giải gợi ý (BTC):** NFP + heuristic, Bottom-Left Fill cải tiến, nesting đa giác lõm, xoay tự do.

## Dataset huấn luyện (đã tải)
- Clone (depth 1, commit `74dc598 Adjust readme`) từ https://github.com/miqua2308/ITHackathon.git vào **`dataset/ITHackathon/`** (gitignored, không push lên repo của mình). Gồm `README.md` + `train/set_000000.json … set_000999.json` (14 MB). Chỉ có dữ liệu JSON, không có code.
- **Đã xác minh là dataset chính thức** (19/12):
  - Đề thi (`02 - Đề thi…docx`, bản mới nhất trong Drive BTC) có mục "Dữ liệu huấn luyện" + dòng "Link dataset"; hyperlink thật trong XML của file trỏ đúng `https://github.com/miqua2308/ITHackathon.git`.
  - Đề tạo 03/12/2026 18:04 (giờ VN); repo tạo cùng tối 20:01, commit dataset 20:05; chỉ 3 commit (đều 03/12), không fork, không sửa sau đó. 03/12 = ngày mở đăng ký/công bố đề.
  - Nội dung khớp đề: 1000 file đúng tên, L=6000/W=1500, 6–16 loại mảnh, 4–96 đỉnh, đúng định dạng JSON.
  - Lệch nhỏ: đề ghi 8–40 mảnh/bộ, thực tế + README là 9–40; đề nói README mô tả "đường viền rập quần thật" nhưng README (26 dòng) không nhắc nguồn gốc. Tài khoản `miqua2308` không ghi tên BTC.
- Thống kê thực tế (tính bằng script đọc JSON):
  - Mọi file đều L=6000, W=1500; khóa gốc chỉ có `L`, `W`, `pieces`.
  - Loại mảnh/bộ: 6–16 (TB 11,6). Tổng mảnh/bộ: **9–40** (TB 25) – README cũng ghi 9–40, còn đề ghi 8–40.
  - Đỉnh/đa giác: 4–96 (TB 40,3). **Không có hình tròn** trong train (nhưng test có thể có – vẫn phải hỗ trợ `radius`).
  - Tất cả đa giác đã ngược chiều kim đồng hồ; **8332/11593 mảnh (~72%) là đa giác lõm**.
  - Cạnh bbox lớn nhất của một mảnh ≈ 561 mm (≪ W=1500).
  - Diện tích 1 bộ: 0,20–1,35 triệu mm² (TB 0,46 triệu). Cận trên n = ⌊L·W / A_bộ⌋: 6–44 (TB 22,5) – dùng để đo % đạt được.
  - `id` dạng `piece0`, `piece1`, …; `quantity` ∈ {1,2,3,4}.

## Hướng làm bài & trạng thái code (cập nhật 19/12)
**Bản chất:** mọi bộ giống hệt nhau → điểm chỉ phụ thuộc n (số nguyên). Đúng luật quan trọng hơn xếp chật (1 vi phạm khe có thể mất cả bộ / n=0).

**Phát hiện từ số liệu (đã đo, 19/12)** – sửa các ý cũ ở bản trước:
- `set_id` chỉ là nhãn → mảnh của cùng một bộ **không cần nằm cạnh nhau**. Chỉ cần mỗi loại mảnh đủ `quantity × n` bản; gán bộ sau khi xếp.
- Ý "xếp 1–2 bộ vào dải rồi lặp" **không dùng được kiểu cắt dải thẳng**: ở 759/1000 file, mảnh dài nhất dài hơn dải chứa một bộ (~363 mm ở mật độ 85%).
- Mục tiêu 75–85% là thấp: phần mềm thương mại công bố ~89% cho sơ đồ quần (AutoNester-T, trang quảng cáo), sparrow ~91,7% trên TROUSERS nhưng chạy 20 phút × 3 luồng. Bộ đề này khác (xem `docs/TAI_LIEU_THAM_KHAO.md` mục D) nên chỉ là mốc tham khảo.
- Tăng 5% mật độ vải ≈ thêm 1 bộ (trung bình 0,051; khoảng 0,022–0,150 tùy file).
- Dữ liệu: `quantity` ∈ {1,2,3,4} (đếm trên 11.593 mảnh: 3267 / 4963 / 1671 / 1692); diện tích bộ / diện tích hình chữ nhật bao nhỏ nhất = 0,72, / bao lồi = 0,88.

**Ý tưởng chọn: "giác sơ đồ tuần hoàn"** (mã trong `solver/`, C++17, viết lại từ các bài báo, không dùng mã sparrow)
1. **Tiền xử lý** (`geometry.hpp`, `instance.hpp`): mỗi mảnh được đơn giản hóa chỉ phình ra ngoài (tối đa 0,1% diện tích, thử đến 10% nếu hỏng) rồi nới 0,5 mm + 2 µm cho khe 1 mm; tính 16 "pole" (hình tròn nội tiếp). Mọi mảnh đã nới đều qua tự kiểm tra (đơn giản, chứa mảnh gốc, cách mảnh gốc ≥ d).
2. **Giai đoạn A – mẫu tuần hoàn** (`periodic.hpp`, `layout.hpp`): k bộ (hoặc k/2 bộ + bản sao xoay 180°, "p2") đặt trên dải cao W, **lặp theo chiều dài với chu kỳ P**; co P dần, mỗi bước cho chồng tạm rồi gỡ (guided local search, theo sparrow). Chạy nhiều luồng song song, mỗi luồng khởi động lại vài lần với hạt giống khác (hội tụ sau ~15–30 s, kết quả dao động theo hạt giống) và giữ mật độ tốt nhất.
3. **Giai đoạn B – cắt thành tấm 6000 mm** (`finite.hpp`): chọn độ lệch cửa sổ cho nhiều bộ nhất; đếm theo loại mảnh; kiểm tra lại **bằng hình học double chính xác** và bỏ mảnh vi phạm.
4. **Giai đoạn C – lấp hai đầu** (`refine.hpp`): thêm 1 bộ vào bố cục hữu hạn, cho chồng tạm rồi gỡ; lặp đến khi hết giờ.
- Xoay: lấy mẫu ở bội số 90° (đo A/B một lần trên 12 file: 0,8387 so với 0,8224 khi xoay ngẫu nhiên hoàn toàn), rồi **vi chỉnh góc liên tục** (bỏ vi chỉnh: mật độ tuần hoàn 0,8181 so với 0,8365, cũng một lần đo).
- Không dùng NFP: xoay tự do làm số NFP tăng theo (m·n)² (jagua-rs, Sec. 2).

**Kết quả đo** (máy 12 luồng; mỗi file 1 lần chạy, 3 luồng/file, 4 file chạy song song; tất cả đã kiểm bằng `tools/checker.py`/Shapely)
| Phiên bản | Giây/file | n trung bình | n / cận trên diện tích | Vải dùng | File vi phạm |
|---|---|---|---|---|---|
| A + B (cắt cửa sổ) | 25 | 16,58 | 80,6% | 77,5% | 0/12 |
| A + B + C (lấp hai đầu) | 50 | 17,17 | 83,4% | 80,4% | 0/12 |
| + chỉnh tham số, khởi động lại, hộp bao trước, dừng sớm | 60 | **17,58** | **85,4%** | 82,0% | 0/12 |
- 12 file mẫu: `set_000{000,083,166,249,332,415,498,581,664,747,830,913}`. "Cận trên" = ⌊L·W / diện tích bộ⌋ (100% vải), không đạt được.
- **Kiểm tra ngoài mẫu** (12 file khác `FILESET="041 124 207 290 373 456 539 622 705 788 871 954"`, 60 s): tham số mới n = **21,33** (85,0%, vải 82,4%) so với tham số cũ (`WML=1.2 WMU=2.0 REPS=0.01`, cùng mã mới) 21,00 (83,7%, 81,2%); 0 vi phạm cả hai; +1 bộ ở 6/12 file, không file nào kém đi. Các tham số được chỉnh trên 12 file mẫu nên con số mẫu hơi lạc quan, nhưng chênh lệch giữ nguyên ở file mới.
- Nhiễu giữa các lần chạy: cỡ ±1 bộ/file (mật độ mẫu dao động ±0,006 theo hạt giống). Mỗi con số trên là một lần chạy, chưa lặp.
- Chạy lâu hơn: n gần như không tăng (50 s → 100 s: 17,17 → 17,25 ở bản trước khi chỉnh tham số). Mật độ mẫu tăng chậm theo thời gian: 15 s 0,8500; 30 s 0,8534; 40 s 0,8574 (trung bình 12 file); chạy 150 s cho 0,84–0,90 tùy file và hạt giống.

**Đã chỉnh có ích** (đo bằng `bench`, mật độ mẫu k=2 + p2, 12 file, 15 s; nhiễu ≈ ±0,002):
- Mức tăng trọng số cặp: (1,2; 2,0) của sparrow → (1,05; 1,3): 0,8356 → ~0,845; tăng mạnh hơn (1,5; 3) → 0,8111.
- Độ rộng đuôi giảm dần R_ε: 0,01 → 0,003 (0,8452 → 0,8485); 0,03 → 0,8257, 0,0003 → 0,8403. Phạt hình dạng giữ mũ 1 (mũ 0: 0,8302; mũ 2: 0,8412).
- Kiểm tra hộp bao trước pole/cạnh: thêm 25–35% lượt đánh giá. Vi chỉnh góc liên tục (bỏ đi: 0,8181 so với 0,8365). Lấy mẫu góc thô ở 4 hướng.

**Đã thử, không giúp** (không cần thử lại): độ bền gỡ chồng (K,N) = (3,200): 0,8292, (2,25): 0,8332 so với (2,60): 0,8360 · đơn giản hóa mạnh hơn (0,4% diện tích): 0,8334 so với 0,8352 · nhân đôi nghiệm k=2 → k=4 rồi tìm tiếp (15 s + 15 s): 0,8492 so với k=2 chạy 30 s: 0,8534 · tập góc thô 2 / 8 / 12 hướng: 0,8395 / 0,8321 / 0,8356 so với 4 hướng 0,8508 · tỉ lệ góc thô 0,7: 0,8430 so với 1,0: 0,8500 · bỏ xáo trộn khi thất bại · bước dò, nhiễu góc, bước co chu kỳ (đều trong nhiễu) · k=1 không p2: 0,8423 · k=4 + p2: 0,8314 (so với k=2 + p2: 0,8500) · giữ **mọi** lần khởi động lại, cắt cửa sổ từng mẫu rồi cho giai đoạn C xuất phát từ nhiều cửa sổ khác nhau (thay vì chỉ mẫu mật độ cao nhất mỗi luồng): n cửa sổ bằng nhau ở 12/12 file (log in `win=` và `rule=`); n cuối 17,42 so với 17,58 là nhiễu giữa các lần chạy (khác ở 2 file do giai đoạn C), không phải hiệu ứng. Đã gỡ khỏi mã (kiểm toán 19/12): chỉ giữ mẫu mật độ cao nhất mỗi luồng.

**Kiểm tra ngoài tập train** (`tools/make_synth.py`, hình ngẫu nhiên không giống rập may nên mật độ thấp, chỉ để thử đường mã): có hình tròn lẫn đa giác lõm: n = 17, hợp lệ · 30 loại × 256 đỉnh (giới hạn đề): n = 7, hợp lệ (mẫu tuần hoàn không tìm được, đường lùi tìm trực tiếp) · bộ rất lớn: n = 4, hợp lệ. Chạy 1 luồng 90 s: hợp lệ, n bằng nhiều luồng. File nhiều mảnh nhất tập train mẫu (set_000808): hợp lệ, đúng 90 s.

**Cách chạy** (cần g++ MinGW; dataset ở `dataset/ITHackathon/`):
- Biên dịch: `g++ -O3 -fno-math-errno -fno-trapping-math -fassociative-math -fno-signed-zeros -static -std=c++17 solver/solve.cpp -o solve.exe`. Phải có `-static` (bản động nạp nhầm `libstdc++` của Git và crash). Cờ này thay `-ffast-math` đã dùng trong mọi phép đo. **Không dùng `-march=x86-64-v3`** (đã bỏ khỏi bản nộp): đo 3 file, v3 nhanh hơn 14–28% số lượt `eval` (~+0,001 mật độ, không đáng kể) nhưng sẽ sập (lệnh AVX2) trên CPU máy chấm nếu không có AVX2.
- Giải một file: `solve.exe input.json output.json [giây=90] [luồng=tự động, tối đa 4]`. Biến môi trường để thử, **tất cả có tiền tố `NESTX_`** (để biến lạ trên máy chấm như `CFG`/`TRACE`/`ST` không đổi hành vi; đã đo: `CFG=Release` từng làm mất cả giai đoạn A): `NESTX_CFG="k:p2,..."` (cấu hình từng luồng; mặc định 2:1,2:1,1:0,2:1), `NESTX_FRAC` (tỉ lệ thời gian cho giai đoạn A, mặc định 0,7), `NESTX_SLICE` (giây mỗi lần khởi động lại), `NESTX_WML/WMU/WD/REPS/PENP/...` (tham số tìm kiếm, xem `layout.hpp`).
- Luôn có file kết quả hợp lệ: ghi bản rỗng ngay từ đầu (n = 0), rồi ghi đè nguyên tử (file tạm + đổi tên) sau giai đoạn B và mỗi khi giai đoạn C có bố cục tốt hơn. Đã thử `kill -9` giữa giai đoạn C: file vẫn hợp lệ, n = 15. Luồng canh giờ tự thoát ở (giây + 15) nếu treo; ngoại lệ ở luồng con bị chặn để không sập cả chương trình. Giai đoạn C dừng sớm khi thêm 1 bộ cần mật độ cao hơn mẫu tốt nhất quá 0,5% (dừng ~42 s thay vì 60 s ở 6/12 file; n ở các file đó bằng lần chạy đủ thời gian trước đó).
- Kiểm: `python tools/checker.py input.json output.json` (checker nội bộ bám mô tả đề, **không phải** checker chính thức); tự kiểm checker: `python tools/test_checker.py`.
- Đo: `bash tools/runset.sh solve.exe 60 "2:1,2:1,1:0" thư_mục_ra` (cấu hình đi qua `NESTX_CFG`) (12 file, `FILESET=` để đổi bộ file); A/B giai đoạn A: `bash tools/ab.sh bench.exe 15 "2 1 1 1.0"` (`bench` build từ `solver/bench.cpp`; biến môi trường của tham số đặt trước lệnh). Vẽ sơ đồ: `python tools/viz.py in.json out.json out.svg [out.png]`.
- Kiểm khe sau giai đoạn A/C dùng `polyCloser` (cắt tỉa theo hộp bao cạnh; khớp `polyDist` trên 240.000 cặp ngẫu nhiên, 0 cặp khác). Đa giác 256 đỉnh: `polyDist` 2,5 ms/cặp (~2–3 s mỗi lần kiểm cả bố cục, lặp nhiều lần sau hạn giờ) → `polyCloser` 0,003 ms/cặp (cặp rời nhau, hộp bao sát; cặp lồng khít nhau trong bố cục dày chưa đo riêng). Đo lại 12 file mẫu 60 s sau các sửa: n = 17,50 (85,0%), 0 vi phạm.
- **Chưa làm:** runner đủ 1000 file; thử trên dữ liệu thật có hình tròn (chỉ có dữ liệu tổng hợp); đo ở máy chấm thật.

**Rủi ro đã biết**
- Lõi tìm kiếm dùng float32; lề an toàn 2 µm mỗi bên. Bước kiểm bằng double ở giai đoạn B/C là chốt cuối; trong mọi lần đo, checker Shapely không thấy vi phạm nào.
- Máy chấm có thể ít lõi hơn hoặc chậm hơn: thuật toán dựa trên đồng hồ thật nên vẫn đúng giờ, chất lượng giảm (1 luồng 90 s vẫn cho cùng n ở file thử).
- Cách đo thời gian để xếp hạng khi bằng điểm chưa công bố; mặc định 90 s (giới hạn đề 120 s), có thể giảm bằng đối số.
- Chưa kiểm với checker chính thức; mô tả đề có chỗ mơ hồ (1 vi phạm làm mất 1 bộ hay cả bài), nên trước khi ghi, mọi cặp mảnh đều bị kiểm bằng double đòi khe ≥ 1 mm + 1e-7; khe nhỏ nhất quan sát được trong các lần kiểm ≥ 1,003 mm.

**Kế hoạch tiếp**
| Thời gian | Việc |
|---|---|
| 19–20/12 | Chạy toàn bộ 1000 file ghi bảng kết quả thật cho mục B3; viết Hồ sơ Mẫu S1 (B1/B4 từ `docs/TAI_LIEU_THAM_KHAO.md`); nộp form trước 23:59 |
| 21–25/12 | Tăng mật độ mẫu (hướng chưa thử: chọn k theo file, cụm cặp mảnh khớp nhau, tăng tốc `eval` bằng SoA); hỏi BTC cách đo thời gian và nơi nộp |
| 26–27/12 | Chung kết: phần "phát triển thêm" |

**Chia việc (3–5 người):** checker/visualizer/runner · 1–2 người solver · tối ưu & tăng tốc · hồ sơ/slide/đọc tài liệu.

**Hồ sơ Mẫu S1 – Claude có thể soạn:** B1 tổng quan nesting 2D (dùng `docs/TAI_LIEU_THAM_KHAO.md`) · B2/B5 ý tưởng, tính cấp thiết ngành may, mục tiêu, kế hoạch (tính đến kế thừa ở Chung kết) · B3 kết quả sơ khởi (bảng trên, cập nhật số mới nhất) · B4 tài liệu tham khảo · B6 sản phẩm (solver + checker + web hiển thị). Thông tin thành viên đội tự điền vào file trên máy, không đưa lên repo.

## Môi trường máy (đã kiểm tra 18/12)
- Python 3.12 có: `shapely 2.2`, `numpy 2.2`, `scipy 1.16`, `numba 0.61`, `matplotlib 3.10`, `python-docx 1.2`, `win32com`. **Chưa có `pyclipper`** (không bắt buộc, Shapely `buffer` thay được).
- Có Microsoft Word (Office16) → chuyển mẫu `.doc` cũ sang `.docx` và điền qua `win32com` mà giữ định dạng. Không có LibreOffice/pandoc.
- Có `gcc/g++` (MinGW) và Node.js nếu cần tăng tốc hoặc làm web hiển thị.

## Thư mục tài liệu BTC (Google Drive)
- https://bit.ly/TaiLieuITHackathon2026 → Drive "Tài liệu IT Hackathon 2026" (https://drive.google.com/drive/folders/1qbiFZDVQR2JTLp1Ldg--HhynToMFABuj).
- Chỉ có 3 file: `01 - Hồ sơ đăng ký…doc` (sửa 7/12), `02 - Đề thi…docx` (sửa 8/12), `03 - Thể lệ…docx` (sửa **18/12 15:53**). Bản 01, 02 trong repo là bản mới nhất; thể lệ đã đối chiếu lại sau lần sửa. Không có mẫu khai báo AI.

## Hồ sơ đăng ký (Mẫu S1 – "Thuyết minh đề tài")
Gồm: bìa "Hồ sơ đăng ký IT Hackathon 2026" (tên đề tài, thành phần tham gia: họ tên, vai trò, SĐT, email) + Mẫu S1.
- A1 Tên nhóm · A2 Tên đề tài (tiếng Việt + tiếng Anh; tự đặt, phải thỏa yêu cầu đề) · A3 Nhóm trưởng (họ tên, khoa, trường, MSSV, ngày sinh, giới, địa chỉ, SĐT, email) · A5 Thành viên (bảng, không gồm nhóm trưởng; mẫu có 4 dòng; thể lệ xác nhận đội 3–5 người gồm nhóm trưởng).
- B1 Tổng quan nghiên cứu trong/ngoài nước · B2 Ý tưởng khoa học, tính cấp thiết, tính mới · B3 Kết quả sơ khởi (nếu có) · B4 Tài liệu tham khảo · B5 Kế hoạch & phương pháp (B5.1 mục tiêu, B5.2 các nội dung kèm mục tiêu + phương pháp) · B6 Sản phẩm (VD: 1 model AI, 1 website, 1 app; xóa dòng đỏ/bỏ tô vàng trước khi nộp).
- Cuối hồ sơ: ngày tháng + chữ ký nhóm trưởng.
- Gợi ý tên đề tài trong mẫu: "Tối ưu hóa sơ đồ cắt vải bằng thuật toán xếp đa giác bất quy tắc có xoay tự do", "Nesting 2D cho ngành may…", "Heuristic kết hợp No-Fit Polygon…", "Bottom-Left Fill cải tiến cho đa giác lõm".

## Form đăng ký Google ("ĐĂNG KÍ IT HACKATHON 2026")
Link: https://docs.google.com/forms/d/e/1FAIpQLSekg__NaeLpvtJDSXkxNv6bWdfmncoLMzfIVsNsVFsn3kN8Kw/viewform (cần đăng nhập Google; form tạo trong tài khoản International University – VNU HCMC; ghi lại email tài khoản Google khi gửi). Đã đọc cấu trúc trong Orca browser (không gửi gì).
- Mô tả trên form: tên chính thức **"IT HACKATHON 2026: BEYOND THE LIMITS"**; **26–27/12/2026 (Thứ 7–Chủ nhật)**; **địa điểm: Nhà Văn hóa Sinh viên, Khu đô thị ĐHQG-HCM**; đội 3–5 người; đối tượng: sinh viên đại học/cao đẳng mọi ngành **toàn quốc**; PPJ Group là nhà tài trợ độc quyền. Cơ cấu giải trên form khớp thể lệ (Nhất 15,5tr · Nhì 5,5tr ×2 · Ba 2,5tr ×3 · 3 giải 1,1tr).
- Các trường phải điền (đều bắt buộc): Tên đội · Họ tên / Email / SĐT / MSSV / Trường–Khoa của **Nhóm trưởng** · **tải lên 1 tệp** "Hồ sơ đăng ký IT Hackathon 2026" (tối đa 100 MB; chính là Mẫu S1 đã điền) · tích xác nhận "nhóm đủ 3–5 thành viên, BTC từ chối hồ sơ không đủ, không ngoại lệ" · tích "đồng ý thể lệ".
- Form chỉ thu thông tin nhóm trưởng; thông tin các thành viên nằm trong file hồ sơ tải lên.
- Link tài liệu trên form (https://bit.ly/TaiLieuITHackathon2026) dẫn tới thư mục Drive của BTC (xem mục riêng bên trên).
- Lưu ý bảo mật: bản nháp trên form của user có thể chứa dữ liệu cá nhân của thành viên – KHÔNG ghi vào repo public.

## Quy ước làm việc với user
- Trả lời bằng tiếng Việt.
- **Không crawl code web/repo** (website demo, repo đội khác) khi chưa được user cho phép; chỉ lấy thông tin cuộc thi dạng thông báo/văn bản. (User đã cho phép mở thư mục Drive BTC và tải dataset ngày 18/12; website demo/checker vẫn chưa được phép.)
- Không tự đăng nhập tài khoản của user. Tài liệu cần đăng nhập thì xin user dán nội dung/gửi file/mở sẵn trong trình duyệt.
- Firecrawl bị chặn do IP VPN/proxy (cần API key); fetch trực tiếp Google Forms/Docs trả 401/403.
- Đọc tab đang mở trong Orca browser: `orca tab list`, `orca snapshot`, `orca screenshot`, `orca keypress --key PageDown`, `orca exec --command "mouse wheel N"`, `orca viewport` (Google Docs vẽ bằng canvas nên chỉ đọc được bằng ảnh chụp; đã trả viewport về 546×715).
- Convert tài liệu Word: `markitdown file.docx`; `.doc` cũ dùng `antiword -m UTF-8.txt` (tên file có dấu tiếng Việt phải copy sang tên ASCII trước).

## Các file trong thư mục dự án
- `CLAUDE.md` (file này) · `solver/` (C++ solver) · `tools/` (checker, đo A/B, chạy 12 file) · `docs/TAI_LIEU_THAM_KHAO.md` (paper đã xác minh) · `THELE_IT_HACKATHON_2026.md` (thể lệ đầy đủ) · `dataset/ITHackathon/` (dataset, gitignored) · `01 - Hồ sơ đăng ký…doc` · `02 - Đề thi…docx` · `Thelecuocthi.txt.txt` (chỉ có link Google Docs thể lệ: https://docs.google.com/document/d/1jIezSsPTNhp5ivj2uzhcDu2BRN-9w39J/edit).
- Remote git: https://github.com/yuutosolonely/IU_HackathonBeyondTheLimit (nhánh `main`).

## Còn thiếu / việc cần làm
- **Đăng ký trước 20/12/2026 23:59** (form Google ở trên) + điền Hồ sơ Mẫu S1. Đội đã đủ thành viên và có đủ thông tin; còn cần chốt tên đề tài VN/EN và hướng giải thuật.
- **Hỏi BTC** (ityouthunion@iuyouth.edu.vn): Vòng loại chấm theo kết quả bài toán thì nộp sản phẩm/file kết quả ở đâu (form chỉ có ô tải 1 file hồ sơ)?
- Cách đo thời gian chạy của checker (BTC sẽ công bố sau).
- Địa điểm chính xác/giờ check-in chung kết: dùng Nhà Văn hóa Sinh viên (theo form), chờ BTC xác nhận trên fanpage.
- Mẫu khai báo AI: BTC nói sẽ đăng trên fanpage, chưa có trong thư mục Drive.
- Đã có solver + checker nội bộ (xem mục "Hướng làm bài & trạng thái code"); chưa có visualizer, chưa chạy đủ 1000 file. **Code trong `solver/`, `tools/`, `docs/` chưa commit/push.**
