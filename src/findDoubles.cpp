// Video -> Frames -> verkleinern -> Graustufen -> Hasherzeugen -> Hash vergleichen -> ähnliche Frames löschen

/*
cmake -S . -B build
cmake --build build --config Release --target findDoubles
# Windows: ./build/Release/findDoubles.exe
# Linux:   ./build/findDoubles

*/
#include <string>
#include <cstdlib>


std::string command =
    "ffmpeg -i C:\\Users\\hendr\\Desktop\\fastframe\\src\\123t.mp4 C:\\Users\\hendr\\Desktop\\fastframe\\src\\frames\\frame_%06d.bmp"; // ffmpeg -i input.mp4 path/path/output_%06d.bmp
    /*"ffmpeg -i video.mp4 \
    -f rawvideo \
    -pix_fmt gray \
    -";*/

void extractFrames(const std::string &videoPath, const std::string &outputPattern)
{
    std::string command = "ffmpeg -i " + videoPath + " " + outputPattern;
    std::system(command.c_str());

}
int main(){
    std::system(command.c_str());
}