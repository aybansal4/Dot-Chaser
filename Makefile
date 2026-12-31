output: main.cpp
	g++ main.cpp -L/opt/homebrew/lib -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -o output -I/opt/homebrew/include

clean:
	rm output
