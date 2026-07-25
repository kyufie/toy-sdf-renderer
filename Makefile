OBJECTS := main.o \
	helper.o \
	shaders/blocky_world.o \
	shaders/warped_box.o \
	shaders/icosahedron.o

CXXFLAGS := -lncurses -std=c++20 -O3

render: $(OBJECTS)
	$(CXX) -o $@ $^ $(CXXFLAGS)

clean:
	rm $(OBJECTS) render

.PHONY: clean
