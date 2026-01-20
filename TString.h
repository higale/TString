/**
 * @file TString.h
 * @brief Lightweight cross-platform string class using TCHAR abstraction, similar to MFC CString
 * @author gale
 * @date 2007-03-04
 * @version 1.0.2
 * @date 2026-01-20 (modified)
 *
 * @note TCHAR is a Microsoft/Windows-specific type that represents either 'char' (ANSI) or 'wchar_t' (Unicode),
 * depending on whether UNICODE is defined. This class provides a CString-like interface that works with both
 * ANSI and Unicode builds on Windows, and emulates the same behavior on non-Windows platforms by defining
 * TCHAR and related macros/types as needed. This allows code to be written once and compiled for either
 * character encoding, supporting both Windows and non-Windows systems with minimal changes.
 */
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

/** Maximum formatted string length for Format */
const int TSTRING_MAX_FORMAT_CHARS = 1024 * 1024;

/** TCHAR string class with common operations (CString-like) */
class TString
{
protected: // Buffer pointer and size (includes terminator)
    TCHAR *m_lpszStr;
    int m_nSize;

public: // Construction and destruction
    /**
     * Default constructor: empty string
     * Creates an empty string with just a null terminator
     */
    TString() : m_lpszStr(new TCHAR[1]), m_nSize(1)
    {
        m_lpszStr[0] = _T('\0');
    }

    /**
     * Reserve capacity for nLen characters
     * @param nLen The number of characters to reserve (excluding null terminator)
     */
    TString(int nLen) : m_lpszStr(new TCHAR[nLen + 1]), m_nSize(nLen + 1)
    {
        memset(m_lpszStr, 0, m_nSize * sizeof(TCHAR));
    }

    /**
     * Construct from a single character
     * @param chData The character to initialize the string with
     */
    TString(const TCHAR chData) : m_lpszStr(new TCHAR[2]), m_nSize(2)
    {
        m_lpszStr[0] = chData;
        m_lpszStr[1] = _T('\0');
    }

    /**
     * Construct from a C-style string
     * @param lpszData Null-terminated string to copy (NULL will create empty string)
     */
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

    /**
     * Copy constructor
     * @param strData The TString object to copy from
     */
    TString(const TString &strData) : m_lpszStr(new TCHAR[strData.m_nSize]), m_nSize(strData.m_nSize)
    {
        _tcscpy(m_lpszStr, strData.m_lpszStr);
    }

#if __cplusplus >= 201103L
    /**
     * Move constructor (C++11)
     * @param other The TString object to move from (will be left in empty state)
     */
    TString(TString &&other) noexcept : m_lpszStr(other.m_lpszStr), m_nSize(other.m_nSize)
    {
        other.m_lpszStr = nullptr;
        other.m_nSize = 0;
    }
#endif

    /**
     * Destructor
     * Frees the internal string buffer
     */
    ~TString()
    {
        delete[] m_lpszStr;
    }

public: // Operator overloads
    /**
     * Assign from TString
     * @param strData The TString object to assign from
     * @return Reference to this object
     */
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
    /**
     * Move assignment (C++11)
     * @param other The TString object to move from (will be left in empty state)
     * @return Reference to this object
     */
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

    /**
     * Assign from character
     * @param chData The character to assign
     * @return Reference to this object
     */
    TString &operator=(const TCHAR chData)
    {
        delete[] m_lpszStr;
        m_nSize = 2;
        m_lpszStr = new TCHAR[2];
        m_lpszStr[0] = chData;
        m_lpszStr[1] = _T('\0');
        return *this;
    }

    /**
     * Assign from C-style string
     * @param lpszData Null-terminated string to assign (NULL will clear the string)
     * @return Reference to this object
     */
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

    /**
     * Equality with C-style string
     * @param lpszData String to compare with
     * @return true if strings are equal, false otherwise
     */
    bool operator==(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) == 0;
    }

    /**
     * Inequality with C-style string
     * @param lpszData String to compare with
     * @return true if strings are not equal, false otherwise
     */
    bool operator!=(const TCHAR *lpszData) const
    {
        return !(*this == lpszData);
    }

    /**
     * Lexicographic compare (<)
     * @param lpszData String to compare with
     * @return true if this string is lexicographically less than lpszData
     */
    bool operator<(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) < 0;
    }

    /**
     * Lexicographic compare (<=)
     * @param lpszData String to compare with
     * @return true if this string is lexicographically less than or equal to lpszData
     */
    bool operator<=(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) <= 0;
    }

    /**
     * Lexicographic compare (>)
     * @param lpszData String to compare with
     * @return true if this string is lexicographically greater than lpszData
     */
    bool operator>(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) > 0;
    }

    /**
     * Lexicographic compare (>=)
     * @param lpszData String to compare with
     * @return true if this string is lexicographically greater than or equal to lpszData
     */
    bool operator>=(const TCHAR *lpszData) const
    {
        if (!lpszData)
            return false;
        return _tcscmp(m_lpszStr, lpszData) >= 0;
    }

    /**
     * Concatenate with C-style string
     * @param lpszData String to append
     * @return New TString containing concatenated result
     */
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

    /**
     * Concatenate with TString
     * @param other TString to append
     * @return New TString containing concatenated result
     */
    TString operator+(const TString &other) const
    {
        return *this + other.m_lpszStr;
    }

    /**
     * Concatenate (C-style string + TString)
     * @param lpszLeft Left operand (C-style string)
     * @param strRight Right operand (TString)
     * @return New TString containing concatenated result
     */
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

    /**
     * Append C-style string
     * @param lpszData String to append (NULL or empty string will be ignored)
     */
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

    /**
     * Append TString
     * @param other TString to append
     */
    void operator+=(const TString &other)
    {
        *this += other.m_lpszStr;
    }

public: // String operations (MFC CString compatible)
    /**
     * Extract substring (0-based)
     * @param nFirst Starting position (0-based)
     * @param nCount Number of characters to extract (-1 means to end of string)
     * @return New TString containing the substring
     */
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

    /**
     * Get leftmost nCount characters
     * @param nCount Number of characters to extract from the left
     * @return New TString containing leftmost characters
     */
    TString Left(int nCount) const
    {
        int len = GetLength();
        if (nCount > len)
            nCount = len;
        return Mid(0, nCount);
    }

    /**
     * Get rightmost nCount characters
     * @param nCount Number of characters to extract from the right
     * @return New TString containing rightmost characters
     */
    TString Right(int nCount) const
    {
        int len = GetLength();
        if (nCount > len)
            nCount = len;
        return Mid(len - nCount, nCount);
    }

    /**
     * Insert character or string (0-based)
     * @param nIndex Position to insert at (0-based)
     * @param ch Character to insert
     * @return New length of the string
     */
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

    /**
     * Insert - Insert C-style string at 0-based position
     * @param nIndex Position to insert at (0-based)
     * @param pstr String to insert (NULL or empty will be ignored)
     * @return New length of the string
     */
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

    /**
     * Delete substring at position
     * @param nIndex Starting position (0-based)
     * @param nCount Number of characters to delete (default 1)
     * @return New length of the string
     */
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

    /**
     * Remove all occurrences of character
     * @param chRemove Character to remove
     * @return Number of characters removed
     */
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
    /**
     * Implicit conversion to const TCHAR*
     * @return Const pointer to internal string buffer
     */
    operator const TCHAR *() const
    {
        return m_lpszStr;
    }

public: // Other functions
    /**
     * Format string
     * @param lpszFormat Format string (printf-style)
     * @param ... Variable arguments matching the format string
     * @return Length of the formatted string, 0 if formatting failed
     */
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

    /**
     * Get string length
     * @return Number of characters in the string (excluding null terminator)
     */
    int GetLength() const
    {
        return (int)_tcslen(m_lpszStr);
    }

    /**
     * Check if string is empty
     * @return true if string is empty, false otherwise
     */
    bool IsEmpty() const
    {
        return m_lpszStr[0] == _T('\0');
    }

    /**
     * Clear string
     * Resets the string to empty state
     */
    void Empty()
    {
        delete[] m_lpszStr;
        m_nSize = 1;
        m_lpszStr = new TCHAR[1];
        m_lpszStr[0] = _T('\0');
    }

    /**
     * Find character (0-based)
     * @param ch Character to find
     * @param nStart Starting position for search (default 0)
     * @return 0-based position of first occurrence, -1 if not found
     */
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

    /**
     * Find substring (0-based)
     * @param lpszSub Substring to find
     * @param nStart Starting position for search (default 0)
     * @return 0-based position of first occurrence, -1 if not found
     */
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

    /**
     * Find character from end
     * @param ch Character to find
     * @return 0-based position of last occurrence, -1 if not found
     */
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

    /**
     * Replace all occurrences of character
     * @param chOld Character to replace
     * @param chNew Replacement character
     * @return Number of replacements made
     */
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

    /**
     * Replace all occurrences of substring
     * @param lpszOld Substring to replace
     * @param lpszNew Replacement substring
     * @return Number of replacements made, 0 if failed or not found
     */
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

    /**
     * Check if stored size matches actual length
     * @return true if internal size doesn't match string length, false otherwise
     */
    bool IsDirty() const
    {
        return (int)_tcslen(m_lpszStr) != (m_nSize - 1);
    }

    /**
     * Convert to lowercase
     * Converts all uppercase characters to lowercase in-place
     */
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

    /**
     * Convert to uppercase
     * Converts all lowercase characters to uppercase in-place
     */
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

    /**
     * Trim leading and trailing whitespace
     * Removes spaces, tabs, carriage returns, and newlines from both ends
     */
    void Trim()
    {
        TrimLeft();
        TrimRight();
    }

    /**
     * Trim leading whitespace
     * Removes spaces, tabs, carriage returns, and newlines from the left
     */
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

    /**
     * Trim trailing whitespace
     * Removes spaces, tabs, carriage returns, and newlines from the right
     */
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

    /**
     * Trim leading specific character
     * @param chTarget Character to remove from the left
     */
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

    /**
     * Trim trailing specific character
     * @param chTarget Character to remove from the right
     */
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

    /**
     * Trim leading characters from set
     * @param lpszTargets String containing all characters to remove from the left
     */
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

    /**
     * Trim trailing characters from set
     * @param lpszTargets String containing all characters to remove from the right
     */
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

    /**
     * Case-sensitive compare
     * @param lpsz String to compare with
     * @return 0 if equal, <0 if this < lpsz, >0 if this > lpsz
     */
    int Compare(const TCHAR *lpsz) const
    {
        if (!lpsz)
            return 1;
        return _tcscmp(m_lpszStr, lpsz);
    }

    /**
     * Case-insensitive compare
     * @param lpsz String to compare with
     * @return 0 if equal (ignoring case), <0 if this < lpsz, >0 if this > lpsz
     */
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

    /**
     * Find first occurrence of any character from set
     * @param lpszCharSet String containing characters to search for
     * @return 0-based position of first match, -1 if not found
     */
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

    /**
     * Append formatted string
     * @param lpszFormat Format string (printf-style)
     * @param ... Variable arguments matching the format string
     */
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

    /**
     * Set string content
     * @param pszSrc Source string to copy
     */
    void SetString(const TCHAR *pszSrc)
    {
        *this = pszSrc;
    }

    /**
     * Set string content with length
     * @param pszSrc Source string to copy
     * @param nLength Number of characters to copy from source
     */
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

    /**
     * Get const string pointer
     * @return Const pointer to internal string buffer
     */
    const TCHAR *GetString() const
    {
        return m_lpszStr;
    }

    /**
     * Get/Release buffer
     * @param nMinBufLength Minimum buffer length required (excluding null terminator)
     * @return Pointer to internal buffer (must call ReleaseBuffer after modification)
     */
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

    /**
     * Release buffer
     * @param nNewLength New length of the string (-1 to calculate automatically)
     */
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

    /**
     * Get character at index
     * @param nIndex 0-based index of character to retrieve (must be valid)
     * @return Character at position
     */
    TCHAR GetAt(int nIndex) const
    {
        assert(nIndex >= 0 && nIndex < GetLength() && "TString::GetAt: index out of range");
        return m_lpszStr[nIndex];
    }

    /**
     * Set character at index
     * @param nIndex 0-based index of character to set (must be valid)
     * @param ch Character to set at position
     */
    void SetAt(int nIndex, TCHAR ch)
    {
        assert(nIndex >= 0 && nIndex < GetLength() && "TString::SetAt: index out of range");
        m_lpszStr[nIndex] = ch;
    }

    /**
     * Save string to file
     * @param lpszFileName File path to save to
     * @return true if successful, false otherwise
     */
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

    /**
     * Load string from file
     * @param lpszFileName File path to load from
     * @return true if successful, false otherwise
     */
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