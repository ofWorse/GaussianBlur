#include "gaussianblur.h"

GaussianBlur::GaussianBlur(void)
{
}

GaussianBlur::GaussianBlur(const cv::Mat &inputImage)
    : inputImage(inputImage)
{
}

GaussianBlur::GaussianBlur(const cv::Mat &inputImage, const int &size, const float &sigma)
    : inputImage(inputImage)
    , size(size)
    , sigma(sigma)
{
}

cv::Mat GaussianBlur::blurImage(cv::Mat &outputImage)
{
    if(inputImage.empty())
    {
        qDebug() << "Given input image is empty";
        return cv::Mat();
    }

    int w = inputImage.cols;
    int h = inputImage.rows;
    std::vector<std::vector<float>> kernel = generateGaussianKernel();
    int halfSize = size / 2;

    outputImage = cv::Mat::zeros(inputImage.size(), inputImage.type());

    for(int y = 0; y < h; ++y)
    {
        for(int x = 0; x < w; ++x)
        {
            float r = 0, g = 0, b = 0;

            for(int j = -halfSize; j <= halfSize; ++j)
            {
                for(int i = -halfSize; i <= halfSize; ++i)
                {
                    int xIndex = fmin(fmax(x + i, 0), w - 1);
                    int yIndex = fmin(fmax(y + j, 0), h - 1);
                    float weight = kernel[j + halfSize][i + halfSize];

                    cv::Vec3b pixel = inputImage.at<cv::Vec3b>(yIndex, xIndex);

                    r += pixel[2] * weight;
                    g += pixel[1] * weight;
                    b += pixel[0] * weight;
                }
            }

            outputImage.at<cv::Vec3b>(y, x)[0] = static_cast<uint8_t>(b);
            outputImage.at<cv::Vec3b>(y, x)[1] = static_cast<uint8_t>(g);
            outputImage.at<cv::Vec3b>(y, x)[2] = static_cast<uint8_t>(r);
        }
    }

    return outputImage;
}

bool GaussianBlur::setKernelSize(const int &size)
{
    if(size % 2 == 0)
    {
        qDebug() << "Given size is must be odd";
        return false;
    }

    this->size = size;
    return true;
}

bool GaussianBlur::setSigma(const float &sigma)
{
    if(sigma < 0.0f)
    {
        qDebug() << "Given sigma must be more or equal 0.0f";
        return false;
    }

    this->sigma = sigma;
    return true;
}

bool GaussianBlur::setInputImage(const cv::Mat &inputImage)
{
    if(inputImage.empty())
    {
        qDebug() << "Given inputImage is empty";
        return false;
    }

    this->inputImage = inputImage;
    return true;
}

std::vector<std::vector<float>> GaussianBlur::generateGaussianKernel(void) const
{
    std::vector<std::vector<float>> kernel(size, std::vector<float>(size));
    float sum = 0.0f;
    int halfSize = size / 2;

    for(int x = -halfSize; x <= halfSize; ++x)
    {
        for(int y = -halfSize; y <= halfSize; ++y)
        {
            float gaussVal = exp(-(x*x + y*y) / (2*sigma*sigma));
            kernel[x + halfSize][y + halfSize] = gaussVal;
            sum += gaussVal;
        }
    }

    for(int i = 0; i < size; ++i)
    {
        for(int j = 0; j < size; ++j)
        {
            kernel[i][j] /= sum;
        }
    }

    return kernel;
}









