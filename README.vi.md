# Lưu trữ Lập trình thi đấu

*Thuật toán · Cấu trúc dữ liệu · Giải thuật · C++*

**[English version](README.md)**

Repository này lưu trữ tài liệu lập trình thi đấu cá nhân.

## Duyệt repository

- **[Lời giải](solutions/)** — các tệp mã nguồn C++, được sắp xếp theo Online Judge và có thể kèm theo chủ đề.
- **[Ghi chú](notes/README.vi.md)** — các ghi chú Markdown tiếng Việt và tiếng Anh được lưu trong những tệp riêng biệt.
- **[Công cụ kiểm tra biên dịch](tools/README.vi.md)** — biên dịch một tệp, một thư mục hoặc toàn bộ kho lưu trữ mà không cần mở từng lời giải trong IDE.

## Quy ước

- Lưu mỗi lời giải đã nộp vào một tệp `.cpp` riêng trong thư mục `solutions/`.
- Đặt tên tệp theo mẫu `<Mã bài> - <Tên bài>.cpp`, ví dụ `1094 - Increasing Array.cpp`.
- Ghi lại đường dẫn gốc của bài toán và mô tả hướng tiếp cận hoặc độ phức tạp khi cần thiết.
- Đặt các ghi chú trong thư mục `notes/`, tách riêng bài viết tiếng Việt và tiếng Anh.
- Không đưa các tệp thực thi đã biên dịch, thông tin riêng tư và thiết lập trình soạn thảo cá nhân lên Git.

## Môi trường và quy trình làm việc

**Ngôn ngữ:** GNU++23 (`-std=gnu++23`). **Trình biên dịch:** GNU G++ / MinGW, như khi sử dụng Code::Blocks trên Windows.

[Công cụ kiểm tra biên dịch](tools/README.vi.md) là tùy chọn và chỉ kiểm tra xem các tệp mã nguồn có biên dịch và liên kết được hay không; **công cụ không xác minh tính đúng đắn của thuật toán hay kết quả Accepted**.

---
