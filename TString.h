// TString.h
// Lightweight cross-platform string class using TCHAR abstraction, similar to MFC CString (2007-03-04, gale)
//
// Note: TCHAR is a Microsoft/Windows-specific type that represents either 'char' (ANSI) or 'wchar_t' (Unicode),
// depending on whether UNICODE is defined. This class provides a CString-like interface that works with both
// ANSI and Unicode builds on Windows, and emulates the same behavior on non-Windows platforms by defining
// TCHAR and related macros/types as needed. This allows code to be written once and compiled for either
// character encoding, supporting both Windows and non-Windows systems with minimal changes.
// version 1.0.1
// modified by gale 2026-01-13
#pragma once

#include <wchar.h>
#include <stdlib.h>
#include <assert.h>
#if defined(_WIN32)
#pragma warning(disable : 4996)
#include <stdarg.h>
#include <tchar.h>
#endif

#if !defined(_WIN32)
#ifdef UNICODE
typedef wchar_t TCHAR;
#define _T(x) L##x
#define _tcscpy wcscpy
#define _tcslen wcslen
#define _tcscat wcscat
#define _tcscmp wcscmp
#define _vsntprintf vswprintf
#define _tcsstr wcsstr
#define _tprintf wprintf
#define _tcschr wcschr
#else
typedef char TCHAR;
#define _T(x) x
#define _tcscpy strcpy
#define _tcslen strlen
#define _tcscat strcat
#define _tcscmp strcmp
#define _vsntprintf vsnprintf
#define _tcsstr strstr
#define _tprintf printf
#define _tcschr strchr
#endif
#endif

// Maximum formatted string length for Format
const int TSTRING_MAX_FORMAT_CHARS = 1024 * 1024;

// TCHAR string class with common operations (CString-like)
class TString
{
protected: // Buffer pointer and size (includes terminator)
    TCHAR *m_lpszStr;
    int m_nSize;

public: // Construction and destruction
    // Default constructor: empty string
    TString() : m_lpszStr(new TCHAR[1]), m_nSize(1)
    {
        m_lpszStr[0] = _T('\0');
    }

    // Reserve capacity for nLen characters
    TString(int nLen) : m_lpszStr(new TCHAR[nLen + 1]), m_nSize(nLen + 1)
    {
        memset(m_lpszStr, 0, m_nSize * sizeof(TCHAR));
    }

    // Construct from a single character
    TString(const TCHAR chData) : m_lpszStr(new TCHAR[2]), m_nSize(2)
    {
        m_lpszStr[0] = chData;
        m_lpszStr[1] = _T('\0');
    }

    // Construct from a C-style string
    TString(const TCHAR *lpszData)
    {
        if (!lpszData)
        {
            m_nSize = 1;
            m_lpszStr = new TCHAR[1];
            m_lpszStr[0] = _T('\0');
        }
        else
        {
            int len = (int)_tcslen(lpszData);
            m_nSize = len + 1;
            m_lpszStr = new TCHAR[m_nSize];
            _tcscpy(m_lpszStr, lpszData);
        }
    }

    // Copy constructor
    TString(const TString &strData) : m_lpszStr(new TCHAR[strData.m_nSize]), m_nSize(strData.m_nSize)
    {
        _tcscpy(m_lpszStr, strData.m_lpszStr);
    }

#if __cplusplus >= 201103L
    // Move constructor (C++11)
    TString(TString &&other) noexcept : m_lpszStr(other.m_lpszStr), m_nSize(other.m_nSize)
    {
        other.m_lpszStr = nullptr;
        other.m_nSize = 0;
    }
#endif

    // Destructor
    ~TString()
    {
        delete[] m_lpszStr;
    }

public: // Operator overloads
    // Assign from TString
    TString &operator=(const TString &strData)
    {
        if (this != &strData)
        {
            delete[] m_lpszStr;
            m_nSize = strData.m_nSize;
            m_lpszStr = new TCHAR[m_nSize];
            _tcscpy(m_lpszStr, strData.m_lpszStr);
        }
        return *this;
    }

#if __cplusplus >= 201103L
    // Move assignment (C++11)
    TString &operator=(TString &&other) noexcept
    {
        if (this != &other)
        {
            delete[] m_lpszStr;
            m_lpszStr = other.m_lpszStr;
            m_nSize = other.m_nSize;
            other.m_lpszStr = nullptr;
            other.m_nSize = 0;
        }
        return *this;
    }
#endif

    // Assign from character
    TString &operator=(const TCHAR chData)
    {
        delete[] m_lpszStr;
        m_nSize = 2;
        m_lpszStr = new TCHAR[2];
        m_lpszStr[0] = chData;
        m_lpszStr[1] = _T('\0');
        return *this;
    }

    // Assign from C-style string
    TString &operator=(const TCHAR *lpszData)
    {
        if (!lpszData)
        {
            Empty();
            return *this;
        }

        if (_tcscmp(m_lpszStr, lpszData) == 0)
            return *this;

        int len = _tcslen(lpszData);
        delete[] m_lpszStr;
        m_nSize = len + 1;
        m_lpszStr = new TCHAR[m_nSize];
        _tcscpy(m_lpszStr, lpszData);
        return *this;
    }

    // Equality with C-style string
    bool operator==(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) == 0;
    }

    // Inequality with C-style string
    bool operator!=(const TCHAR *lpszData) const
    {
        return !(*this == lpszData);
    }

    // Lexicographic compare (<)
    bool operator<(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) < 0;
    }

    // Lexicographic compare (<=)
    bool operator<=(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) <= 0;
    }

    // Lexicographic compare (>)
    bool operator>(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) > 0;
    }

    // Lexicographic compare (>=)
    bool operator>=(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) >= 0;
    }

    // Concatenate with C-style string
    TString operator+(const TCHAR *lpszData) const
    {
        if (!lpszData || *lpszData == _T('\0'))
            return *this;

        int len1 = GetLength();
        int len2 = _tcslen(lpszData);
        TString result(len1 + len2);
        _tcscpy(result.m_lpszStr, m_lpszStr);
        _tcscat(result.m_lpszStr, lpszData);
        return result;
    }

    // Concatenate with TString
    TString operator+(const TString &other) const
    {
        return *this + other.m_lpszStr;
    }

    // Concatenate (C-style string + TString)
    friend TString operator+(const TCHAR *lpszLeft, const TString &strRight)
    {
        if (!lpszLeft || *lpszLeft == _T('\0'))
            return strRight;

        int len1 = _tcslen(lpszLeft);
        int len2 = strRight.GetLength();
        TString result(len1 + len2);
        _tcscpy(result.m_lpszStr, lpszLeft);
        _tcscat(result.m_lpszStr, strRight.m_lpszStr);
        return result;
    }

    // Append C-style string
    void operator+=(const TCHAR *lpszData)
    {
        if (!lpszData || *lpszData == _T('\0'))
            return;

        int len1 = GetLength();
        int len2 = (int)_tcslen(lpszData);
        int newSize = len1 + len2 + 1;
        TCHAR *szNew = new TCHAR[newSize];
        _tcscpy(szNew, m_lpszStr);
        _tcscat(szNew, lpszData);
        delete[] m_lpszStr;
        m_lpszStr = szNew;
        m_nSize = newSize;
    }

    // Append TString
    void operator+=(const TString &other)
    {
        *this += other.m_lpszStr;
    }

public: // String operations (MFC CString compatible)
    // Extract substring (0-based)
    TString Mid(int nFirst, int nCount = -1) const
    {
        int len = GetLength();
        if (nFirst >= len)
            return TString();

        if (nCount == -1 || nFirst + nCount > len)
            nCount = len - nFirst;

        TCHAR *s = new TCHAR[nCount + 1];
        memcpy(s, m_lpszStr + nFirst, nCount * sizeof(TCHAR));
        s[nCount] = _T('\0');

        TString strTmp(s);
        delete[] s;
        return strTmp;
    }

    // Get leftmost nCount characters
    TString Left(int nCount) const
    {
        int len = GetLength();
        if (nCount > len)
            nCount = len;
        return Mid(0, nCount);
    }

    // Get rightmost nCount characters
    TString Right(int nCount) const
    {
        int len = GetLength();
        if (nCount > len)
            nCount = len;
        return Mid(len - nCount, nCount);
    }

    // Insert character or string (0-based)
    int Insert(int nIndex, TCHAR ch)
    {
        int len = GetLength();
        if (nIndex > len)
            return len;

        TCHAR *s = new TCHAR[len + 2];
        memcpy(s, m_lpszStr, nIndex * sizeof(TCHAR));
        s[nIndex] = ch;
        memcpy(s + nIndex + 1, m_lpszStr + nIndex, (len - nIndex + 1) * sizeof(TCHAR));

        delete[] m_lpszStr;
        m_lpszStr = s;
        m_nSize = len + 2;
        return GetLength();
    }

    // Insert - Insert C-style string at 0-based position
    int Insert(int nIndex, const TCHAR *pstr)
    {
        if (!pstr || *pstr == _T('\0'))
            return GetLength();

        int len = GetLength();
        if (nIndex > len)
            return len;

        int dataLen = (int)_tcslen(pstr);
        int newSize = len + dataLen + 1;
        TCHAR *s = new TCHAR[newSize];

        memcpy(s, m_lpszStr, nIndex * sizeof(TCHAR));
        memcpy(s + nIndex, pstr, dataLen * sizeof(TCHAR));
        memcpy(s + nIndex + dataLen, m_lpszStr + nIndex, (len - nIndex + 1) * sizeof(TCHAR));

        delete[] m_lpszStr;
        m_lpszStr = s;
        m_nSize = newSize;
        return GetLength();
    }

    // Delete substring at position
    int Delete(int nIndex, int nCount = 1)
    {
        int len = GetLength();
        if (nIndex >= len || nCount == 0)
            return len;

        if (nIndex + nCount > len)
            nCount = len - nIndex;

        memmove(m_lpszStr + nIndex,
                m_lpszStr + nIndex + nCount,
                (len - nIndex - nCount + 1) * sizeof(TCHAR));

        m_nSize -= nCount;
        return GetLength();
    }

    // Remove all occurrences of character
    int Remove(TCHAR chRemove)
    {
        int nCount = 0;
        TCHAR *pSrc = m_lpszStr;
        TCHAR *pDest = m_lpszStr;

        while (*pSrc)
        {
            if (*pSrc != chRemove)
                *pDest++ = *pSrc;
            else
                nCount++;
            pSrc++;
        }
        *pDest = _T('\0');
        m_nSize -= nCount;
        return nCount;
    }

public: // Subscript and casts
    // Implicit conversion to const TCHAR*
    operator const TCHAR *() const
    {
        return m_lpszStr;
    }

public: // Other functions
    // Format string
    int Format(const TCHAR *lpszFormat, ...)
    {
        if (!lpszFormat)
            return 0;

        va_list ap;
        int nLen;
        TCHAR *szTmp = NULL;

        for (int i = 1; i <= 1024; i++)
        {
            szTmp = new TCHAR[1024 * i + 1];
            va_start(ap, lpszFormat);
            nLen = _vsntprintf(szTmp, 1024 * i, lpszFormat, ap);
            va_end(ap);

            if ((int)nLen >= 0)
            {
                *this = szTmp;
                delete[] szTmp;
                return nLen;
            }
            delete[] szTmp;
        }
        return 0;
    }

    // Get string length
    int GetLength() const
    {
        return (int)_tcslen(m_lpszStr);
    }

    // Check if string is empty
    bool IsEmpty() const
    {
        return m_lpszStr[0] == _T('\0');
    }

    // Clear string
    void Empty()
    {
        delete[] m_lpszStr;
        m_nSize = 1;
        m_lpszStr = new TCHAR[1];
        m_lpszStr[0] = _T('\0');
    }

    // Find character (0-based)
    int Find(TCHAR ch, int nStart = 0) const
    {
        int len = GetLength();
        if (nStart >= len)
            return -1;

        const TCHAR *p = m_lpszStr + nStart;
        while (*p)
        {
            if (*p == ch)
                return static_cast<int>(p - m_lpszStr);
            p++;
        }
        return -1;
    }

    // Find substring (0-based)
    int Find(const TCHAR *lpszSub, int nStart = 0) const
    {
        if (!lpszSub || *lpszSub == _T('\0'))
            return -1;

        int len = GetLength();
        if (nStart >= len)
            return -1;

        const TCHAR *pos = _tcsstr(m_lpszStr + nStart, lpszSub);
        if (pos)
            return static_cast<int>(pos - m_lpszStr);
        return -1;
    }

    // Find character from end
    int ReverseFind(TCHAR ch) const
    {
        int len = GetLength();
        if (len == 0)
            return -1;
        for (int i = (int)len - 1; i >= 0; i--)
        {
            if (m_lpszStr[i] == ch)
                return i;
        }
        return -1;
    }

    // Replace all occurrences of character
    int Replace(TCHAR chOld, TCHAR chNew)
    {
        int nCount = 0;
        int len = GetLength();
        for (int i = 0; i < len; i++)
        {
            if (m_lpszStr[i] == chOld)
            {
                m_lpszStr[i] = chNew;
                nCount++;
            }
        }
        return nCount;
    }

    // Replace all occurrences of substring
    int Replace(const TCHAR *lpszOld, const TCHAR *lpszNew)
    {
        if (!lpszOld || !lpszNew)
            return 0;

        int oldLen = (int)_tcslen(lpszOld);
        int newLen = (int)_tcslen(lpszNew);

        if (oldLen == 0)
            return 0;

        // Count occurrences
        int nCount = 0;
        const TCHAR *pos = m_lpszStr;
        while ((pos = _tcsstr(pos, lpszOld)) != NULL)
        {
            nCount++;
            pos += oldLen;
        }

        if (nCount == 0)
            return 0;

        // Calculate new size
        int currentLen = (int)_tcslen(m_lpszStr);
        int sizeDiff = newLen - oldLen;
        int newSize = currentLen + nCount * sizeDiff + 1;

        if (newSize > TSTRING_MAX_FORMAT_CHARS)
            return 0;

        TCHAR *szNew = new TCHAR[newSize];
        if (NULL == szNew)
            return 0;

        TCHAR *dest = szNew;
        const TCHAR *src = m_lpszStr;

        while ((pos = _tcsstr(src, lpszOld)) != NULL)
        {
            int len = (int)(pos - src);
            memcpy(dest, src, len * sizeof(TCHAR));
            dest += len;
            memcpy(dest, lpszNew, newLen * sizeof(TCHAR));
            dest += newLen;
            src = pos + oldLen;
        }

        _tcscpy(dest, src);
        *this = szNew;
        delete[] szNew;

        return nCount;
    }

    // Check if stored size matches actual length
    bool IsDirty() const
    {
        return (int)_tcslen(m_lpszStr) != (m_nSize - 1);
    }

    // Convert to lowercase
    void MakeLower()
    {
#if defined(_WIN32)
        _tcslwr(m_lpszStr);
#else
#ifdef UNICODE
        wchar_t *p = m_lpszStr;
        while (*p)
        {
            *p = towlower(*p);
            ;
            p++;
        }
#else
        char *p = m_lpszStr;
        while (*p)
        {
            *p = tolower(static_cast<unsigned char>(*p));
            p++;
        }
#endif
#endif
    }

    // Convert to uppercase
    void MakeUpper()
    {
#if defined(_WIN32)
        _tcsupr(m_lpszStr);
#else
#ifdef UNICODE
        wchar_t *p = m_lpszStr;
        while (*p)
        {
            *p = towupper(*p);
            p++;
        }
#else
        char *p = m_lpszStr;
        while (*p)
        {
            *p = toupper(static_cast<unsigned char>(*p));
            p++;
        }
#endif
#endif
    }

    // Trim leading and trailing whitespace
    void Trim()
    {
        TrimLeft();
        TrimRight();
    }

    // Trim leading whitespace
    void TrimLeft()
    {
        if (IsEmpty())
            return;

        const TCHAR *p = m_lpszStr;
        while (*p && (*p == _T(' ') || *p == _T('\t') || *p == _T('\r') || *p == _T('\n')))
            p++;

        if (p > m_lpszStr)
        {
            int newLen = static_cast<int>(_tcslen(p));
            memmove(m_lpszStr, p, (newLen + 1) * sizeof(TCHAR));
            m_nSize = newLen + 1;
        }
    }

    // Trim trailing whitespace
    void TrimRight()
    {
        if (IsEmpty())
            return;

        int len = GetLength();
        TCHAR *p = m_lpszStr + len - 1;

        while (p >= m_lpszStr && (*p == _T(' ') || *p == _T('\t') || *p == _T('\r') || *p == _T('\n')))
            p--;

        if (p < m_lpszStr + len - 1)
        {
            *(p + 1) = _T('\0');
            m_nSize = (p - m_lpszStr) + 2;
        }
    }

    // Trim leading specific character
    void TrimLeft(TCHAR chTarget)
    {
        if (IsEmpty())
            return;

        const TCHAR *p = m_lpszStr;
        while (*p && *p == chTarget)
            p++;

        if (p > m_lpszStr)
        {
            int newLen = static_cast<int>(_tcslen(p));
            memmove(m_lpszStr, p, (newLen + 1) * sizeof(TCHAR));
            m_nSize = newLen + 1;
        }
    }

    // Trim trailing specific character
    void TrimRight(TCHAR chTarget)
    {
        if (IsEmpty())
            return;

        int len = GetLength();
        TCHAR *p = m_lpszStr + len - 1;

        while (p >= m_lpszStr && *p == chTarget)
            p--;

        if (p < m_lpszStr + len - 1)
        {
            *(p + 1) = _T('\0');
            m_nSize = (p - m_lpszStr) + 2;
        }
    }

    // Trim leading characters from set
    void TrimLeft(const TCHAR *lpszTargets)
    {
        if (!lpszTargets || IsEmpty())
            return;

        const TCHAR *p = m_lpszStr;
        while (*p && _tcschr(lpszTargets, *p))
            p++;

        if (p > m_lpszStr)
        {
            int newLen = static_cast<int>(_tcslen(p));
            memmove(m_lpszStr, p, (newLen + 1) * sizeof(TCHAR));
            m_nSize = newLen + 1;
        }
    }

    // Trim trailing characters from set
    void TrimRight(const TCHAR *lpszTargets)
    {
        if (!lpszTargets || IsEmpty())
            return;

        int len = GetLength();
        TCHAR *p = m_lpszStr + len - 1;

        while (p >= m_lpszStr && _tcschr(lpszTargets, *p))
            p--;

        if (p < m_lpszStr + len - 1)
        {
            *(p + 1) = _T('\0');
            m_nSize = (p - m_lpszStr) + 2;
        }
    }

    // Case-sensitive compare
    int Compare(const TCHAR *lpsz) const
    {
        if (!lpsz)
            return 1;
        return _tcscmp(m_lpszStr, lpsz);
    }

    // Case-insensitive compare
    int CompareNoCase(const TCHAR *lpsz) const
    {
        if (!lpsz)
            return 1;
#ifdef _WIN32
#ifdef UNICODE
        return _wcsicmp(m_lpszStr, lpsz);
#else
        return _stricmp(m_lpszStr, lpsz);
#endif
#else
#ifdef UNICODE
        return wcscasecmp(m_lpszStr, lpsz);
#else
        return strcasecmp(m_lpszStr, lpsz);
#endif
#endif
    }

    // Find first occurrence of any character from set
    int FindOneOf(const TCHAR *lpszCharSet) const
    {
        if (!lpszCharSet || IsEmpty())
            return -1;

        const TCHAR *p = m_lpszStr;
        while (*p)
        {
            if (_tcschr(lpszCharSet, *p))
                return (int)(p - m_lpszStr);
            p++;
        }
        return -1;
    }

    // Append formatted string
    void AppendFormat(const TCHAR *lpszFormat, ...)
    {
        if (!lpszFormat)
            return;

        va_list ap;
        TCHAR *szTmp = NULL;

        for (int i = 1; i <= 1024; i++)
        {
            szTmp = new TCHAR[1024 * i + 1];
            va_start(ap, lpszFormat);
            int nLen = _vsntprintf(szTmp, 1024 * i, lpszFormat, ap);
            va_end(ap);

            if (nLen >= 0)
            {
                *this += szTmp;
                delete[] szTmp;
                return;
            }
            delete[] szTmp;
        }
    }

    // Set string content
    void SetString(const TCHAR *pszSrc)
    {
        *this = pszSrc;
    }

    // Set string content with length
    void SetString(const TCHAR *pszSrc, int nLength)
    {
        if (!pszSrc)
        {
            Empty();
            return;
        }

        delete[] m_lpszStr;
        m_nSize = nLength + 1;
        m_lpszStr = new TCHAR[m_nSize];
        if (nLength > 0)
            memcpy(m_lpszStr, pszSrc, nLength * sizeof(TCHAR));
        m_lpszStr[nLength] = _T('\0');
    }

    // Get const string pointer
    const TCHAR *GetString() const
    {
        return m_lpszStr;
    }

    // Get/Release buffer
    TCHAR *GetBuffer(int nMinBufLength)
    {
        int nNewSize = nMinBufLength + 1;
        if (nNewSize > m_nSize)
        {
            delete[] m_lpszStr;
            m_nSize = nNewSize;
            m_lpszStr = new TCHAR[m_nSize];
            memset(m_lpszStr, 0, m_nSize * sizeof(TCHAR));
        }
        return m_lpszStr;
    }

    // Release buffer
    void ReleaseBuffer(int nNewLength = -1)
    {
        if (nNewLength < 0)
        {
            nNewLength = (int)_tcslen(m_lpszStr);
        }

        if (nNewLength + 1 < m_nSize)
        {
            m_lpszStr[nNewLength] = _T('\0');
            TCHAR *pTemp = new TCHAR[nNewLength + 1];
            _tcscpy(pTemp, m_lpszStr);
            delete[] m_lpszStr;
            m_lpszStr = pTemp;
            m_nSize = nNewLength + 1;
        }
    }

    // Get/Set character at index
    TCHAR GetAt(int nIndex) const
    {
        int len = GetLength();
        if (nIndex < 0)
            return _T('\0');
        if (nIndex >= len)
            nIndex = len > 0 ? len - 1 : 0;
        return m_lpszStr[nIndex];
    }

    // Set character at index
    void SetAt(int nIndex, TCHAR ch)
    {
        int len = GetLength();
        // Use assert to catch invalid indices during development
        assert(nIndex >= 0 && nIndex < len && "TString::SetAt: index out of range");
        m_lpszStr[nIndex] = ch;
    }

    // Save string to file
    bool SaveToFile(const TCHAR *lpszFileName) const
    {
        if (!lpszFileName)
            return false;
#ifdef _WIN32
        FILE *stream = _tfopen(lpszFileName, _T("wb"));
#else
#ifdef UNICODE
        size_t outSize = wcstombs(NULL, lpszFileName, 0);
        if (outSize == (size_t)-1)
            return false;
        char *utf8FileName = new char[outSize + 1];
        wcstombs(utf8FileName, lpszFileName, outSize + 1);
        FILE *stream = fopen(utf8FileName, "wb");
        delete[] utf8FileName;
#else
        FILE *stream = fopen(lpszFileName, "wb");
#endif
#endif
        if (!stream)
            return false;

        int len = GetLength();
        int count = (int)fwrite(m_lpszStr, sizeof(TCHAR), len, stream);
        fclose(stream);

        return count == len;
    }

    // Load string from file
    bool LoadFromFile(const TCHAR *lpszFileName)
    {
        if (!lpszFileName)
            return false;

        FILE *stream = NULL;
#ifdef _WIN32
        stream = _tfopen(lpszFileName, _T("rb"));
#else
#ifdef UNICODE
        size_t outSize = wcstombs(NULL, lpszFileName, 0);
        if (outSize == (size_t)-1)
            return false;
        char *utf8FileName = new char[outSize + 1];
        wcstombs(utf8FileName, lpszFileName, outSize + 1);
        stream = fopen(utf8FileName, "rb");
        delete[] utf8FileName;
#else
        stream = fopen(lpszFileName, "rb");
#endif
#endif
        if (!stream)
            return false;

        fseek(stream, 0, SEEK_END);
        long fileSize = ftell(stream);
        fseek(stream, 0, SEEK_SET);

        if (fileSize < 0)
        {
            fclose(stream);
            return false;
        }

        int nBytes = (int)fileSize;
        int nChars = nBytes / sizeof(TCHAR);

        delete[] m_lpszStr;
        m_nSize = nChars + 1;
        m_lpszStr = new TCHAR[m_nSize];

        int readCount = (int)fread(m_lpszStr, sizeof(TCHAR), nChars, stream);
        fclose(stream);

        if (readCount != nChars)
        {
            m_lpszStr[0] = _T('\0');
            m_nSize = 1;
            return false;
        }

        m_lpszStr[nChars] = _T('\0');
        return true;
    }
};