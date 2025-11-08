#include "ImageProcessor.hpp"
#include <algorithm>

QImage ImageProcessor::scale(const QImage &source, int newWidth, int newHeight)
{
    QImage result(newWidth, newHeight, source.format());

    double xRatio = static_cast<double>(source.width()) / newWidth;
    double yRatio = static_cast<double>(source.height()) / newHeight;

    for (int y = 0; y < newHeight; ++y)
    {
        for (int x = 0; x < newWidth; ++x)
        {
            double srcX = x * xRatio;
            double srcY = y * yRatio;

            QRgb pixel = bilinearInterpolation(source, srcX, srcY);
            result.setPixel(x, y, pixel);
        }
    }

    return result;
}

QImage ImageProcessor::rotate(const QImage &source, double angle)
{
    double radians = angle * M_PI / 180.0;
    double cosAngle = std::cos(radians);
    double sinAngle = std::sin(radians);

    int width = source.width();
    int height = source.height();

    double centerX = width / 2.0;
    double centerY = height / 2.0;

    std::vector<double> xCoords, yCoords;
    for (int i = 0; i < 4; ++i)
    {
        double x = (i % 2 == 0) ? -width / 2.0 : width / 2.0;
        double y = (i < 2) ? -height / 2.0 : height / 2.0;
        double newX = x * cosAngle - y * sinAngle;
        double newY = x * sinAngle + y * cosAngle;
        xCoords.push_back(newX);
        yCoords.push_back(newY);
    }

    auto minMaxX = std::minmax_element(xCoords.begin(), xCoords.end());
    auto minMaxY = std::minmax_element(yCoords.begin(), yCoords.end());
    int newWidth = static_cast<int>(*minMaxX.second - *minMaxX.first);
    int newHeight = static_cast<int>(*minMaxY.second - *minMaxY.first);

    QImage result(newWidth, newHeight, source.format());
    result.fill(Qt::white);

    double newCenterX = newWidth / 2.0;
    double newCenterY = newHeight / 2.0;

    for (int y = 0; y < newHeight; ++y)
    {
        for (int x = 0; x < newWidth; ++x)
        {
            double srcX = (x - newCenterX) * cosAngle + (y - newCenterY) * sinAngle + centerX;
            double srcY = -(x - newCenterX) * sinAngle + (y - newCenterY) * cosAngle + centerY;

            if (srcX >= 0 && srcX < width && srcY >= 0 && srcY < height)
            {
                QRgb pixel = bilinearInterpolation(source, srcX, srcY);
                result.setPixel(x, y, pixel);
            }
        }
    }

    return result;
}

QImage ImageProcessor::convertToGrayscale(const QImage &source)
{
    QImage result(source.size(), QImage::Format_RGB32);

    for (int y = 0; y < source.height(); ++y)
    {
        for (int x = 0; x < source.width(); ++x)
        {
            QRgb pixel = source.pixel(x, y);
            int gray = qRed(pixel) * 0.299 + qGreen(pixel) * 0.587 + qBlue(pixel) * 0.114;
            result.setPixel(x, y, qRgb(gray, gray, gray));
        }
    }

    return result;
}

QImage ImageProcessor::gaussianBlur(const QImage &source, int kernelSize, double sigma)
{
    auto kernel = createGaussianKernel(kernelSize, sigma);
    int offset = kernelSize / 2;

    QImage result(source.size(), source.format());

    for (int y = 0; y < source.height(); ++y)
    {
        for (int x = 0; x < source.width(); ++x)
        {
            double r = 0, g = 0, b = 0;
            double weightSum = 0;

            for (int ky = -offset; ky <= offset; ++ky)
            {
                for (int kx = -offset; kx <= offset; ++kx)
                {
                    int px = std::clamp(x + kx, 0, source.width() - 1);
                    int py = std::clamp(y + ky, 0, source.height() - 1);

                    QRgb pixel = source.pixel(px, py);
                    double weight = kernel[ky + offset][kx + offset];

                    r += qRed(pixel) * weight;
                    g += qGreen(pixel) * weight;
                    b += qBlue(pixel) * weight;
                    weightSum += weight;
                }
            }

            r /= weightSum;
            g /= weightSum;
            b /= weightSum;

            result.setPixel(x, y, qRgb(clamp(r), clamp(g), clamp(b)));
        }
    }

    return result;
}

QImage ImageProcessor::contrastStretching(const QImage &source)
{
    int minBrightness = 255;
    int maxBrightness = 0;

    for (int y = 0; y < source.height(); ++y)
    {
        for (int x = 0; x < source.width(); ++x)
        {
            QRgb pixel = source.pixel(x, y);
            int brightness = qRed(pixel) * 0.299 + qGreen(pixel) * 0.587 + qBlue(pixel) * 0.114;
            minBrightness = std::min(minBrightness, brightness);
            maxBrightness = std::max(maxBrightness, brightness);
        }
    }

    if (minBrightness == maxBrightness)
    {
        return source;
    }

    QImage result(source.size(), source.format());
    double stretchFactor = 255.0 / (maxBrightness - minBrightness);

    for (int y = 0; y < source.height(); ++y)
    {
        for (int x = 0; x < source.width(); ++x)
        {
            QRgb pixel = source.pixel(x, y);

            int r = clamp((qRed(pixel) - minBrightness) * stretchFactor);
            int g = clamp((qGreen(pixel) - minBrightness) * stretchFactor);
            int b = clamp((qBlue(pixel) - minBrightness) * stretchFactor);

            result.setPixel(x, y, qRgb(r, g, b));
        }
    }

    return result;
}

QImage ImageProcessor::adjustRGB(const QImage &source, double rFactor, double gFactor, double bFactor)
{
    QImage result(source.size(), source.format());

    for (int y = 0; y < source.height(); ++y)
    {
        for (int x = 0; x < source.width(); ++x)
        {
            QRgb pixel = source.pixel(x, y);

            int r = clamp(qRed(pixel) * rFactor);
            int g = clamp(qGreen(pixel) * gFactor);
            int b = clamp(qBlue(pixel) * bFactor);

            result.setPixel(x, y, qRgb(r, g, b));
        }
    }

    return result;
}

std::vector<std::vector<double>> ImageProcessor::createGaussianKernel(int size, double sigma)
{
    std::vector<std::vector<double>> kernel(size, std::vector<double>(size));
    double sum = 0.0;
    int offset = size / 2;

    for (int y = -offset; y <= offset; ++y)
    {
        for (int x = -offset; x <= offset; ++x)
        {
            double value = std::exp(-(x * x + y * y) / (2 * sigma * sigma));
            kernel[y + offset][x + offset] = value;
            sum += value;
        }
    }

    for (int y = 0; y < size; ++y)
    {
        for (int x = 0; x < size; ++x)
        {
            kernel[y][x] /= sum;
        }
    }

    return kernel;
}

QRgb ImageProcessor::bilinearInterpolation(const QImage &image, double x, double y)
{
    int x1 = std::floor(x);
    int y1 = std::floor(y);
    int x2 = std::min(x1 + 1, image.width() - 1);
    int y2 = std::min(y1 + 1, image.height() - 1);

    double dx = x - x1;
    double dy = y - y1;

    QRgb p11 = image.pixel(x1, y1);
    QRgb p12 = image.pixel(x1, y2);
    QRgb p21 = image.pixel(x2, y1);
    QRgb p22 = image.pixel(x2, y2);

    double r = (1 - dx) * (1 - dy) * qRed(p11) + (1 - dx) * dy * qRed(p12) +
               dx * (1 - dy) * qRed(p21) + dx * dy * qRed(p22);

    double g = (1 - dx) * (1 - dy) * qGreen(p11) + (1 - dx) * dy * qGreen(p12) +
               dx * (1 - dy) * qGreen(p21) + dx * dy * qGreen(p22);

    double b = (1 - dx) * (1 - dy) * qBlue(p11) + (1 - dx) * dy * qBlue(p12) +
               dx * (1 - dy) * qBlue(p21) + dx * dy * qBlue(p22);

    return qRgb(clamp(r), clamp(g), clamp(b));
}

double ImageProcessor::clamp(double value, double min, double max)
{
    return std::max(min, std::min(value, max));
}