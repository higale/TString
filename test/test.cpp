// TString Test - Cross-platform (Windows/macOS/Linux)

#include <stdio.h>
#include <assert.h>
#include <string.h>
#if defined(_WIN32)
#include <io.h>
#include <fcntl.h>
#include <tchar.h>
#endif

#include "../TString.h"

#if defined(_WIN32) && defined(UNICODE)
#define TPRINTF wprintf
#define TSTR(x) L##x
#else
#define TPRINTF printf
#define TSTR(x) x
#endif

void TestConstructors()
{
    TPRINTF(TSTR("Testing Constructors...\n"));
    
    // Default constructor
    TString str1;
    assert(str1.GetLength() == 0);
    assert(str1.IsEmpty());
    
    // Constructor with size
    TString str2((int)100);
    assert(str2.GetLength() == 0);
    
    // Constructor from char
    TString str3(_T('A'));
    assert(str3.GetLength() == 1);
    assert(str3[(int)0] == _T('A'));
    
    // Constructor from C string
    TString str4(_T("Hello"));
    assert(str4.GetLength() == 5);
    assert(str4 == _T("Hello"));
    
    // Copy constructor
    TString str5(str4);
    assert(str5 == _T("Hello"));
    
    TPRINTF(TSTR("  OK All constructor tests passed\n"));
}

void TestAssignment()
{
    TPRINTF(TSTR("Testing Assignment...\n"));
    
    TString str;
    
    // Assign from C string
    str = _T("Hello");
    assert(str == _T("Hello"));
    
    // Assign from char
    str = _T('A');
    assert(str.GetLength() == 1);
    assert(str[0] == _T('A'));
    
    // Assign from TString
    TString str2 = _T("World");
    str = str2;
    assert(str == _T("World"));
    
    // Self assignment (test internally, suppress warning)
    #ifdef __clang__
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wself-assign-overloaded"
    #endif
    str = str;
    #ifdef __clang__
    #pragma clang diagnostic pop
    #endif
    assert(str == _T("World"));
    
    TPRINTF(TSTR("  OK All assignment tests passed\n"));
}

void TestComparison()
{
    TPRINTF(TSTR("Testing Comparison...\n"));
    
    TString str1(_T("Apple"));
    TString str2(_T("Banana"));
    TString str3(_T("Apple"));
    
    // Equality
    assert(str1 == _T("Apple"));
    assert(!(str1 == str2));
    
    // Inequality
    assert(str1 != _T("Banana"));
    assert(str1 != str2);
    
    // Less than
    assert(str1 < _T("Banana"));
    assert(str1 < str2);
    assert(!(str2 < str1));
    
    // Greater than
    assert(str2 > _T("Apple"));
    assert(str2 > str1);
    assert(!(str1 > str2));
    
    // Less than or equal
    assert(str1 <= _T("Apple"));
    assert(str1 <= _T("Banana"));
    assert(!(str2 <= str1));
    
    // Greater than or equal
    assert(str1 >= _T("Apple"));
    assert(str2 >= _T("Apple"));
    assert(!(str1 >= str2));
    
    TPRINTF(TSTR("  OK All comparison tests passed\n"));
}

void TestConcatenation()
{
    TPRINTF(TSTR("Testing Concatenation...\n"));
    
    TString str1(_T("Hello"));
    TString str2(_T(" World"));
    
    // operator+
    TString str3 = str1 + str2;
    assert(str3 == _T("Hello World"));
    
    // operator+ with C string
    TString str4 = str1 + _T(" C++");
    assert(str4 == _T("Hello C++"));
    
    // C string + TString
    TString str5 = _T("Welcome ") + str1;
    assert(str5 == _T("Welcome Hello"));
    
    // operator+=
    str1 += _T(" Everyone");
    assert(str1 == _T("Hello Everyone"));
    
    // operator+= with TString
    TString str6(_T("!"));
    str1 += str6;
    assert(str1 == _T("Hello Everyone!"));
    
    TPRINTF(TSTR("  OK All concatenation tests passed\n"));
}

void TestSubstring()
{
    TPRINTF(TSTR("Testing Substring Operations...\n"));
    
    TString str(_T("Hello World"));
    
    // Mid (0-based)
    TString sub1 = str.Mid(0, 5);
    assert(sub1 == _T("Hello"));
    
    TString sub2 = str.Mid(6, 5);
    assert(sub2 == _T("World"));
    
    // Mid with overflow
    TString sub3 = str.Mid(6, 100);
    assert(sub3 == _T("World"));
    
    // Left and Right
    TString sub4 = str.Left(5);
    assert(sub4 == _T("Hello"));
    
    TString sub5 = str.Right(5);
    assert(sub5 == _T("World"));
    
    TPRINTF(TSTR("  OK All substring tests passed\n"));
}

void TestInsertRemove()
{
    TPRINTF(TSTR("Testing Insert and Remove...\n"));
    
    // Insert (0-based, index first)
    TString str(_T("Hello World"));
    str.Insert(5, _T(" Beautiful"));
    assert(str == _T("Hello Beautiful World"));
    
    // Insert at end
    str = _T("Hello");
    str.Insert(5, _T(" World"));
    assert(str == _T("Hello World"));
    
    // Delete (0-based)
    str = _T("Hello Beautiful World");
    str.Delete(6, 10);
    assert(str == _T("Hello World"));
    
    // Delete from start
    str = _T("Hello World");
    str.Delete(0, 6);
    assert(str == _T("World"));
    
    TPRINTF(TSTR("  OK All insert/remove tests passed\n"));
}

void TestFindReplace()
{
    TPRINTF(TSTR("Testing Find and Replace...\n"));
    
    TString str(_T("apple banana apple cherry"));
    
    // Find (0-based, returns -1 if not found)
    int pos1 = str.Find(_T("banana"));
    assert(pos1 == 6);
    
    int pos2 = str.Find(_T("apple"));
    assert(pos2 == 0);
    
    int pos3 = str.Find(_T("apple"), 1);
    assert(pos3 == 13);
    
    int pos4 = str.Find(_T("grape"));
    assert(pos4 == -1);
    
    // Replace (returns number of replacements)
    int result = str.Replace(_T("apple"), _T("orange"));
    assert(result == 2);  // Should replace 2 occurrences
    assert(str == _T("orange banana orange cherry"));
    
    result = str.Replace(_T("grape"), _T("lemon"));
    assert(result == 0);  // No replacement
    
    TPRINTF(TSTR("  OK All find/replace tests passed\n"));
}

void TestCaseConversion()
{
    TPRINTF(TSTR("Testing Case Conversion...\n"));
    
    TString str1(_T("Hello World"));
    str1.MakeLower();
    assert(str1 == _T("hello world"));
    
    TString str2(_T("hello world"));
    str2.MakeUpper();
    assert(str2 == _T("HELLO WORLD"));
    
    TString str3(_T("MiXeD CaSe"));
    str3.MakeLower();
    assert(str3 == _T("mixed case"));
    str3.MakeUpper();
    assert(str3 == _T("MIXED CASE"));
    
    TPRINTF(TSTR("  OK All case conversion tests passed\n"));
}

void TestFormat()
{
    TPRINTF(TSTR("Testing Format...\n"));
    
    TString str;
    
    // Basic format
#ifdef UNICODE
    int len = str.Format(_T("Hello %ls"), _T("World"));
#else
    int len = str.Format(_T("Hello %s"), _T("World"));
#endif
    assert(len > 0);
    assert(str == _T("Hello World"));
    
    // Format with numbers
    str.Format(_T("Age: %d, Pi: %.2f"), 30, 3.14159);
    assert(str == _T("Age: 30, Pi: 3.14"));
    
    // Format with multiple args
#ifdef UNICODE
    str.Format(_T("%ls %d %ls"), _T("Test"), 123, _T("End"));
#else
    str.Format(_T("%s %d %s"), _T("Test"), 123, _T("End"));
#endif
    assert(str == _T("Test 123 End"));
    
    TPRINTF(TSTR("  OK All format tests passed\n"));
}

void TestArrayAccess()
{
    TPRINTF(TSTR("Testing Array Access...\n"));
    
    TString str(_T("Hello"));
    
    // Read access (0-based)
        assert(str.GetAt(0) == _T('H'));
        assert(str.GetAt(1) == _T('e'));
        assert(str.GetAt(4) == _T('o'));
    
    // Write access
        str.SetAt(0, _T('J'));
    assert(str == _T("Jello"));
    
    // Out of bounds (should clamp to last char)
        TCHAR last = str.GetAt(999);
    assert(last == _T('o'));
    
    TPRINTF(TSTR("  OK All array access tests passed\n"));
}

void TestTypeConversion()
{
    TPRINTF(TSTR("Testing Type Conversion...\n"));
    
    TString str(_T("Hello World"));
    
    // Implicit conversion to const TCHAR*
    const TCHAR* cstr1 = (const TCHAR*)str;
    assert(_tcscmp(cstr1, _T("Hello World")) == 0);
    
    // Explicit GetString()
    const TCHAR* cstr2 = str.GetString();
    assert(_tcscmp(cstr2, _T("Hello World")) == 0);
    
    TPRINTF(TSTR("  OK All type conversion tests passed\n"));
}

void TestBuffer()
{
    TPRINTF(TSTR("Testing Buffer Operations...\n"));
    
    TString str;
    
    // GetBuffer/ReleaseBuffer
    TCHAR* buffer = str.GetBuffer(100);
    _tcscpy(buffer, _T("Direct write"));
    _tcscat(buffer, _T(" to buffer"));
    str.ReleaseBuffer();
    
    assert(str == _T("Direct write to buffer"));
    
    TPRINTF(TSTR("  OK All buffer tests passed\n"));
}

void TestFileOperations()
{
    TPRINTF(TSTR("Testing File Operations...\n"));
    
    const TCHAR* testFile = _T("test_output.txt");
    
    // Save to file
    TString str1(_T("Hello World from TString!"));
    bool saved = str1.SaveToFile(testFile);
    assert(saved);
    
    // Load from file
    TString str2;
    bool loaded = str2.LoadFromFile(testFile);
    assert(loaded);
    assert(str2 == _T("Hello World from TString!"));
    
    // Clean up
    #ifdef UNICODE
    char utf8File[1024];
    wcstombs(utf8File, testFile, sizeof(utf8File) - 1);
    utf8File[sizeof(utf8File) - 1] = '\0';
    remove(utf8File);
    #else
    remove(testFile);
    #endif
    
    TPRINTF(TSTR("  OK All file operation tests passed\n"));
}

void TestMiscellaneous()
{
    TPRINTF(TSTR("Testing Miscellaneous...\n"));
    
    TString str(_T("Hello"));
    
    // GetLength
    assert(str.GetLength() == 5);
    
    // IsEmpty
    assert(!str.IsEmpty());
    str.Empty();
    assert(str.IsEmpty());
    assert(str.GetLength() == 0);
    
    // IsDirty
    str = _T("Test");
    assert(!str.IsDirty());
    
    TPRINTF(TSTR("  OK All miscellaneous tests passed\n"));
}

void TestTrimFunctions()
{
    TPRINTF(TSTR("Testing Trim Functions...\n"));
    
    // Trim whitespace
    TString str1(_T("  Hello World  "));
    str1.Trim();
    assert(str1 == _T("Hello World"));
    
    // TrimLeft
    TString str2(_T("   Hello"));
    str2.TrimLeft();
    assert(str2 == _T("Hello"));
    
    // TrimRight
    TString str3(_T("Hello   "));
    str3.TrimRight();
    assert(str3 == _T("Hello"));
    
    // TrimLeft with specific character
    TString str4(_T("***Hello"));
    str4.TrimLeft(_T('*'));
    assert(str4 == _T("Hello"));
    
    // TrimRight with specific character
    TString str5(_T("Hello###"));
    str5.TrimRight(_T('#'));
    assert(str5 == _T("Hello"));
    
    // TrimLeft with character set
    TString str6(_T("###***Hello"));
    str6.TrimLeft(_T("#*"));
    assert(str6 == _T("Hello"));
    
    // TrimRight with character set
    TString str7(_T("Hello###***"));
    str7.TrimRight(_T("#*"));
    assert(str7 == _T("Hello"));
    
    TPRINTF(TSTR("  OK All trim tests passed\n"));
}

void TestCompareFunctions()
{
    TPRINTF(TSTR("Testing Compare Functions...\n"));
    
    TString str1(_T("Hello"));
    TString str2(_T("World"));
    TString str3(_T("hello"));
    
    // Case-sensitive comparison
    assert(str1.Compare(_T("Hello")) == 0);
    assert(str1.Compare(_T("World")) < 0);
    assert(str2.Compare(_T("Hello")) > 0);
    
    // Case-insensitive comparison
    assert(str1.CompareNoCase(_T("hello")) == 0);
    assert(str1.CompareNoCase(_T("HELLO")) == 0);
    assert(str1.CompareNoCase(_T("World")) < 0);
    
    TPRINTF(TSTR("  OK All compare function tests passed\n"));
}

void TestFindFunctions()
{
    TPRINTF(TSTR("Testing Advanced Find Functions...\n"));
    
    TString str(_T("Hello World"));
    
    // ReverseFind
    int pos1 = str.ReverseFind(_T('o'));
    assert(pos1 == 7);  // Last 'o' in "World"
    
    int pos2 = str.ReverseFind(_T('l'));
    assert(pos2 == 9);  // Last 'l' in "World"
    
    int pos3 = str.ReverseFind(_T('x'));
    assert(pos3 == -1);  // Not found
    
    // FindOneOf
    int pos4 = str.FindOneOf(_T("aeiou"));
    assert(pos4 == 1);  // 'e' at position 1
    
    int pos5 = str.FindOneOf(_T("xyz"));
    assert(pos5 == -1);  // Not found
    
    int pos6 = str.FindOneOf(_T("W"));
    assert(pos6 == 6);  // 'W' at position 6
    
    TPRINTF(TSTR("  OK All advanced find tests passed\n"));
}

void TestCharacterAccess()
{   
    TPRINTF(TSTR("Testing GetAt/SetAt...\n"));
    
    TString str(_T("Hello"));
    
    // GetAt
    assert(str.GetAt(0) == _T('H'));
    assert(str.GetAt(1) == _T('e'));
    assert(str.GetAt(4) == _T('o'));
    
    // GetAt out of bounds: negative returns '\0', positive clamps to last char
    assert(str.GetAt(-1) == _T('\0'));
    assert(str.GetAt(10) == _T('o'));  // Clamps to last char
   
    // SetAt
    str.SetAt(0, _T('J'));
    assert(str == _T("Jello"));
    
    str.SetAt(4, _T('y'));
    assert(str == _T("Jelly"));

    TPRINTF(TSTR("  OK All GetAt/SetAt tests passed\n"));
}

void TestAppendFormat()
{
    TPRINTF(TSTR("Testing AppendFormat...\n"));
    
    TString str(_T("Hello"));

    // Append formatted string
#ifdef UNICODE
    str.AppendFormat(_T(" %ls"), _T("World"));
#else
    str.AppendFormat(_T(" %s"), _T("World"));
#endif
    assert(str == _T("Hello World"));
    
    // Append with numbers
    str.AppendFormat(_T(" %d"), 123);
    assert(str == _T("Hello World 123"));
    
    // Append with float
    str.AppendFormat(_T(" %.2f"), 3.14);
    assert(str == _T("Hello World 123 3.14"));
    
    TPRINTF(TSTR("  OK All AppendFormat tests passed\n"));
}

void TestSetString()
{
    TPRINTF(TSTR("Testing SetString...\n"));
    
    TString str;
    
    // SetString with C string
    str.SetString(_T("Hello World"));
    assert(str == _T("Hello World"));
    
    // SetString with length
    str.SetString(_T("Hello World"), 5);
    assert(str == _T("Hello"));
    assert(str.GetLength() == 5);
    
    // SetString with NULL
    str.SetString(NULL);
    assert(str.IsEmpty());
    
    TPRINTF(TSTR("  OK All SetString tests passed\n"));
}

void TestEdgeCases()
{
    TPRINTF(TSTR("Testing Edge Cases...\n"));
    
    // Empty string operations
    TString empty;
    assert(empty.IsEmpty());
    assert(empty.GetLength() == 0);
    empty += _T("");
    assert(empty.IsEmpty());
    
    // NULL pointer handling
    TString str1((const TCHAR*)NULL);
    assert(str1.IsEmpty());
    
    str1 = (const TCHAR*)NULL;
    assert(str1.IsEmpty());
    
    // Single character
    TString single(_T('X'));
    assert(single.GetLength() == 1);
    assert(single == _T("X"));
    
    // Very long string
    TString longStr((int)1000);
    TCHAR* buf = longStr.GetBuffer(1000);
    for (int i = 0; i < 999; i++) {
        buf[i] = _T('A');
    }
    buf[999] = _T('\0');
    longStr.ReleaseBuffer();
    assert(longStr.GetLength() == 999);
    
    TPRINTF(TSTR("  OK All edge case tests passed\n"));
}

int main()
{
#if defined(_WIN32) && defined(UNICODE)
    _setmode(_fileno(stdout), _O_U16TEXT);
#endif
    TPRINTF(TSTR("========================================\n"));
    TPRINTF(TSTR("TString Test Suite - Cross-Platform\n"));
    TPRINTF(TSTR("========================================\n\n"));
    
    TestConstructors();
    TestAssignment();
    TestComparison();
    TestConcatenation();
    TestSubstring();
    TestInsertRemove();
    TestFindReplace();
    TestCaseConversion();
    TestFormat();
    TestArrayAccess();
    TestTypeConversion();
    TestBuffer();
    TestFileOperations();
    TestMiscellaneous();
    TestTrimFunctions();
    TestCompareFunctions();
    TestFindFunctions();
    TestCharacterAccess();
    TestAppendFormat();
    TestSetString();
    TestEdgeCases();
    
    TPRINTF(TSTR("\n========================================\n"));
    TPRINTF(TSTR("All Tests Passed! OK\n"));
    TPRINTF(TSTR("========================================\n"));
    
    return 0;
}
