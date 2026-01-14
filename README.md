# TString: Lightweight Cross-Platform TCHAR String Class

## Overview
TString is a lightweight, header-only C++ string class inspired by MFC's CString, designed for cross-platform development (Windows, macOS, Linux). It abstracts character encoding using the TCHAR mechanism, allowing seamless switching between ANSI (char) and Unicode (wchar_t) builds. On non-Windows platforms, all necessary macros and types are emulated for compatibility.

## Class Summary
### Declaration
```
class TString {
protected:
    TCHAR *m_lpszStr; // Pointer to string buffer
    int m_nSize;      // Buffer size (including terminator)
public:
    // Constructors & Destructor
    TString();
    TString(int nLen);
    TString(const TCHAR chData);
    TString(const TCHAR *lpszData);
    TString(const TString &strData);
    TString(TString &&other) noexcept; // C++11
    ~TString();

    // Assignment
    TString &operator=(const TString &strData);
    TString &operator=(TString &&other) noexcept; // C++11
    TString &operator=(const TCHAR chData);
    TString &operator=(const TCHAR *lpszData);

    // Comparison
    bool operator==(const TCHAR *lpszData) const;
    bool operator!=(const TCHAR *lpszData) const;
    bool operator<(const TCHAR *lpszData) const;
    bool operator<=(const TCHAR *lpszData) const;
    bool operator>(const TCHAR *lpszData) const;
    bool operator>=(const TCHAR *lpszData) const;

    // Concatenation
    TString operator+(const TCHAR *lpszData) const;
    TString operator+(const TString &other) const;
    friend TString operator+(const TCHAR *lpszLeft, const TString &strRight);
    void operator+=(const TCHAR *lpszData);
    void operator+=(const TString &other);

    // Substring
    TString Mid(int nFirst, int nCount = -1) const;
    TString Left(int nCount) const;
    TString Right(int nCount) const;

    // Insert/Delete
    int Insert(int nIndex, TCHAR ch);
    int Insert(int nIndex, const TCHAR *pstr);
    int Delete(int nIndex, int nCount = 1);
    int Remove(TCHAR chRemove);

    // Find/Replace
    int Find(TCHAR ch, int nStart = 0) const;
    int Find(const TCHAR *lpszSub, int nStart = 0) const;
    int ReverseFind(TCHAR ch) const;
    int Replace(TCHAR chOld, TCHAR chNew);
    int Replace(const TCHAR *lpszOld, const TCHAR *lpszNew);
    int FindOneOf(const TCHAR *lpszCharSet) const;

    // Case
    void MakeLower();
    void MakeUpper();
    int Compare(const TCHAR *lpsz) const;
    int CompareNoCase(const TCHAR *lpsz) const;

    // Trim
    void Trim();
    void TrimLeft();
    void TrimRight();
    void TrimLeft(TCHAR chTarget);
    void TrimRight(TCHAR chTarget);
    void TrimLeft(const TCHAR *lpszTargets);
    void TrimRight(const TCHAR *lpszTargets);

    // Format
    int Format(const TCHAR *lpszFormat, ...);
    void AppendFormat(const TCHAR *lpszFormat, ...);

    // Buffer
    TCHAR *GetBuffer(int nMinBufLength);
    void ReleaseBuffer(int nNewLength = -1);

    // Access
    TCHAR GetAt(int nIndex) const;
    void SetAt(int nIndex, TCHAR ch);
    operator const TCHAR *() const;
    const TCHAR *GetString() const;
    void SetString(const TCHAR *pszSrc);
    void SetString(const TCHAR *pszSrc, int nLength);

    // State
    int GetLength() const;
    bool IsEmpty() const;
    void Empty();
    bool IsDirty() const;

    // File I/O
    bool SaveToFile(const TCHAR *lpszFileName) const;
    bool LoadFromFile(const TCHAR *lpszFileName);
};
```

## Member Descriptions
- **TString()**: Default constructor, creates an empty string.
- **TString(int nLen)**: Pre-allocates buffer for nLen characters.
- **TString(const TCHAR chData)**: Constructs from a single character.
- **TString(const TCHAR *lpszData)**: Constructs from a C-style string.
- **TString(const TString &strData)**: Copy constructor.
- **TString(TString &&other) noexcept**: Move constructor (C++11).
- **~TString()**: Destructor, releases memory.

### Assignment Operators
- **operator=**: Assign from another TString, move, character, or C-string.

### Comparison Operators
- **operator==, !=, <, <=, >, >=**: Lexicographic comparison with C-string.

### Concatenation
- **operator+**: Concatenate with C-string or TString.
- **operator+=**: Append C-string or TString.

### Substring
- **Mid, Left, Right**: Extract substrings.

### Insert/Delete
- **Insert**: Insert character or string at index.
- **Delete**: Delete substring at index.
- **Remove**: Remove all occurrences of a character.

### Find/Replace
- **Find, ReverseFind**: Find character or substring.
- **Replace**: Replace character or substring.
- **FindOneOf**: Find first occurrence of any character in set.

### Case
- **MakeLower, MakeUpper**: Convert to lower/upper case.
- **Compare, CompareNoCase**: Case-sensitive/insensitive compare.

### Trim
- **Trim, TrimLeft, TrimRight**: Remove whitespace or specific characters.

### Format
- **Format**: Format string (like sprintf).
- **AppendFormat**: Append formatted string.

### Buffer
- **GetBuffer, ReleaseBuffer**: Direct buffer access for advanced use.

### Access
- **GetAt, SetAt**: Get/set character at index.
- **operator const TCHAR***: Implicit conversion to C-string.
- **GetString**: Get C-string pointer.
- **SetString**: Set string content.

### State
- **GetLength**: Get string length.
- **IsEmpty**: Check if string is empty.
- **Empty**: Clear string.
- **IsDirty**: Check if buffer size matches string length.

### File I/O
- **SaveToFile**: Save string to file.
- **LoadFromFile**: Load string from file.

## Usage Example
```cpp
#include "TString.h"
TString str(_T("Hello"));
str += _T(" World");
str.MakeUpper();
printf("%s\n", (const char*)str); // On ANSI build
```

## Build/Test
- See `test/test.cpp` for a comprehensive test suite.
- On Windows:
  - Build ANSI: `cl /I.. /Fe:test_ansi.exe test.cpp`
  - Build Unicode: `cl /I.. /DUNICODE /Fe:test_unicode.exe test.cpp`
- On macOS/Linux:
  - Build: `g++ -Wall -I.. -o test_ansi test.cpp`
  - (Do not use `-DUNICODE` on non-Windows platforms)

## Portability Notes
- On Windows, `TCHAR`, `_T()`, and related macros are provided by `<tchar.h>`.
- On non-Windows, these are defined in `TString.h` for compatibility.
- Only use `-DUNICODE` on Windows. On other platforms, always use ANSI mode.
- All string literals should use `_T("...")` for portability.

## License
MIT License. See `LICENSE` file if present.

## Author
Gale (original author, 2007-2026)

## Changelog
- 2026-01-13: Improved cross-platform compatibility, code cleanup, and documentation.
- 2007-03-04: Initial version.
