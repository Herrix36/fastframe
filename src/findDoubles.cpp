// Video -> Frames -> verkleinern -> Graustufen -> Hasherzeugen -> Hash vergleichen -> ähnliche Frames löschen

/*
cmake -S . -B build
cmake --build build --config Release --target findDoubles
# Windows: ./build/Release/findDoubles.exe
# Linux:   ./build/findDoubles

*/
#include <string>
#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <cstdint>

// Framegröße festlegen
constexpr int FRAME_WIDTH = 64;
constexpr int FRAME_HEIGHT = 64;
constexpr int FRAME_SIZE = FRAME_WIDTH * FRAME_HEIGHT; // 4096 Pixel
// Frame
uint8_t referenceFrame[FRAME_SIZE];
uint8_t currentFrame[FRAME_SIZE];
uint8_t savedFrame[FRAME_SIZE];  





void printFrameBytes(const uint8_t *frame, size_t frameSize, size_t frameIndex)
{
    std::cout << "\n===== FRAME " << frameIndex << " START (" << frameSize << " bytes) =====\n";

    // Hex dump in fixed rows to make byte sequence and frame boundaries readable.
    constexpr size_t BYTES_PER_ROW = 32;
    for (size_t i = 0; i < frameSize; ++i) {
        if (i % BYTES_PER_ROW == 0) {
            std::cout << std::setw(4) << std::setfill('0') << std::dec << i << ": ";
        }

        std::cout << std::hex << std::setw(2) << std::setfill('0')
                  << static_cast<unsigned int>(frame[i]) << ' ';

        if ((i + 1) % BYTES_PER_ROW == 0 || (i + 1) == frameSize) {
            std::cout << '\n';
        }
    }

    std::cout << std::dec;
    std::cout << "===== FRAME " << frameIndex << " END =====\n";
}

// Read Frames fast enough to handle ffmpeg Bytestream output
void readFrames()
{
    FILE* pipe = _popen(
    "ffmpeg -i \"C:\\Users\\hendr\\Desktop\\fastframe\\src\\123t.mp4\" -vf scale=64:64 -pix_fmt gray -f rawvideo -",
    "rb");
    if (!pipe) {
        std::cerr << "Konnte ffmpeg-Pipe nicht oeffnen." << std::endl;
        return;
    }

    
    size_t frameIndex = 0;
    // Filestream
    while (true) { 
        size_t read = fread(currentFrame, 1, FRAME_SIZE, pipe); 
            if (read != FRAME_SIZE) 
                break; 

        ++frameIndex;
        // Handle Frames .......

        // Debugging
        printFrameBytes(currentFrame, read, frameIndex);
    }






    _pclose(pipe);
    std::cout << "\nFertig. Gelesene Frames: " << frameIndex << std::endl;

}





int main(){
    //std::system(command.c_str());
    readFrames();
    return 0;
}