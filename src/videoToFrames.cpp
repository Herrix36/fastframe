/************************************
 * Quickstart: # videoToFrames.cpp
        g++ -o videoToFrames.exe videoToFrames.cpp `pkg-config --cflags --libs opencv4`

 * Programm zum Extrahieren von Frames aus einem Video
 * Schwellwert für die Ähnlichkeit der Frames kann angepasst werden - Zeile 65 "double similarityThreshold = 0.7;" (0.7 = deutlicher Unterschied muss vorliegen, um Frame zu speichern)
 * 
 * Videoname in Zeile 46 anpassen, im gleichen Ordner ausführen
 * Name der Frames kann in Zeile 90 angepasst werden
 ****************************/

// Benötigte Bibliotheken: OpenCV
// Ubuntu: sudo apt-get install libopencv-dev

#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <filesystem>

// Funktion zum Vergleich von Bildern mittels Histogramm
double compareFrames(const cv::Mat &frame1, const cv::Mat &frame2)
{
    // Graustufen-Konvertierung
    cv::Mat gray1, gray2;
    cv::cvtColor(frame1, gray1, cv::COLOR_BGR2GRAY);
    cv::cvtColor(frame2, gray2, cv::COLOR_BGR2GRAY);

    // Histogramme berechnen
    cv::Mat hist1, hist2;
    int histSize = 256;
    float range[] = {0, 256};
    const float *histRange = range;

    cv::calcHist(&gray1, 1, 0, cv::Mat(), hist1, 1, &histSize, &histRange);
    cv::calcHist(&gray2, 1, 0, cv::Mat(), hist2, 1, &histSize, &histRange);

    // Histogramme normalisieren
    cv::normalize(hist1, hist1, 1, 0, cv::NORM_L2);
    cv::normalize(hist2, hist2, 1, 0, cv::NORM_L2);

    // Bhattacharyya-Distanz berechnen (0 = identisch, 1 = völlig verschieden)
    return cv::compareHist(hist1, hist2, cv::HISTCMP_BHATTACHARYYA);
}

// Schärfemessung über Varianz des Laplacian (höher = schärfer)
double estimateBlur(const cv::Mat &frame)
{
    cv::Mat gray, laplacian;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::Laplacian(gray, laplacian, CV_64F);

    cv::Scalar mean, stdDev;
    cv::meanStdDev(laplacian, mean, stdDev);
    return stdDev[0] * stdDev[0];
}

int main()
{
    std::string videoPath = "6.mp4";    // Hier den Namen des Videos anpassen, im gleichen Ordner ausführen
    cv::VideoCapture cap(videoPath);

    if (!cap.isOpened())
    {
        std::cerr << "Fehler beim Oeffnen des Videos!" << std::endl;
        return -1;
    }

    // Ordnername = Dateiname ohne Endung
    std::filesystem::path p(videoPath);
    std::string fileName = p.stem().string();
    if (fileName.empty())
        fileName = "frames";

    std::filesystem::create_directories(fileName);

    int totalFrames = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));
    std::cout << "Gesamtanzahl der Frames: " << totalFrames << std::endl;

    cv::Mat frame, lastSavedFrame;
    double similarityThreshold = 0.07; // Schwellwert für die Ähnlichkeit der Frames (0.7 = deutlicher Unterschied muss vorliegen, um Frame zu speichern)
    double blurThreshold = 0.0;     // Schwellwert für Schärfe (kleiner = unschärfer)
    bool diagnosticsEnabled = true;   // Für Kalibrierung aktivieren/deaktivieren
    int savedFrameCount = 0;
    int skippedBlurryCount = 0;

    for (int i = 0; i < totalFrames; ++i)
    {
        cap >> frame;
        if (frame.empty())
            break;

        // Frames drehen falls Nötig
        //cv::rotate(frame, frame, cv::ROTATE_180);

        double blurScore = estimateBlur(frame);
        bool isNotBlurry = blurScore > blurThreshold;
        bool shouldSave = lastSavedFrame.empty() && isNotBlurry;

        double similarity = 0.0;

        if (!lastSavedFrame.empty())
        {
            similarity = compareFrames(lastSavedFrame, frame);
            shouldSave = (similarity > similarityThreshold) && isNotBlurry;
        }

        if (!isNotBlurry)
        {
            skippedBlurryCount++;
        }

        if (diagnosticsEnabled)
        {
            std::cout << "Frame " << i
                      << " | blur=" << blurScore
                      << " | passBlur=" << (isNotBlurry ? "ja" : "nein")
                      << " | similarity=" << similarity
                      << " | save=" << (shouldSave ? "ja" : "nein")
                      << std::endl;
        }

        if (shouldSave)
        {
            std::string framePath = fileName + "/frame_" + std::to_string(savedFrameCount) + ".png"; // Frame-Name anpassen
            cv::imwrite(framePath, frame);
            lastSavedFrame = frame.clone();
            savedFrameCount++;
        }
    }

    cap.release();
    std::cout << "Gespeicherte Frames: " << savedFrameCount << " von " << totalFrames << std::endl;
    std::cout << "Unscharf verworfene Frames: " << skippedBlurryCount << std::endl;
    return 0;
}


/*
 cd /c/Users/hendr/Desktop/FramerVortragKI
    g++ -o videoToFrames.exe videoToFrames.cpp `pkg-config --cflags --libs opencv4`
    ./videoToFrames.exe
*/