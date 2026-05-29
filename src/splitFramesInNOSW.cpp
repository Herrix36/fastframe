

// Programm, dass die Länge eines gegebenen mp4-Videos ermittelt.
// Die Einzelnen Frames von 0 - 1/8tel des Videos werden in den Ordner Norden extrahiert
// Die Frames 1/8tel - 3 / 8tel des Videos werden in den Ordner Osten extrahiert
// Die Frames 3/8tel - 5/8tel des Videos werden in den Ordner Süden extrahiert
// Die Frames 5/8tel - 7/8tel Ordner Westen extrahieren
// Frames von 7/8tel bis Ende des Videos werden wieder in den Ordner Norden eingefügt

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

int main()
{
    std::string videoPath = "5-oben.mp4"; // Pfad zum Video
    cv::VideoCapture cap(videoPath);

    if (!cap.isOpened())
    {
        std::cerr << "Fehler beim Öffnen des Videos!" << std::endl;
        return -1;
    }

    int totalFrames = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));
    std::cout << "Gesamtanzahl der Frames: " << totalFrames << std::endl;

    int frameNordenEnd = totalFrames / 8;
    int frameOstenEnd = totalFrames * 3 / 8;
    int frameSuedenEnd = totalFrames * 5 / 8;
    int frameWestenEnd = totalFrames * 7 / 8;

    std::filesystem::create_directory("Norden");
    std::filesystem::create_directory("Osten");
    std::filesystem::create_directory("Sueden");
    std::filesystem::create_directory("Westen");

    cv::Mat frame, lastSavedFrame;
    double similarityThreshold = 0.05; // Schwellenwert: 0.05 = sehr ähnlich, 0.2 = moderat ähnlich
    int savedFrameCount = 0;

    for (int i = 0; i < totalFrames; ++i)
    {
        cap >> frame;
        if (frame.empty())
            break;

        // Erstes Frame immer speichern
        bool shouldSave = lastSavedFrame.empty();

        // Weitere Frames nur speichern, wenn sie sich genug unterscheiden
        if (!lastSavedFrame.empty())
        {
            double similarity = compareFrames(lastSavedFrame, frame);
            shouldSave = similarity > similarityThreshold;

            if (i % 100 == 0)
            {
                std::cout << "Frame " << i << " - Ähnlichkeit: " << similarity << " - Speichern: " << (shouldSave ? "JA" : "NEIN") << std::endl;
            }
        }

        if (shouldSave)
        {
            std::string folder;
            if (i < frameNordenEnd)
                folder = "Norden";
            else if (i < frameOstenEnd)
                folder = "Osten";
            else if (i < frameSuedenEnd)
                folder = "Sueden";
            else if (i < frameWestenEnd)
                folder = "Westen";
            else
                folder = "Norden";

            std::string framePath = folder + "/frame_" + std::to_string(savedFrameCount) + ".png";
            cv::imwrite(framePath, frame);
            lastSavedFrame = frame.clone();
            savedFrameCount++;
        }
    }

    cap.release();
    std::cout << "Frames wurden extrahiert und in die entsprechenden Ordner gespeichert." << std::endl;
    std::cout << "Gespeicherte Frames (nach Filterung): " << savedFrameCount << " von " << totalFrames << std::endl;
    std::cout << "Ähnliche Frames übersprungen: " << (totalFrames - savedFrameCount) << std::endl;

    return 0;
}
