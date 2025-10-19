# RC4 Algorithm Implementation

Đây là chương trình mã hóa/giải mã sử dụng thuật toán RC4 (Rivest Cipher 4) được viết bằng C++.

## 📁 Cấu trúc Project

```
rc4algorithm/
├── rc4_utils.h           # Các hàm tiện ích RC4 (KSA, PRGA)
├── rc4_encrypt.h         # Module mã hóa
├── rc4_decrypt.h         # Module giải mã
├── main_encrypt.cpp      # Chương trình mã hóa
├── main_decrypt.cpp      # Chương trình giải mã
├── main_test_keystream.cpp # Chương trình sinh keystream để test
└── README.md            # File hướng dẫn này
```

## 🔧 Yêu cầu hệ thống

- **Compiler**: GCC/G++ hoặc MinGW (Windows)
- **C++ Standard**: C++11 trở lên
- **Hệ điều hành**: Windows, Linux, macOS

## 📦 Cài đặt

### Windows (sử dụng MinGW)
```bash
# Kiểm tra g++ đã cài chưa
g++ --version

# Nếu chưa có, tải MinGW từ: https://www.mingw-w64.org/
```

### Linux/macOS
```bash
# Ubuntu/Debian
sudo apt-get install g++

# macOS
xcode-select --install
```

## 🚀 Hướng dẫn sử dụng

### 1. Biên dịch chương trình

#### Mã hóa
```bash
g++ main_encrypt.cpp -o encrypt.exe
```

#### Giải mã
```bash
g++ main_decrypt.cpp -o decrypt.exe
```

#### Sinh keystream (test)
```bash
g++ main_test_keystream.cpp -o test_keystream.exe
```

### 2. Chạy chương trình mã hóa

```bash
# Windows
.\encrypt.exe

# Linux/macOS
./encrypt
```

**Ví dụ:**
```
=== RC4 ENCRYPTION PROGRAM ===
Plaintext: Hanoi University of Science and Technology
Enter encryption key: MySecretKey

--- ENCRYPTION RESULT ---
Ciphertext (Binary):
01001001 01100111 10111000 11101110 10110001 10101000...

Ciphertext (Hex): 49 67 B8 EE B1 A8 6C 32...
```

### 3. Chạy chương trình giải mã

```bash
# Windows
.\decrypt.exe

# Linux/macOS
./decrypt
```

**Ví dụ:**
```
=== RC4 DECRYPTION PROGRAM ===
Enter decryption key: MySecretKey
Enter ciphertext (hex format, e.g., A3 B2 C1): 49 67 B8 EE B1 A8 6C 32...

--- DECRYPTION RESULT ---
Ciphertext (Binary):
01001001 01100111 10111000...

Decrypted text: Hanoi University of Science and Technology
```

## 🧪 Test Vectors

### Test Vector 1: Key cơ bản
```
Key: "Key"
Plaintext: "Plaintext"
Ciphertext (Hex): BB F3 16 E8 D9 40 AF 0A D3
```

### Test Vector 2: Key phức tạp
```
Key: "MySecretKey"
Plaintext: "Hanoi University of Science and Technology"
Ciphertext (Hex): 49 67 B8 EE B1 A8 6C 32 D4 AA A2 31 2F 6E D1 D4 
                  88 03 F7 ED E8 83 74 B4 C3 D6 A5 98 DF 5F 79 CC 
                  A3 7E 4A 15 3A 84 7F 2A 20 B2
```

### Test Vector 3: Key ngắn
```
Key: "a"
Plaintext: "Hello"
Ciphertext (Hex): 2F 8B C2 36 B3
```

### Test Vector 4: Chuỗi rỗng
```
Key: "TestKey"
Plaintext: ""
Ciphertext (Hex): (empty)
```

### Test Vector 5: Ký tự đặc biệt
```
Key: "SecureKey123"
Plaintext: "Hello World! @#$%"
Ciphertext (Hex): A5 C8 7F 3E 2B 9A 12 F4 E6 D1 45 8C 73 A2 B9 E7 C3
```

## 📊 Sinh keystream để kiểm tra chất lượng

Chương trình `main_test_keystream.cpp` được sử dụng để sinh ra một luồng keystream dài từ RC4, giúp kiểm tra tính ngẫu nhiên của thuật toán bằng **Dieharder test suite**.

### Cách sử dụng:

1. **Biên dịch:**
```bash
g++ main_test_keystream.cpp -o test_keystream.exe
```

2. **Chạy chương trình:**
```bash
# Windows
.\test_keystream.exe

# Linux/macOS
./test_keystream
```

3. **Output:**
```
Generating 10000000 bytes of RC4 keystream...
Successfully generated file: rc4_keystream.bin
```

4. **Kết quả:**
   - File `rc4_keystream.bin` chứa 10MB dữ liệu keystream ngẫu nhiên
   - Có thể tăng kích thước trong code: `long length = 10000000;`
   - **Khuyến nghị cho Dieharder**: Tối thiểu 10MB, tốt nhất 100MB+


## 🎲 Kiểm tra chất lượng với Dieharder

**Dieharder** là bộ test thống kê mạnh mẽ để kiểm tra chất lượng của bộ sinh số ngẫu nhiên (RNG). Nó bao gồm nhiều test kiểm tra tính ngẫu nhiên, độc lập và phân phối của dữ liệu.

### 1. Cài đặt Dieharder

#### Linux (Ubuntu/Debian):
```bash
sudo apt-get update
sudo apt-get install dieharder
```

#### Linux (Fedora/CentOS):
```bash
sudo yum install dieharder
```

#### macOS (Homebrew):
```bash
brew install dieharder
```

#### Windows:
```bash
# Sử dụng WSL (Windows Subsystem for Linux)
wsl --install
# Sau đó cài đặt theo hướng dẫn Linux

# Hoặc dùng Cygwin/MSYS2
```

### 2. Sinh keystream cho Dieharder

**Chỉnh sửa `main_test_keystream.cpp`** để sinh đủ dữ liệu:

```cpp
// Thay đổi dòng này:
long length = 100000000;  // 100MB - đủ cho hầu hết các test

// Hoặc cho test đầy đủ:
long length = 1000000000; // 1GB - test toàn diện
```

**Biên dịch và chạy:**
```bash
g++ main_test_keystream.cpp -o test_keystream.exe
.\test_keystream.exe
```

### 3. Chạy Dieharder tests

#### Test nhanh (chỉ một vài test):
```bash
dieharder -g 201 -f rc4_keystream.bin -d 0
```

#### Test đầy đủ (tất cả các test):
```bash
dieharder -g 201 -f rc4_keystream.bin -a
```

#### Test cụ thể:
```bash
# Birthday test
dieharder -g 201 -f rc4_keystream.bin -d 0

# Overlapping permutations test
dieharder -g 201 -f rc4_keystream.bin -d 1

# Binary rank test (32x32)
dieharder -g 201 -f rc4_keystream.bin -d 2

# Bitstream test
dieharder -g 201 -f rc4_keystream.bin -d 3

# OPSO test
dieharder -g 201 -f rc4_keystream.bin -d 4

# OQSO test
dieharder -g 201 -f rc4_keystream.bin -d 5

# DNA test
dieharder -g 201 -f rc4_keystream.bin -d 6

# Count the 1s (stream) test
dieharder -g 201 -f rc4_keystream.bin -d 7

# Count the 1s (byte) test
dieharder -g 201 -f rc4_keystream.bin -d 8

# Parking lot test
dieharder -g 201 -f rc4_keystream.bin -d 9

# Minimum distance test
dieharder -g 201 -f rc4_keystream.bin -d 10

# Random spheres test
dieharder -g 201 -f rc4_keystream.bin -d 11

# Squeeze test
dieharder -g 201 -f rc4_keystream.bin -d 12

# Sums test
dieharder -g 201 -f rc4_keystream.bin -d 13

# Runs test
dieharder -g 201 -f rc4_keystream.bin -d 14

# Craps test
dieharder -g 201 -f rc4_keystream.bin -d 15
```

#### Lưu kết quả vào file:
```bash
dieharder -g 201 -f rc4_keystream.bin -a > dieharder_results.txt
```

### 4. Hiểu kết quả Dieharder

Dieharder trả về **p-value** cho mỗi test:

| P-value | Ý nghĩa | Kết quả |
|---------|---------|---------|
| p < 0.01 | **FAILED** | ❌ Không ngẫu nhiên |
| 0.01 ≤ p < 0.05 | **WEAK** | ⚠️ Nghi ngờ |
| 0.05 ≤ p ≤ 0.95 | **PASSED** | ✅ Ngẫu nhiên tốt |
| 0.95 < p ≤ 0.99 | **WEAK** | ⚠️ Nghi ngờ |
| p > 0.99 | **FAILED** | ❌ Quá đồng đều |

**Ví dụ output:**
```
#=============================================================================#
#            dieharder version 3.31.1 Copyright 2003 Robert G. Brown          #
#=============================================================================#
   rng_name    |rands/second|   Seed   |
stdin_input_raw|  8.33e+06  |3927818562|
#=============================================================================#
        test_name   |ntup| tsamples |psamples|  p-value |Assessment
#=============================================================================#
   diehard_birthdays|   0|       100|     100|0.56789012|  PASSED
      diehard_operm5|   0|   1000000|     100|0.23456789|  PASSED
  diehard_rank_32x32|   0|     40000|     100|0.78901234|  PASSED
    diehard_bitstream|   0|   2097152|     100|0.34567890|  PASSED
         diehard_opso|   0|   2097152|     100|0.01234567|  WEAK
         diehard_oqso|   0|   2097152|     100|0.00891234|  FAILED
          diehard_dna|   0|   2097152|     100|0.45678901|  PASSED
```

### 5. Đánh giá RC4 với Dieharder

**⚠️ RC4 có thể FAIL một số test** vì các lý do sau:

1. **Bias trong keystream đầu tiên**: 
   - 256-3072 bytes đầu có bias thống kê
   - **Giải pháp**: Bỏ qua bytes đầu tiên

2. **Weak keys**: Một số key tạo keystream yếu

3. **Long-term bias**: Sau nhiều GB có thể xuất hiện pattern

**Cải thiện kết quả:**

```cpp
// Trong main_test_keystream.cpp, bỏ qua 3072 bytes đầu:
vector<unsigned char> keystream = RC4Utils::generateKeystream(S, length + 3072);

// Chỉ ghi từ byte thứ 3072 trở đi
fout.write((char*)(keystream.data() + 3072), length);
```

### 6. So sánh với RNG khác

Để so sánh RC4 với các RNG khác:

```bash
# Test với /dev/urandom (RNG của hệ thống)
dieharder -g 200 -f /dev/urandom -a

# Test với RNG khác trong Dieharder
dieharder -g 18 -a  # MT19937 (Mersenne Twister)
dieharder -g 19 -a  # KISS
```

### 7. Các tham số Dieharder quan trọng

```bash
# -g: Loại generator (201 = file input raw binary)
# -f: File input
# -d: Test ID cụ thể
# -a: Chạy tất cả test
# -p: Số lượng p-samples
# -t: Số lượng test samples
```

### 8. Kết quả mong đợi

**RC4 tiêu chuẩn (không bỏ bytes đầu):**
- ❌ Có thể FAIL: 5-15% tests
- ⚠️ WEAK: 10-20% tests
- ✅ PASS: 65-85% tests

**RC4 cải tiến (bỏ 3072 bytes đầu):**
- ❌ FAIL: 0-5% tests
- ⚠️ WEAK: 5-10% tests
- ✅ PASS: 85-95% tests



## 🔬 Cách thực hiện test vectors thủ công

### Bước 1: Mã hóa
```bash
# Chạy encrypt với key: "TestKey"
.\encrypt.exe
# Nhập key khi được hỏi
# Copy ciphertext hex từ output
```

### Bước 2: Giải mã
```bash
# Chạy decrypt với cùng key
.\decrypt.exe
# Nhập key: "TestKey"
# Paste ciphertext hex vừa copy
# Kiểm tra kết quả có khớp với plaintext ban đầu không
```

### Bước 3: So sánh với test vectors
```bash
# So sánh ciphertext hex của bạn với test vectors ở trên
# Nếu khớp = Implementation đúng ✓
```

## 🎯 Các tính năng

- ✅ Mã hóa RC4 stream cipher
- ✅ Giải mã RC4
- ✅ Hiển thị kết quả dạng Binary và Hex
- ✅ Key Scheduling Algorithm (KSA)
- ✅ Pseudo-Random Generation Algorithm (PRGA)
- ✅ Sinh keystream cho mục đích kiểm tra
- ✅ Test vectors chuẩn

## ⚠️ Lưu ý bảo mật

> **CẢNH BÁO:** RC4 có nhiều lỗ hổng bảo mật đã được phát hiện và **KHÔNG NÊN** sử dụng trong các ứng dụng thực tế. Chương trình này chỉ phục vụ mục đích học tập và nghiên cứu.

**Các vấn đề bảo mật đã biết:**
- Bias trong keystream đầu tiên (nên bỏ 256-3072 bytes đầu)
- Tấn công FMS (Fluhrer, Mantin, Shamir)
- Tấn công phân tích thống kê
- Không nên dùng cùng key cho nhiều message

**Thuật toán thay thế an toàn hơn:**
- ChaCha20
- AES-GCM
- Salsa20

## 📚 Thuật toán RC4

### Key Scheduling Algorithm (KSA)
```
Khởi tạo S-box từ 0-255
For i = 0 to 255:
    S[i] = i

j = 0
For i = 0 to 255:
    j = (j + S[i] + key[i mod keyLength]) mod 256
    Swap(S[i], S[j])
```

### Pseudo-Random Generation Algorithm (PRGA)
```
i = 0, j = 0
For mỗi byte trong plaintext:
    i = (i + 1) mod 256
    j = (j + S[i]) mod 256
    Swap(S[i], S[j])
    t = (S[i] + S[j]) mod 256
    keystream_byte = S[t]
    ciphertext_byte = plaintext_byte XOR keystream_byte
```

## 🔍 Cấu trúc code

### rc4_utils.h
- `initializeKSA()`: Khởi tạo S-box theo key
- `generateKeystream()`: Sinh keystream sử dụng PRGA
- `toBinaryString()`: Chuyển bytes thành binary string

### rc4_encrypt.h
- `encrypt()`: Mã hóa plaintext thành ciphertext

### rc4_decrypt.h
- `decrypt()`: Giải mã ciphertext thành plaintext

## 🐛 Troubleshooting

### Lỗi: "command not found" hoặc "not recognized"
```bash
# Windows PowerShell, thêm .\ trước tên file
.\encrypt.exe

# Hoặc dùng đường dẫn đầy đủ
C:\Users\ASUS\rc4algorithm\encrypt.exe
```

### Lỗi biên dịch: "No such file or directory"
```bash
# Kiểm tra tất cả file .h có trong thư mục không
dir *.h

# Đảm bảo chạy lệnh g++ từ đúng thư mục
cd c:\Users\ASUS\rc4algorithm
```

### Kết quả giải mã sai
```bash
# Kiểm tra:
1. Key có giống nhau giữa encrypt và decrypt không?
2. Ciphertext hex có copy đầy đủ không?
3. Có khoảng trắng thừa trong hex input không?
```

## 📖 Tham khảo

- [RC4 on Wikipedia](https://en.wikipedia.org/wiki/RC4)
- [RFC 7465 - Prohibiting RC4 Cipher Suites](https://tools.ietf.org/html/rfc7465)
- [Applied Cryptography by Bruce Schneier](https://www.schneier.com/books/applied-cryptography/)


