CXX ?= c++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
PREFIX ?= /usr/local
TARGET = allswap-memo-validator

all: $(TARGET)

$(TARGET): src/main.cpp
	$(CXX) $(CXXFLAGS) src/main.cpp -o $(TARGET)

test: $(TARGET)
	./$(TARGET) --test

install: $(TARGET)
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 0755 $(TARGET) $(DESTDIR)$(PREFIX)/bin/$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test install clean
