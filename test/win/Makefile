# Makefile for TString Test (Windows - nmake)

CXX = cl
CXXFLAGS_BASE = /W3 /EHsc /I..
CXXFLAGS_UNICODE = $(CXXFLAGS_BASE) /DUNICODE /D_UNICODE
TARGET_ANSI = test_ansi.exe
TARGET_UNICODE = test_unicode.exe
SOURCE = ..\test.cpp

all: $(TARGET_ANSI) $(TARGET_UNICODE)

$(TARGET_ANSI): $(SOURCE)
	$(CXX) $(CXXFLAGS_BASE) /Fe$(TARGET_ANSI) $(SOURCE)

$(TARGET_UNICODE): $(SOURCE)
	$(CXX) $(CXXFLAGS_UNICODE) /Fe$(TARGET_UNICODE) $(SOURCE)

clean:
	del /Q $(TARGET_ANSI) $(TARGET_UNICODE) test_output.txt *.obj 2>NUL

run: all
	@echo Running ANSI mode test...
	$(TARGET_ANSI)
	@echo.
	@echo Running Unicode mode test...
	$(TARGET_UNICODE)

run-ansi: $(TARGET_ANSI)
	$(TARGET_ANSI)

run-unicode: $(TARGET_UNICODE)
	$(TARGET_UNICODE)
