# Tài liệu tham khảo cho bài Nesting 2D (IT Hackathon 2026)

Mục đích: cơ sở kiến thức cho solver và cho mục B1/B4 của Hồ sơ Mẫu S1. **Chỉ ghi điều đã xác minh**; mỗi nguồn có mức đọc:
- **Đọc nội dung**: đã tải văn bản và đọc phần liên quan.
- **Đọc gián tiếp**: chỉ thấy qua phần tổng quan của một bài khác.
- **Chỉ thư mục**: mới xác minh tiêu đề, tác giả, năm, nơi đăng (qua tìm kiếm), chưa đọc nội dung. Không dẫn số liệu từ nhóm này.

## A. Đã đọc nội dung

| # | Nguồn | Dùng vào đâu |
|---|---|---|
| 1 | J. Gardeyn, G. Vanden Berghe, T. Wauters. *An open-source heuristic to reboot 2D nesting research* (sparrow). arXiv:2509.13329v3 [cs.CG], 11/2/2026. | Lõi tìm kiếm: bài toán khả thi "gỡ chồng lấn" thay vì cấm chồng; độ nặng va chạm bằng các hình tròn nội tiếp (pole) có đuôi giảm dần; trọng số cặp kiểu guided local search (nhân 1,2–2,0 khi còn chồng, nhân 0,95 khi hết); lấy mẫu khắp tấm + quanh chỗ cũ rồi tinh chỉnh bằng tọa độ giảm dần; hai pha thăm dò / nén. Số liệu của họ: TROUSERS 91,73% (trung bình 100 lần chạy, 20 phút, 3 luồng, Ryzen 9 7950X), tốt nhất 92,62%. **Mục 12 của bài nói rõ sparrow "thiếu cơ chế lặp lại" cụm mảnh giống nhau** trên các bộ đồng nhất; đây là khoảng trống đề của ta khai thác. |
| 2 | J. Gardeyn, G. Vanden Berghe, T. Wauters. *Decoupling Geometry from Optimization in 2D Irregular Cutting and Packing Problems: an Open-Source Collision Detection Engine* (jagua-rs). arXiv:2508.08341v4, 3/10/2025. | Đơn giản hóa đa giác chỉ theo hướng **phình ra ngoài** (hình mới luôn chứa hình cũ, ngưỡng theo % diện tích; ví dụ 107 cạnh còn 36 cạnh ở 0,1%). Pole là hình tròn nội tiếp tìm bằng polylabel mở rộng. Lập luận **không dùng NFP khi xoay tự do**: phải tính (m·n)² NFP. Bài không đưa tốc độ so với NFP/raster. |
| 3 | B. K. Nielsen. *An efficient solution method for relaxed variants of the nesting problem*. CATS 2007, tr. 123–130 (đọc bản in lại làm "Paper B" trong báo cáo DIKU 08-06). | **Mẫu lặp tuần hoàn**: bỏ ràng buộc biên giữa các lần lặp, chỉ yêu cầu bản dời `(i·l, j·w)` không chồng; tối thiểu hóa chu kỳ. Trên các bộ may mặc ESICUP, lặp theo một chiều tăng tỉ lệ dùng vải 0,15–1,20 điểm phần trăm, tương ứng giảm phế liệu 1,1–5,7% (thí nghiệm của họ không dùng xoay). Tác giả nêu xoay tự do là việc để lại. |
| 4 | T. Imamichi. *Nonlinear Programming Based Algorithms to Cutting and Packing Problems* (luận án, Đại học Kyoto; nền của Imamichi, Yagiura, Nagamochi, *Discrete Optimization* 6(4), 2009, 345–361). | Tách chồng lấn bằng quasi-Newton L-BFGS, độ ngập sâu từ NFP; thao tác hoán đổi hai đa giác. Bảng kết quả ghi ILSQN trên TROUSERS 88,69% (trung bình), 89,79% (tốt nhất); chưa kiểm tra cột và thời gian của bảng. |
| 5 | F. da Fonseca, Y. Gerard. *Shadoks Approach to Knapsack Polygonal Packing*. arXiv:2403.20123 (SoCG 2024); và tổng quan *Maximum Polygon Packing: The CG:SHOP Challenge 2024*, arXiv:2403.16203. | Bài học: tối ưu nguyên (ILP) chỉ hiệu quả ở quy mô nhỏ; tham lam trên lưới vị trí rồi "đẩy" thắng ở quy mô lớn; cụm mảnh cố định chỉ dùng hạn chế vì khó mở rộng. |

## B. Đọc gián tiếp

| Nguồn | Điều rút ra (qua Nielsen 2007) |
|---|---|
| G. Kuperberg, W. Kuperberg. *Double-lattice packings of convex bodies in the plane*. Discrete Comput. Geom. 1990. | Gói đôi mạng (một mạng cho mảnh P, một mạng cho bản xoay 180° của P) cho mật độ ít nhất √3/2 ≈ 86,6% với đa giác lồi. Gợi ý trực tiếp cho chế độ "bản sao xoay 180°" (p2) trong solver. Chỉ chứng minh cho đa giác lồi; mảnh rập của ta lõm nên p2 ở đây là heuristic. |
| Torda và cs., *Densest plane group packings of regular polygons*, arXiv:2207.08959 (mới xem phần giới thiệu). | Với đa giác đều, nhóm đối xứng p2 cho mật độ cao nhất trong các nhóm đã xét. Chỉ áp dụng cho đa giác đều. |

## C. Chỉ thư mục (chưa đọc nội dung, không dẫn số liệu)

- J. A. Bennell, J. F. Oliveira. *The geometry of nesting problems: A tutorial*. EJOR 184, 2008. (NFP, phi-function; điểm vào chuẩn của lĩnh vực.)
- J. Egeblad, B. K. Nielsen, A. Odgaard. *Fast neighborhood search for two- and three-dimensional nesting problems*. EJOR 183(3), 2007, 1249–1266.
- A. Elkeran. *A new approach for sheet nesting problem using guided cuckoo search and pairwise clustering*. EJOR 231(3), 2013, 757–769.
- S. Umetani, S. Murakami. *Coordinate descent heuristics for the irregular strip packing problem of rasterized shapes*. EJOR 303(3), 2022, 1009–1026 (arXiv:2104.04525).
- Abeysooriya, Bennell, Martinez-Sykora. *Jostle heuristics for the 2D-irregular shapes bin packing problems with free rotation*. Int. J. Production Economics 195, 2018, 12–26.
- Peralta, Andretta, Oliveira. *Solving irregular strip packing problems with free rotations using separation lines*. arXiv:1707.07177.
- Z. Li, V. Milenkovic. *Compaction and separation algorithms for non-convex polygons and their applications* (báo cáo Harvard TR-13-93; máy chủ trả lỗi 429 nên chưa đọc được).
- Kallus, Kusner. *The local optimality of the double lattice packing*. arXiv:1509.02241.
- Abdou và cs. (2025), học tăng cường chọn góc xoay cho nesting, J. Intell. Manuf. (chỉ thấy trang tóm tắt).
- Fraunhofer SCAI, trang sản phẩm AutoNester-T: sơ đồ quần 64 mảnh đạt 89,1% trong 1 phút. Đây là trang quảng cáo của nhà cung cấp, không phải kết quả kiểm chứng độc lập.

## D. Điều chưa biết hoặc chưa tìm thấy

- Chưa tìm thấy công trình nào kết hợp đủ: mẫu tuần hoàn + gỡ chồng lấn + xoay tự do + mục tiêu "tối đa số bộ đủ trên chiều dài cố định". Đây là kết quả của vài lượt tìm kiếm, **không** phải khảo sát tài liệu đầy đủ, nên không nên ghi "chưa ai làm" vào hồ sơ; chỉ nên ghi "trong các nguồn chúng tôi đã đọc".
- Số liệu của các bài trên đo trên bộ ESICUP (một tấm, nhiều loại mảnh khác nhau, mục tiêu rút ngắn chiều dài), **khác** đề này (nhiều bộ giống hệt nhau, mục tiêu đếm số bộ). Chỉ dùng làm mốc tham khảo, không so trực tiếp.

## E. Ánh xạ sang mã (`solver/`)

| Kỹ thuật | Nguồn | Nơi dùng |
|---|---|---|
| Nới mỗi mảnh 0,5 mm cho khe 1 mm, đơn giản hóa chỉ phình ra | #2 | `geometry.hpp` (`simplifyOut`, `offsetOut`), `instance.hpp` |
| Pole + độ nặng va chạm có đuôi giảm dần | #1 | `geometry.hpp` (`makePoles`), `layout.hpp` (`severity`) |
| Trọng số cặp, gỡ chồng, lấy mẫu + tọa độ giảm dần | #1 | `layout.hpp` (`updateWeights`, `relocate`, `descend`, `separate`) |
| Miền tuần hoàn theo chiều dài | #3 | `layout.hpp` (chế độ `per`), `periodic.hpp` |
| Bản sao xoay 180° (p2) | #3 (đoạn tổng quan), #B | `layout.hpp` (`p2`) |
| Cắt mẫu thành tấm hữu hạn, đếm bộ theo loại mảnh | của nhóm | `finite.hpp` |
| Thêm 1 bộ bằng cách cho chồng tạm rồi gỡ | #1 | `refine.hpp` |
