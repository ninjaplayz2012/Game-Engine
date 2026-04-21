function build_opengl {
	MAIN_FILE="${1:-main.cpp}";
	INITIALIZERS=$(find src/Initializers -name '*.cpp');
	SOURCE_FILES="$MAIN_FILE $INITIALIZERS glad.c";
	
	g++ -std=c++20 $SOURCE_FILES -Iinclude -lglfw3 -lopengl32 -lgdi32 -luser32 -o Main.exe
	
	if [ $? -eq 0 ]; then
		./Main.exe;
	else
		echo "Build failed";
	fi
}

build_opengl