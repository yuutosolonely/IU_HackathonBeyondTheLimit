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
- **21/12**: Vòng loại – BGK chấm "ý tưởng sơ bộ", chọn tối đa 10 đội.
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
- Thể lệ ghi Vòng loại BGK "chấm ý tưởng sơ bộ", còn đề Vòng loại (bên dưới) là bài nesting có checker/WA xếp hạng → chưa rõ vòng loại chấm theo hồ sơ Mẫu S1, kết quả bài toán, hay cả hai. Hồ sơ Mẫu S1 còn nhắc "sản phẩm Vòng loại" nên nên làm cả hai.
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
- Thống kê thực tế (tính bằng script đọc JSON):
  - Mọi file đều L=6000, W=1500; khóa gốc chỉ có `L`, `W`, `pieces`.
  - Loại mảnh/bộ: 6–16 (TB 11,6). Tổng mảnh/bộ: **9–40** (TB 25) – README cũng ghi 9–40, còn đề ghi 8–40.
  - Đỉnh/đa giác: 4–96 (TB 40,3). **Không có hình tròn** trong train (nhưng test có thể có – vẫn phải hỗ trợ `radius`).
  - Tất cả đa giác đã ngược chiều kim đồng hồ; **8332/11593 mảnh (~72%) là đa giác lõm**.
  - Cạnh bbox lớn nhất của một mảnh ≈ 561 mm (≪ W=1500).
  - Diện tích 1 bộ: 0,20–1,35 triệu mm² (TB 0,46 triệu). Cận trên n = ⌊L·W / A_bộ⌋: 6–44 (TB 22,5) – dùng để đo % đạt được.
  - `id` dạng `piece0`, `piece1`, …; `quantity` thường 1–2.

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
- `CLAUDE.md` (file này) · `THELE_IT_HACKATHON_2026.md` (thể lệ đầy đủ) · `dataset/ITHackathon/` (dataset, gitignored) · `01 - Hồ sơ đăng ký…doc` · `02 - Đề thi…docx` · `Thelecuocthi.txt.txt` (chỉ có link Google Docs thể lệ: https://docs.google.com/document/d/1jIezSsPTNhp5ivj2uzhcDu2BRN-9w39J/edit).
- Remote git: https://github.com/yuutosolonely/IU_HackathonBeyondTheLimit (nhánh `main`).

## Còn thiếu / việc cần làm
- **Đăng ký trước 20/12/2026 23:59** (form Google ở trên) + điền Hồ sơ Mẫu S1 (cần tên nhóm, tên đề tài VN/EN, thông tin 3–5 thành viên).
- Cách đo thời gian chạy của checker (BTC sẽ công bố sau).
- Địa điểm chính xác/giờ check-in chung kết: dùng Nhà Văn hóa Sinh viên (theo form), chờ BTC xác nhận trên fanpage.
- Mẫu khai báo AI: BTC nói sẽ đăng trên fanpage, chưa có trong thư mục Drive.
- Chưa có code giải; chưa có checker local (nên viết checker vector bám đúng mô tả đề trước khi viết solver).
