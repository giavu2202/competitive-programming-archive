# Hướng dẫn C++ Compile Checker

**[Hướng dẫn tiếng Anh](README.md)**

Tool giúp **kiểm tra khả năng biên dịch của nhiều lời giải C++ chỉ bằng một lệnh**. Mỗi file `.cpp` được biên dịch riêng vì các bài Competitive Programming thường đều có hàm `main()`.

**Không cần mở từng file trong Code::Blocks hoặc cài GitHub Actions.**

> **Lưu ý:** Công cụ chỉ kiểm tra **biên dịch và liên kết chương trình**; không chạy test input/output và không chứng minh bài đã Accepted trên Online Judge.

## 1. Cần chuẩn bị gì?

- **Windows + Git Bash** (đi kèm Git for Windows).
- **GNU G++ (MinGW)**, ưu tiên compiler có sẵn trong **Code::Blocks**.
- Repository đã được tải về máy bằng Git.

Mặc định là **GNU++23** (`-std=gnu++23`). Script đã thiết lập sẵn; **không cần gõ lại chuẩn C++ mỗi lần kiểm tra**.

### Thiết lập lần đầu

Nếu chưa tải repository:

```bash
git clone https://github.com/giavu2202/competitive-programming-archive.git
cd competitive-programming-archive
```

Nếu đã clone trước đó, mở Git Bash và đi tới thư mục repository. Ví dụ, nếu lưu trong `~/Projects`:

```bash
cd ~/Projects/competitive-programming-archive
```

Kiểm tra trình biên dịch:

```bash
g++ --version
command -v g++
```

Nếu `g++` **không tìm thấy**, hoặc muốn dùng đúng trình biên dịch của Code::Blocks, vào **Code::Blocks → Settings → Compiler → Toolchain executables** để xem đường dẫn cài đặt.

Ví dụ nếu Code::Blocks được cài tại `C:\Program Files\CodeBlocks\MinGW`, chạy trong **Git Bash**:

```bash
export PATH="/c/Program Files/CodeBlocks/MinGW/bin:$PATH"

g++ --version
command -v g++
```

Lệnh `export` chỉ có hiệu lực với cửa sổ Git Bash hiện tại. Nếu đã kiểm tra thành công và muốn thiết lập lâu dài, thêm dòng `export PATH=...` đó **một lần** vào file `~/.bashrc`, sau đó mở lại Git Bash. Nếu Code::Blocks cài ở chỗ khác, hãy thay đường dẫn cho đúng.

## 2. Bảng lệnh cần nhớ

Mở Git Bash **tại thư mục gốc repository** (nơi có `solutions/` và `tools/`).

| Muốn kiểm tra                            | Lệnh cần chạy                                                                                                          |
| ---------------------------------------- | ---------------------------------------------------------------------------------------------------------------------- |
| **Toàn bộ** file `.cpp`                  | `bash tools/compile-checker/check-compile.sh all`                                                                      |
| Mọi bài **CSES**                         | `bash tools/compile-checker/check-compile.sh dir solutions/cses`                                                       |
| Chỉ thư mục CSES **Dynamic Programming** | `bash tools/compile-checker/check-compile.sh dir solutions/cses/dynamic-programming`                                   |
| **Một** file                             | `bash tools/compile-checker/check-compile.sh files "solutions/cses/introductory-problems/1094 - Increasing Array.cpp"` |

Nếu muốn kiểm tra **nhiều file được chọn**:

```bash
bash tools/compile-checker/check-compile.sh files \
  "solutions/cses/introductory-problems/1094 - Increasing Array.cpp" \
  "solutions/cses/dynamic-programming/1633 - Dice Combinations.cpp"
```

Với tên file có khoảng trắng, hãy đặt toàn bộ đường dẫn trong dấu nháy khi dùng chế độ `files`. Đối với tên có dấu `!`, nên dùng dấu nháy đơn trong Git Bash.

Không cần cập nhật README khi bổ sung bài hoặc nền tảng Online Judge mới; script tự tìm file trong thư mục bạn chọn.

## 3. Đọc kết quả

Ví dụ kết quả thành công:

```text
[CHECK] solutions/cses/introductory-problems/1094 - Increasing Array.cpp
[OK] solutions/cses/introductory-problems/1094 - Increasing Array.cpp

Summary: 1 passed, 0 failed, 1 total
```

- `[OK]`: file biên dịch và liên kết thành công.
- `[FAIL]`: có lỗi; xem thông báo của G++ ngay phía trên.
- `Summary`: tổng số file đạt và không đạt.
- **Cảnh báo (warning)** có thể xuất hiện nhưng file vẫn được tính là thành công.

Script **biên dịch từng file độc lập**, tự xóa file thực thi tạm và **không sửa nội dung lời giải**.

## 4. Lỗi thường gặp

| Lỗi                                                                 | Cách xử lý                                                                                         |
| ------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------- |
| `g++: command not found` hoặc `Compiler not found: g++`             | Thiết lập đường dẫn MinGW của Code::Blocks như phần 1.                                             |
| `tools/compile-checker/check-compile.sh: No such file or directory` | Chuyển vào **thư mục gốc repository**, rồi chạy lại.                                               |
| `unrecognized command-line option '-std=gnu++23'`                   | Kiểm tra `g++ --version` và `command -v g++`; có thể Git Bash đang dùng compiler khác hoặc quá cũ. |
| Có dòng `[FAIL]`                                                    | Đọc lỗi biên dịch phía trên, sửa file đó rồi kiểm tra lại.                                         |
| `No .cpp files to check`                                            | Kiểm tra lại đường dẫn thư mục hoặc tên file.                                                      |

## 5. Khi nào nên kiểm tra?

Dùng `dir` sau khi thêm một nhóm bài cùng chủ đề; dùng `all` sau khi chỉnh sửa hàng loạt hoặc trước khi giới thiệu portfolio. **Không bắt buộc chạy sau mỗi lần nộp Accepted.**

Xem script gốc: [`check-compile.sh`](check-compile.sh).
