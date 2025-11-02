#include <QCoreApplication>
#include <gaussianblur.h>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    cv::Mat inputImage = cv::imread("\\path\\to\\image.jpg");
    cv::Mat outputImage;

    GaussianBlur* gb = new GaussianBlur(inputImage);
    gb->setKernelSize(11);
    gb->setSigma(55);
    gb->blurImage(outputImage);

    cv::imshow("Original image", inputImage);
    cv::imshow("Blurred image", outputImage);

    cv::waitKey(0);

    delete gb;


    return EXIT_SUCCESS;
}
