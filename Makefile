CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g
TARGET = proj4

SRCS = proj4.cpp Game.cpp Ship.cpp Planet.cpp Item.cpp \
       Armor.cpp Engine.cpp Weapon.cpp Gas.cpp Mining.cpp Enemy.cpp
HEADERS = $(wildcard *.h)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) proj4_items.txt proj4_planets.txt

clean:
	rm -f $(TARGET)
