#include <opencv2/opencv.hpp>
#include <iostream>
#include <stdio.h>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    cv::VideoCapture cap(0);

    cv::Mat frame, gray;
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 384);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 384);

    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

        int mRow = 50;
        int mCol = 175;

        cv::resize(gray, gray, cv::Size(mCol, mRow));
        cv::resize(frame, frame, cv::Size(mCol, mRow));
        vector<std::string> asciiFrame;

        string ascii_chars = "   ...---===+++***###%%%@@@DFAW";

        for (int i = 0; i < gray.rows; i++) {
            string rowStr;
            for (int j = 0; j < gray.cols; j++) {
                int pixel = (int)gray.at<uchar>(i, j);
                cv::Vec3b Cpixel = frame.at<cv::Vec3b>(i, j);
                char ch = '3';
                

                if (i > 0 && i < gray.rows - 1 && j > 0 && j < gray.cols - 1) {
                    int pixelLeft = (int)gray.at<uchar>(i, j - 1);
                    int pixelRight = (int)gray.at<uchar>(i, j + 1);
                    int pixelTop = (int)gray.at<uchar>(i - 1, j);
                    int pixelDown = (int)gray.at<uchar>(i + 1, j);
                    int pixelTopRight = (int)gray.at<uchar>(i - 1, j + 1);
                    int pixelTopLeft = (int)gray.at<uchar>(i - 1, j - 1);
                    int pixelDownRight = (int)gray.at<uchar>(i + 1, j + 1);
                    int pixelDownLeft = (int)gray.at<uchar>(i + 1, j - 1);

                    int diffH = abs(pixelRight - pixelLeft);
                    int diffV = abs(pixelDown - pixelTop);

                    int diffTR_DL = abs(pixelTopRight - pixelDownLeft);
                    int diffTL_DR = abs(pixelTopLeft - pixelDownRight);

                    int value = 40;

                    if (diffH > value && diffV < value && diffTR_DL < value && diffTL_DR < value)
                        ch = '-';
                    else if (diffV > value && diffH < value && diffTR_DL < value && diffTL_DR < value)
                        ch = '|';
                    else if (diffTR_DL > value && diffH < value && diffV < value)
                        ch = '\\';
                    else if (diffTL_DR > value && diffH < value && diffV < value)
                        ch = '/';
                    else
                        ch = ascii_chars[pixel * ascii_chars.size() / 256];
                }
                else
                {
                    ch = ascii_chars[pixel * ascii_chars.size() / 256];
                }


                //cout << setw(3) << pixel << " ";
                //BGR
                int blue = (int)Cpixel[0];
                int green = (int)Cpixel[1];
                int red = (int)Cpixel[2];

                string color = "\033[38;2;" + to_string(red) + ";" + to_string(green) + ";" + to_string(blue) + "m";

                string px = color + ch + "\033[0m";

                rowStr += px;
                               
            }


            asciiFrame.push_back(rowStr);
        }
        string frameStr;
        frameStr.reserve(gray.rows * (gray.cols * 20));
        for (const auto& row : asciiFrame) {
            frameStr += row + '\n';
        }

        
        std::cout << "\033[H";
        std::cout << frameStr << flush;
    }

    cap.release();
    return 0;
}



