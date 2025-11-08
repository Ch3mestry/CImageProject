#ifndef IMAGEPROCESSOR_HPP
#define IMAGEPROCESSOR_HPP

#include <QImage>
#include <vector>
#include <cmath>

class ImageProcessor
{
public:
    static QImage scale(const QImage &source, int newWidth, int newHeight);
    static QImage rotate(const QImage &source, double angle);

    static QImage convertToGrayscale(const QImage &source);
    static QImage gaussianBlur(const QImage &source, int kernelSize = 5, double sigma = 1.0);
    static QImage contrastStretching(const QImage &source);
    static QImage adjustRGB(const QImage &source, double rFactor, double gFactor, double bFactor);

private:
    static std::vector<std::vector<double>> createGaussianKernel(int size, double sigma);
    static QRgb bilinearInterpolation(const QImage &image, double x, double y);
    static double clamp(double value, double min = 0.0, double max = 255.0);
};

#endif