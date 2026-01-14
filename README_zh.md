# TString：轻量级跨平台 TCHAR 字符串类

## 概述
TString 是一个轻量级、头文件实现的 C++ 字符串类，灵感来自 MFC 的 CString，适用于跨平台开发（Windows、macOS、Linux）。它通过 TCHAR 机制抽象字符编码，支持在 ANSI（char）和 Unicode（wchar_t）构建间无缝切换。在非 Windows 平台，头文件自动模拟所有相关宏和类型，保证兼容性。

## 类简介
### 声明
```
class TString {
protected:
    TCHAR *m_lpszStr; // 字符串缓冲区指针
    int m_nSize;      // 缓冲区大小（含结尾符）
public:
    // 构造与析构
    TString();
    TString(int nLen);
    TString(const TCHAR chData);
    TString(const TCHAR *lpszData);
    TString(const TString &strData);
    TString(TString &&other) noexcept; // C++11
    ~TString();

    // 赋值
    TString &operator=(const TString &strData);
    TString &operator=(TString &&other) noexcept; // C++11
    TString &operator=(const TCHAR chData);
    TString &operator=(const TCHAR *lpszData);

    // 比较
    bool operator==(const TCHAR *lpszData) const;
    bool operator!=(const TCHAR *lpszData) const;
    bool operator<(const TCHAR *lpszData) const;
    bool operator<=(const TCHAR *lpszData) const;
    bool operator>(const TCHAR *lpszData) const;
    bool operator>=(const TCHAR *lpszData) const;

    // 拼接
    TString operator+(const TCHAR *lpszData) const;
    TString operator+(const TString &other) const;
    friend TString operator+(const TCHAR *lpszLeft, const TString &strRight);
    void operator+=(const TCHAR *lpszData);
    void operator+=(const TString &other);

    // 子串
    TString Mid(int nFirst, int nCount = -1) const;
    TString Left(int nCount) const;
    TString Right(int nCount) const;

    // 插入/删除
    int Insert(int nIndex, TCHAR ch);
    int Insert(int nIndex, const TCHAR *pstr);
    int Delete(int nIndex, int nCount = 1);
    int Remove(TCHAR chRemove);

    // 查找/替换
    int Find(TCHAR ch, int nStart = 0) const;
    int Find(const TCHAR *lpszSub, int nStart = 0) const;
    int ReverseFind(TCHAR ch) const;
    int Replace(TCHAR chOld, TCHAR chNew);
    int Replace(const TCHAR *lpszOld, const TCHAR *lpszNew);
    int FindOneOf(const TCHAR *lpszCharSet) const;

    // 大小写
    void MakeLower();
    void MakeUpper();
    int Compare(const TCHAR *lpsz) const;
    int CompareNoCase(const TCHAR *lpsz) const;

    // 去除空白
    void Trim();
    void TrimLeft();
    void TrimRight();
    void TrimLeft(TCHAR chTarget);
    void TrimRight(TCHAR chTarget);
    void TrimLeft(const TCHAR *lpszTargets);
    void TrimRight(const TCHAR *lpszTargets);

    // 格式化
    int Format(const TCHAR *lpszFormat, ...);
    void AppendFormat(const TCHAR *lpszFormat, ...);

    // 缓冲区
    TCHAR *GetBuffer(int nMinBufLength);
    void ReleaseBuffer(int nNewLength = -1);

    // 访问
    TCHAR GetAt(int nIndex) const;
    void SetAt(int nIndex, TCHAR ch);
    operator const TCHAR *() const;
    const TCHAR *GetString() const;
    void SetString(const TCHAR *pszSrc);
    void SetString(const TCHAR *pszSrc, int nLength);

    // 状态
    int GetLength() const;
    bool IsEmpty() const;
    void Empty();
    bool IsDirty() const;

    // 文件读写
    bool SaveToFile(const TCHAR *lpszFileName) const;
    bool LoadFromFile(const TCHAR *lpszFileName);
};
```

## 成员说明
- **TString()**：默认构造函数，创建空字符串。
- **TString(int nLen)**：预分配 nLen 字符的缓冲区。
- **TString(const TCHAR chData)**：用单个字符构造。
- **TString(const TCHAR *lpszData)**：用 C 风格字符串构造。
- **TString(const TString &strData)**：拷贝构造。
- **TString(TString &&other) noexcept**：移动构造（C++11）。
- **~TString()**：析构函数，释放内存。

### 赋值运算符
- **operator=**：支持 TString、移动、字符、C 字符串赋值。

### 比较运算符
- **operator==, !=, <, <=, >, >=**：与 C 字符串字典序比较。

### 拼接
- **operator+**：与 C 字符串或 TString 拼接。
- **operator+=**：追加 C 字符串或 TString。

### 子串
- **Mid, Left, Right**：提取子串。

### 插入/删除
- **Insert**：在指定位置插入字符或字符串。
- **Delete**：删除指定位置的子串。
- **Remove**：移除所有指定字符。

### 查找/替换
- **Find, ReverseFind**：查找字符或子串。
- **Replace**：替换字符或子串。
- **FindOneOf**：查找集合中任一字符首次出现位置。

### 大小写
- **MakeLower, MakeUpper**：转小写/大写。
- **Compare, CompareNoCase**：区分/不区分大小写比较。

### 去除空白
- **Trim, TrimLeft, TrimRight**：去除空白或指定字符。

### 格式化
- **Format**：格式化字符串（类似 sprintf）。
- **AppendFormat**：追加格式化字符串。

### 缓冲区
- **GetBuffer, ReleaseBuffer**：直接访问缓冲区（高级用法）。

### 访问
- **GetAt, SetAt**：获取/设置指定索引字符。
- **operator const TCHAR***：隐式转换为 C 字符串。
- **GetString**：获取 C 字符串指针。
- **SetString**：设置字符串内容。

### 状态
- **GetLength**：获取字符串长度。
- **IsEmpty**：判断是否为空。
- **Empty**：清空字符串。
- **IsDirty**：缓冲区大小与实际长度是否一致。

### 文件读写
- **SaveToFile**：保存字符串到文件。
- **LoadFromFile**：从文件加载字符串。

## 用法示例
```cpp
#include "TString.h"
TString str(_T("Hello"));
str += _T(" World");
str.MakeUpper();
printf("%s\n", (const char*)str); // ANSI 构建下
```

## 构建与测试
- 详见 `test/test.cpp` 测试用例。
- Windows：
  - ANSI 构建：`cl /I.. /Fe:test_ansi.exe test.cpp`
  - Unicode 构建：`cl /I.. /DUNICODE /Fe:test_unicode.exe test.cpp`
- macOS/Linux：
  - 构建：`g++ -Wall -I.. -o test_ansi test.cpp`
  - （非 Windows 平台不要用 `-DUNICODE`）

## 移植说明
- Windows 下，`TCHAR`、`_T()` 等宏由 `<tchar.h>` 提供。
- 非 Windows 下，这些宏在 `TString.h` 中自动定义。
- 仅在 Windows 下使用 `-DUNICODE`，其它平台始终用 ANSI。
- 所有字符串字面量建议用 `_T("...")` 保证兼容。

## 许可证
MIT License。如有 LICENSE 文件请参见。

## 作者
Gale（原作者，2007-2026）

## 更新日志
- 2026-01-13：增强跨平台兼容性，代码整理，文档完善。
- 2007-03-04：初始版本。
