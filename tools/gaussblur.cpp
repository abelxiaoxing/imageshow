#include "gaussblur.h"
#include <math.h>
#include <stdexcept>  // 异常处理
#include <string>     // 字符串处理

/*
 * 算法参考:
 * http://www.ruanyifeng.com/blog/2012/11/gaussian_blur.html
 */

GaussBlur::GaussBlur(int r, double s):Radius(r),Sigma(s)
{
    GetMatrix();
}
GaussBlur::~GaussBlur()
{
    // 智能指针自动管理内存，无需手动delete
}
//用于计算权重
double GaussBlur::GaussFormula(double x)
{
    // 一维高斯公式
    //1/(σ√(2PI))*exp((-x^2)/2σ^2)
    const double sigmaSquared = Sigma * Sigma;
    const double coefficient = 1.0 / (Sigma * sqrt(2.0 * M_PI));
    const double exponent = -(x * x) / (2.0 * sigmaSquared);
    return coefficient * exp(exponent);
}
//返回像素位置，避免数组下标越界
int GaussBlur::GetIndex(int x, int length)
{
    // 镜像边界处理（高斯模糊的最佳边界处理方式）
    if (x < 0) {
        // 负坐标镜像到正坐标
        return -x - 1;
    }
    else if (x >= length) {
        // 超出边界的坐标镜像回内部
        return 2 * length - x - 1;
    }
    return x;
}

void GaussBlur::GetMatrix()
{
    // 参数验证
    if (Radius < 0 || Sigma <= 0.0) {
        throw std::invalid_argument("Invalid GaussBlur parameters: Radius must be >= 0 and Sigma must be > 0");
    }

    // 矩阵大小
    this->matrixSize = (2 * Radius + 1);
    this->halfMatrixSize = matrixSize / 2;

    // 大小验证
    if (matrixSize > 1000) {  // 防止过大的矩阵
        throw std::out_of_range("Matrix size too large: " + std::to_string(matrixSize));
    }

    int x = -halfMatrixSize;

    // 使用智能指针分配内存
    try {
        gs_matrix = std::make_unique<float[]>(matrixSize);
    } catch (const std::bad_alloc& e) {
        throw std::runtime_error("Failed to allocate memory for Gauss matrix: " + std::string(e.what()));
    }

    // 存放sum
    float sum = 0.0f;

    // 对每一个点计算权重
    for (int i = 0; i < matrixSize; ++i) {
        gs_matrix[i] = static_cast<float>(GaussFormula(x++));
        sum += gs_matrix[i];
    }

    // 验证sum不为零，避免除零错误
    if (sum <= 0.0f) {
        throw std::runtime_error("Invalid Gauss matrix: sum of weights is zero");
    }

    // 除以sum得到最后的矩阵（归一化）
    for (int i = 0; i < matrixSize; ++i) {
        gs_matrix[i] /= sum;
    }
}

//程序入口 - 使用分离卷积优化的高斯模糊
QImage GaussBlur::StartGauss(const QImage& oldImage)
{
    // 转换为32位格式以获得更好的性能
    QImage source = oldImage.convertToFormat(QImage::Format_ARGB32);
    QImage tempImage(source.size(), QImage::Format_ARGB32);
    QImage finalImage(source.size(), QImage::Format_ARGB32);

    int width = source.width();
    int height = source.height();

    // 第一步：X方向卷积
    for (int y = 0; y < height; ++y)
    {
        const QRgb* sourceLine = reinterpret_cast<const QRgb*>(source.scanLine(y));
        QRgb* tempLine = reinterpret_cast<QRgb*>(tempImage.scanLine(y));

        for (int x = 0; x < width; ++x)
        {
            float sumRed = 0.0f, sumGreen = 0.0f, sumBlue = 0.0f, sumAlpha = 0.0f;

            for (int k = -halfMatrixSize; k <= halfMatrixSize; ++k)
            {
                int pixelX = GetIndex(x + k, width);
                QRgb pixel = sourceLine[pixelX];
                float weight = gs_matrix[unsigned(k + halfMatrixSize)];

                sumRed += qRed(pixel) * weight;
                sumGreen += qGreen(pixel) * weight;
                sumBlue += qBlue(pixel) * weight;
                sumAlpha += qAlpha(pixel) * weight;
            }

            tempLine[x] = qRgba(
                static_cast<int>(qBound(0.0f, sumRed, 255.0f)),
                static_cast<int>(qBound(0.0f, sumGreen, 255.0f)),
                static_cast<int>(qBound(0.0f, sumBlue, 255.0f)),
                static_cast<int>(qBound(0.0f, sumAlpha, 255.0f))
            );
        }
    }

    // 第二步：Y方向卷积（使用第一步的结果）
    for (int y = 0; y < height; ++y)
    {
        QRgb* finalLine = reinterpret_cast<QRgb*>(finalImage.scanLine(y));

        for (int x = 0; x < width; ++x)
        {
            float sumRed = 0.0f, sumGreen = 0.0f, sumBlue = 0.0f, sumAlpha = 0.0f;

            for (int k = -halfMatrixSize; k <= halfMatrixSize; ++k)
            {
                int pixelY = GetIndex(y + k, height);
                const QRgb* tempLine = reinterpret_cast<const QRgb*>(tempImage.scanLine(pixelY));
                QRgb pixel = tempLine[x];
                float weight = gs_matrix[unsigned(k + halfMatrixSize)];

                sumRed += qRed(pixel) * weight;
                sumGreen += qGreen(pixel) * weight;
                sumBlue += qBlue(pixel) * weight;
                sumAlpha += qAlpha(pixel) * weight;
            }

            finalLine[x] = qRgba(
                static_cast<int>(qBound(0.0f, sumRed, 255.0f)),
                static_cast<int>(qBound(0.0f, sumGreen, 255.0f)),
                static_cast<int>(qBound(0.0f, sumBlue, 255.0f)),
                static_cast<int>(qBound(0.0f, sumAlpha, 255.0f))
            );
        }
    }

    return finalImage;
}



