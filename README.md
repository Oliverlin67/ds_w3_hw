# Code Homework 3

## Env Requirments
- C++ Compiler: MinGW
- C++ Compiler: Clang++(if you need to compile on macOS)
- Test input gen: Python 3

## 檔案說明
```bash
coyu@CoYuMacBook-Pro w3_hw % tree
.
├── gen.py             # Python script for generating input1.csv,input2.csv
├── input1.csv         # Part 1 input
├── input2.csv         # Part 2 input
├── output1.csv        # generate after run
├── output2.csv        # generate after run
├── README.md          # 本說明文件
├── w3-macos-arm64.    # compiled macOS(arm64) binary file
├── w3-win-x86_64.exe  # compiled windows(x86-64) binary file
└── w3.cpp             # source code

1 directory, 9 files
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

- 測試資料產生
```bash
python3 ./gen.py
```

- macOS(arm64)
```bash
./w3-macos-arm64
```

- Windows(x86-64)
```bash
./w3-win-x86_64.exe
```

## 執行結果

> after running: `./w3-macos-arm64 > run_output.txt`

> 請見 `run_output.txt` 



> copied from `run_output.txt` 
```bash
########### Part 1 ###########
[info]reading ./input1.csv....
[info]opened ./input1.csv
[info]reading rows
[############]
[success]data loaded, size:12
LVR:98765 98769 103823 153352 432452 503032 573298 598341 598433 605943 695847 732412 
VLR:432452 103823 98769 98765 153352 598341 573298 503032 695847 598433 605943 732412 
[第6次Insert的ID]search result:
[Node,ID=573298(gender:M, phone:900001005)]
[ID=657535]search result: 
[Data not found]
[第2次Insert的ID]search result:
[Node,ID=598341(gender:M, phone:900001001)]
[第9次Insert的ID]search result:
[Node,ID=98765(gender:M, phone:900001008)]
[ID=031570]search result:
[Data not found]
BST Depth: 5
[success] data saved
########### Part 1 completed ###########
########### Part 2 ###########
[info]reading ./output1.csv....
[info]opened ./output1.csv
[info]reading rows
[############]
[success]data loaded, size:12
LVR:98765 98769 103823 153352 432452 503032 573298 598341 598433 605943 695847 732412 
VLR:432452 103823 98769 98765 153352 598341 573298 503032 695847 598433 605943 732412 
part 1 depth:5, part 2 depth:5
[info]reading ./input2.csv....
[info]opened ./input2.csv
[info]reading rows
[############]
[success]data loaded, size:24
[第17次Insert的ID]search result:
[Node,ID=105943(gender:M, phone:900002004)]
[ID=649980]search result: 
[Data not found]
[第20次Insert的ID]search result:
[Node,ID=18769(gender:F, phone:900002007)]
[第24次Insert的ID]search result:
[Node,ID=13432(gender:F, phone:900002011)]
[ID=248966]search result:
[Data not found]
BST Depth: 7
[success] data saved
########### Part 2 completed ###########
########### Part 3 ###########
[info]reading ./output2.csv....
[info]opened ./output2.csv
[info]reading rows
[########################]
[success]data loaded, size:24
LVR:13432 18769 48765 95837 98765 98769 103823 105943 153352 191141 203823 398433 432452 473298 491452 503032 512011 573298 598341 598433 605943 695847 732412 732422 
VLR:432452 103823 98769 98765 95837 18769 13432 48765 153352 105943 191141 398433 203823 598341 573298 503032 491452 473298 512011 695847 598433 605943 732412 732422 
part 1 depth:5, part 2 depth:7, part 3 depth:7
########### Part 3 completed ###########
```

## Ref.
- [String Split C++](https://shengyu7697.github.io/cpp-string-split)