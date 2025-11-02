#ifndef GAUSSIANBLUR_H
#define GAUSSIANBLUR_H

#define _USE_MATH_DEFINES

#include <iostream>
#include <vector>
#include <cmath>

#include <QDebug>

#include <opencv2/opencv.hpp>


class GaussianBlur
{
private:
    cv::Mat inputImage;
    int size = 5;
    float sigma = 1.0f;

public:
    explicit GaussianBlur(void);
    explicit GaussianBlur(const cv::Mat& inputImage);
    explicit GaussianBlur(const cv::Mat& inputImage, const int& size, const float& sigma);

    cv::Mat blurImage(cv::Mat& outputImage);

    bool setKernelSize(const int& size);
    bool setSigma(const float& sigma);
    bool setInputImage(const cv::Mat& inputImage);

private:
    std::vector<std::vector<float>> generateGaussianKernel(void) const;
};

#endif // GAUSSIANBLUR_H
