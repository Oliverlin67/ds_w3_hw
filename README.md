# Code Homework 3

## 檔案說明
```
coyu@CoYuMacBook-Pro w3_hw % tree
.
├── input1.csv         # Part 1 input
├── input2.csv         # Part 2 input
├── output1.csv        # generate after run
├── output2.csv        # generate after run
├── README.md          # 本說明文件
├── w3-macos-arm64.    # compiled macOS(arm64) binary file
├── w3-win-x86_64.exe  # compiled windows(x86-64) binary file
└── w3.cpp             # source code

1 directory, 8 files
```

## 使用之編譯指令

> Host: macOS(arm64)

COmpile for macOS(arm64):
```bash
clang++ -std=c++20 -O2 -arch arm64 w3.cpp -o w3-macos-arm64
```
Compile for windows(x84-64):
```bash
x86_64-w64-mingw32-g++ -std=c++20 -O2 -static w3.cpp -o w3-win-x86_64.exe
```

## 執行方式:

- macOS(arm64)
```bash
./w3-macos-arm64
```

- Windows(x86-64)
```bash
./w3-win-x86_64.exe
```

## Ref.
- [String Split C++](https://shengyu7697.github.io/cpp-string-split)