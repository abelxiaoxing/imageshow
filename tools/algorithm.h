#ifndef SI_ALGORITHM_H
#define SI_ALGORITHM_H

// Qt系统头文件
#include <QPainter>
#include <QPixmap>
#include <QDebug>
#include <QtMath>

// 项目内部头文件
#include "gaussblur.h"

/**
 * @brief 图像处理算法异常类
 *
 * 统一处理图像处理过程中的各种异常情况
 */
class AlgorithmException : public std::runtime_error {
public:
    explicit AlgorithmException(const QString& message)
        : std::runtime_error(message.toStdString()) {}

    explicit AlgorithmException(const char* message)
        : std::runtime_error(message) {}
};

/**
 * @brief 图像处理算法命名空间
 *
 * 包含所有图像处理相关的算法函数，采用纯函数式设计，
 * 每个函数接收输入图像并返回处理后的新图像。
 *
 * 异常安全：所有函数都保证基本的异常安全性，
 * 在发生异常时不会泄漏资源。
 */
namespace Algorithm {
QImage R_Gain(int delta, QImage origin);
QImage GreyScale(QImage origin);  //灰度处理
QImage Warm(int delta, QImage origin);//暖色调
QImage Cool(int delta, QImage origin);//冷色调
QImage DrawFrame(QImage origin, QImage &frame);//添加相框
QImage Brightness(int delta, QImage origin);//亮度
QImage Horizontal(const QImage &origin);//水平翻转
QImage Vertical(const QImage &origin);//垂直翻转
QImage SimpleSmooth(const QImage &origin);//简单平滑处理
QImage MedianFilter(const QImage &origin, int radius);//中值滤波
QImage LaplaceSharpen(const QImage &origin);//拉普拉斯锐化
QImage GaussianSmoothing(const QImage &origin, int radius, double sigma);//高斯平滑
QImage Binaryzation(const QImage &origin);//二值化
QImage ContourExtraction(const QImage &origin);//轮廓提取法
QImage Dilate(const QImage &origin);//全方位腐蚀
QImage Expansion(const QImage &origin);//全方位膨胀
QImage Opening(const QImage &origin);//开运算
QImage Closing(const QImage &origin);//闭运算
}

#endif // SI_ALGORITHM_H
