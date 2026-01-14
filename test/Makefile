# Makefile for TString Test (macOS ANSI and Unicode modes)

CXX = g++
CXXFLAGS_BASE = -Wall -I..
CXXFLAGS_UNICODE = $(CXXFLAGS_BASE) -DUNICODE
TARGET_ANSI = test_ansi
TARGET_UNICODE = test_unicode
SOURCE = test.cpp

all: $(TARGET_ANSI) $(TARGET_UNICODE)

$(TARGET_ANSI): $(SOURCE)
	$(CXX) $(CXXFLAGS_BASE) -o $(TARGET_ANSI) $(SOURCE)

$(TARGET_UNICODE): $(SOURCE)
	$(CXX) $(CXXFLAGS_UNICODE) -o $(TARGET_UNICODE) $(SOURCE)

clean:
	rm -f $(TARGET_ANSI) $(TARGET_UNICODE) test_output.txt

run: all
	@echo "Running ANSI mode test..."
	./$(TARGET_ANSI)
	@echo ""
	@echo "Running Unicode mode test..."
	./$(TARGET_UNICODE)

run-ansi: $(TARGET_ANSI)
	./$(TARGET_ANSI)

run-unicode: $(TARGET_UNICODE)
	./$(TARGET_UNICODE)

.PHONY: all clean run run-ansi run-unicode
