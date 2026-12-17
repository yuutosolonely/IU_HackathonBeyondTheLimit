# IT Hackathon 2026 – "Beyond the Limit" (HCMIU – ĐHQG-HCM)

Context tổng hợp từ tài liệu ban tổ chức (BTC). Nguồn: `02 - Đề thi IT Hackathon 2026.docx`, `01 - Hồ sơ đăng ký IT Hackathon.doc`.
`Thelecuocthi.txt.txt` hiện RỖNG (0 byte) → chưa có thể lệ chính thức (giải thưởng, lịch, đối tượng, số người/đội). Khi user bổ sung thì cập nhật file này.

## Tổng quan
- Đơn vị tổ chức: Ban Chấp hành Đoàn Khoa CNTT, Trường Đại học Quốc tế – ĐHQG TP.HCM. Tài trợ (chưa chính thức): PPJ Group.
- Văn bản gốc: Kế hoạch 08-KH/ĐTN-CNTT ngày 30/11/2026; đề thi ban hành 02/12/2026.
- Cấu trúc: **Vòng loại** → **Vòng Chung kết**.
  - BTC chọn sản phẩm vào Chung kết dựa trên chất lượng sản phẩm Vòng loại.
  - Sản phẩm Chung kết **bắt buộc kế thừa** từ Vòng loại + "phát triển thêm" (yêu cầu công bố trước khi bắt đầu Chung kết). Vì vậy kiến trúc Vòng loại cần dễ mở rộng.
  - Bộ test chấm điểm sẽ dùng sau khi vào Chung kết.
- Link: demo/checker/vẽ SVG https://it-hackathon-2026.vercel.app/ · dataset https://github.com/miqua2308/ITHackathon.git · đề https://bit.ly/TaiLieuITHackathon2026
- Deadline: chưa có nguồn chính thức. Một đội khác ghi nội bộ hạn nộp 20/12/2026 23:59 (chưa xác minh, cần kiểm tra fanpage khoa / form).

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

## Hồ sơ đăng ký (Mẫu S1 – "Thuyết minh đề tài")
Gồm: bìa "Hồ sơ đăng ký IT Hackathon 2026" (tên đề tài, thành phần tham gia: họ tên, vai trò, SĐT, email) + Mẫu S1.
- A1 Tên nhóm · A2 Tên đề tài (tiếng Việt + tiếng Anh; tự đặt, phải thỏa yêu cầu đề) · A3 Nhóm trưởng (họ tên, khoa, trường, MSSV, ngày sinh, giới, địa chỉ, SĐT, email) · A5 Thành viên (bảng, không gồm nhóm trưởng; mẫu có 4 dòng → nhóm tối đa khoảng 5 người gồm nhóm trưởng, cần xác nhận ở thể lệ).
- B1 Tổng quan nghiên cứu trong/ngoài nước · B2 Ý tưởng khoa học, tính cấp thiết, tính mới · B3 Kết quả sơ khởi (nếu có) · B4 Tài liệu tham khảo · B5 Kế hoạch & phương pháp (B5.1 mục tiêu, B5.2 các nội dung kèm mục tiêu + phương pháp) · B6 Sản phẩm (VD: 1 model AI, 1 website, 1 app; xóa dòng đỏ/bỏ tô vàng trước khi nộp).
- Cuối hồ sơ: ngày tháng + chữ ký nhóm trưởng.
- Gợi ý tên đề tài trong mẫu: "Tối ưu hóa sơ đồ cắt vải bằng thuật toán xếp đa giác bất quy tắc có xoay tự do", "Nesting 2D cho ngành may…", "Heuristic kết hợp No-Fit Polygon…", "Bottom-Left Fill cải tiến cho đa giác lõm".
- Form đăng ký Google (cần đăng nhập, chưa đọc được): https://docs.google.com/forms/d/e/1FAIpQLSekg__NaeLpvtJDSXkxNv6bWdfmncoLMzfIVsNsVFsn3kN8Kw/viewform

## Còn thiếu / việc cần làm
- Thể lệ chính thức (file `Thelecuocthi.txt.txt` rỗng): giải thưởng, lịch từng vòng, đối tượng, quy mô đội, cách nộp bài, cách đo thời gian chạy.
- Nội dung form đăng ký Google.
- Dataset (1000 file `set_000000..999.json` + README) ở repo GitHub miqua2308/ITHackathon; chưa tải về (user dặn không crawl code web).
- Chưa có code giải; chưa có checker local.
