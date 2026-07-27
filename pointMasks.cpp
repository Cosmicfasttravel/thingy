#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <algorithm>

struct LED {
    cv::Point center;
    int radius = 10;
    bool on = false;

    std::string color{};
    int id = 0;

    cv::Mat cropped;
};

std::vector<LED> leds;
int selectedLED = -1;

void mouseCallback(int event, int x, int y, int flags, void *) {
    if (event == cv::EVENT_LBUTTONDOWN) {
        for (int i = 0; i < leds.size(); i++) {
            if (cv::norm(leds[i].center - cv::Point(x, y)) < leds[i].radius) {
                selectedLED = i;
                return;
            }
        }

        LED led;
        led.center = cv::Point(x, y);
        led.id = static_cast<int>(leds.size()) + 1;

        leds.push_back(led);

        selectedLED = static_cast<int>(leds.size()) - 1;
    }

    if (event == cv::EVENT_MOUSEWHEEL) {
        if (selectedLED == -1)
            return;

        int delta = cv::getMouseWheelDelta(flags);

        if (delta > 0)
            leds[selectedLED].radius += 5;
        else
            leds[selectedLED].radius -= 5;

        leds[selectedLED].radius =
                std::clamp(leds[selectedLED].radius, 2, 100);
    }

    if (event == cv::EVENT_RBUTTONDOWN) {
        for (int i = 0; i < leds.size(); i++) {
            if (cv::norm(leds[i].center - cv::Point(x, y)) < leds[i].radius) {
                leds.erase(leds.begin() + i);
                selectedLED = -1;
                break;
            }
        }
    }
}

int main() {
    cv::VideoCapture cap("../vid1.mp4");

    if (!cap.isOpened()) {
        std::cerr << "Failed" << std::endl;
        return -1;
    }

    cv::namedWindow("LED");

    cv::setMouseCallback(
        "LED",
        mouseCallback
    );

    cv::Scalar lowerRed(0, 150, 50);
    cv::Scalar upperRed(10, 255, 200);

    cv::Scalar lowerRed1(170, 150, 50);
    cv::Scalar upperRed1(179, 255, 200);

    cv::Scalar lowerRedOn(0, 0, 235);
    cv::Scalar upperRedOn(40, 120, 255);

    cv::Scalar lowerRedOn1(139, 0, 235);
    cv::Scalar upperRedOn1(179, 120, 255);

    cv::Scalar lowerGreenOff(40, 80, 50);
    cv::Scalar upperGreenOff(120, 255, 255);

    cv::Scalar lowerGreenOn(0, 0, 235);
    cv::Scalar upperGreenOn(120, 120, 255);

    cv::Mat frozenImg;
    if (!cap.read(frozenImg)) {
        return 0;
    }

    while (true) {
        cv::Mat img = frozenImg.clone();
        for (auto &led: leds) {
            cv::circle(
                img,
                led.center,
                led.radius,
                cv::Scalar(0, 0, 0),
                2
            );

            cv::putText(
                img,
                "LED " + std::to_string(led.id),
                led.center,
                cv::FONT_HERSHEY_SIMPLEX,
                0.7,
                cv::Scalar(255, 255, 255),
                2
            );
        }

        cv::imshow("LED", img);
        int key = cv::waitKey(1);
        if (key == 27) return 0;
        if (key == 13) break;
    }



    for (auto &led: leds) {
        if (led.id <= 5) led.color = "red";
        else led.color = "green";
    }

    cv::destroyAllWindows();


    int firstID = -1;
    while (true) {
        cv::Mat img;
        if (!cap.read(img)) {
            return 0;
        }

        cv::Mat hsv;
        cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);

        for (auto &[center, radius, on, color, id, cropped]: leds) {
            cv::Rect roi(center.x - radius, center.y - radius, radius * 2, radius * 2);
            cropped = hsv(roi);

            if (color == "red") {
                cv::Mat redMaskOff, redMaskOffTemp, redMaskOn, redMaskOnTemp;

                cv::inRange(cropped, lowerRed, upperRed, redMaskOff);
                cv::inRange(cropped, lowerRed1, upperRed1, redMaskOffTemp);

                cv::bitwise_or(redMaskOff, redMaskOffTemp, redMaskOff);

                cv::inRange(cropped, lowerRedOn, upperRedOn, redMaskOn);
                cv::inRange(cropped, lowerRedOn1, upperRedOn1, redMaskOnTemp);

                cv::bitwise_or(redMaskOn, redMaskOnTemp, redMaskOn);

                if (countNonZero(redMaskOn) > countNonZero(redMaskOff)) {
                    on = true;
                    if (firstID == -1) firstID = id;
                }
                else {
                    on = false;
                }
            } else if (color == "green") {
                cv::Mat greenMaskOff, greenMaskOn;

                cv::inRange(cropped, lowerGreenOff, upperGreenOff, greenMaskOff);
                cv::inRange(cropped, lowerGreenOn, upperGreenOn, greenMaskOn);

                if (countNonZero(greenMaskOn) > countNonZero(greenMaskOff)) {
                    on = true;
                    if (firstID == -1) firstID = id;
                }
                else {
                    on = false;
                }
            }

            if (color == "red" || color == "green") {
                cv::circle(
                    img,
                    center,
                    radius,
                    cv::Scalar(0, 0, 0),
                    2
                );

                cv::putText(
                    img,
                    "LED " + std::to_string(on),
                    center,
                    cv::FONT_HERSHEY_SIMPLEX,
                    0.7,
                    cv::Scalar(0, 0, 0),
                    2
                );
            }
        }

        cv::putText(
                    img,
                    "FIRST LED: " + std::to_string(firstID),
                    cv::Point(img.rows/2, img.cols/2),
                    cv::FONT_HERSHEY_SIMPLEX,
                    0.7,
                    cv::Scalar(0, 0, 0),
                    2
                );

        int counter = 0;
        for (auto &led: leds) {
            if (!led.on) counter++;
        }

        if (counter >= leds.size()) firstID = -1;

        cv::imshow("LED", img);

        int key = cv::waitKey(0);
        if (key == 27) break;
    }


    return 0;
}
