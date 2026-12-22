CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall

metro_exp: main.o GrafoMetro.o
	$(CXX) $(CXXFLAGS) main.o GrafoMetro.o -o metro_exp

main.o: src/main.cpp src/GrafoMetro.h
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o main.o

GrafoMetro.o: src/GrafoMetro.cpp src/GrafoMetro.h
	$(CXX) $(CXXFLAGS) -c src/GrafoMetro.cpp -o GrafoMetro.o

clean:
	rm -f *.o metro_exp
