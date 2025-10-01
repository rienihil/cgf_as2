CXX = g++
CXXFLAGS = -Wall -std=c++11
LIBS = -lGL -lGLU -lglut

all: interaction cube

interaction: interaction.cpp
	$(CXX) $(CXXFLAGS) interaction.cpp -o interaction $(LIBS)

cube: cube.cpp
	$(CXX) $(CXXFLAGS) cube.cpp -o cube $(LIBS)

clean:
	rm -f interaction cube
