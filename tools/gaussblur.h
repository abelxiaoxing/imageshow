#ifndef SI_GAUSSBLUR_H
#define SI_GAUSSBLUR_H

#include <vector>
#include <QColor>
#include <QImage>
#include <memory>  // 添加智能指针支持

using std::vector;

class GaussBlur
{

public:
    GaussBlur(int blurRadius, double sigma);
    ~GaussBlur();
    QImage StartGauss(const QImage& in);

private:
    //用于存放高斯模糊所需的举证 - 使用智能指针管理内存
    std::unique_ptr<float[]> gs_matrix;
    //矩阵大小和一半长
    int matrixSize,halfMatrixSize;
    //两个参数
    int Radius;
    double  Sigma;
    //高斯公式
    double GaussFormula(double x);
    //获取坐标
    int GetIndex(int x, int length);
    //计算矩阵
    void GetMatrix();
};

#endif // SI_GAUSSBLUR_H
