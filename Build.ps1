function BuildOpenGL {
    param(
        [string]$MainFile = "main.cpp"
    )
    
    $Initializers = Get-ChildItem -Path "src\Initializers" -Filter *.cpp -Recurse |
                    ForEach-Object { $_.FullName }

    g++ -std=c++20 main.cpp $Initializers glad.c -Iinclude -lglfw3 -lopengl32 -lgdi32 -luser32 -o Main.exe
    
    .\Main.exe
}

function BuildOpenGLAndProfile {
    param(
        [string]$MainFile = "main.cpp"
    )
    
    $Initializers = Get-ChildItem -Path "src\Initializers" -Filter *.cpp -Recurse |
                    ForEach-Object { $_.FullName }

    g++ -std=c++20 -pg main.cpp $Initializers glad.c -Iinclude -lglfw3 -lopengl32 -lgdi32 -luser32 -o Main.exe
    
    .\Main.exe  # runs first, generates gmon.out on exit
    
    gprof Main.exe gmon.out > profile.txt  # then analyze it
}