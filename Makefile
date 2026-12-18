CXX = g++
svg.exe: main.cpp svg.hpp input.hpp
	$(CXX) -std=c++17 -Wall -Wextra main.cpp -o svg.exe
