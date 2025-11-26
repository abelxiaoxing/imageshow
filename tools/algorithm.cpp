#include "algorithm.h"
#include "medianfilter.h"
/**
 * @brief 图像处理算法集合
 *
 * 本文件包含SimpleImage应用程序的核心图像处理算法实现。
 * 采用纯函数式设计，每个算法都是独立的纯函数，便于测试和维护。
 *
 * 算法分类：
 * - 基础图像编辑：颜色调节、亮度、对比度等
 * - 几何变换：翻转、缩放、旋转等
 * - 滤波处理：高斯模糊、中值滤波、锐化等
 * - 形态学操作：二值化、腐蚀、膨胀、开闭运算等
 *
 * 所有算法都遵循异常安全原则，确保在发生异常时不会泄漏资源。
 */

/**
 * @brief 红色增益调节
 * @param delta 增益值（-255到255）
 * @param origin 原始图像
 * @return 处理后的图像
 *
 * 算法原理：
 * - 增加红色和绿色通道值（模拟黄色效果）
 * - 保持蓝色通道不变
 * - 使用qBound确保像素值在有效范围内（0-255）
 */

QImage Algorithm::R_Gain(int delta, QImage origin)
{
    QImage newImage(origin.width(), origin.height(),QImage::Format_ARGB32);

    QColor oldColor;
    int red, green, blue;

    for (int i=0; i<newImage.width(); ++i)
    {
        for (int j=0; j<newImage.height(); ++j)
        {
            oldColor = QColor(origin.pixel(i,j));

            //增加黄色
            red = oldColor.red() + delta;
            green = oldColor.green() + delta;
            blue = oldColor.blue();

            //保证在0到255之间
            red = qBound(0, red, 255);
            green = qBound(0, green, 255);
            blue = qBound(0, blue, 255);

            newImage.setPixel(i,j, qRgb(red,green,blue));
        }
    }
    return newImage;
}


/**
 * @brief 灰度转换
 * @param origin 原始图像
 * @return 灰度图像
 *
 * 算法原理：
 * - 使用标准灰度转换公式：Gray = 0.299*red + 0.587*green + 0.114*blue
 * - 该公式基于人眼对不同颜色的敏感度权重
 * - 也可使用Qt内置函数qGray()，其公式为：(red*11 + green*16 + blue*5)/32
 *
 * 注意：灰度转换会丢失彩色信息，仅保留亮度信息
 */
QImage Algorithm::GreyScale(QImage origin)
{
    //以原图的大小生成一张图片
    QImage newImage(origin.width(), origin.height(),QImage::Format_ARGB32);

    QColor oldColor;

    for (int i=0; i<newImage.width(); ++i) {
        for (int j=0; j<newImage.height(); ++j) {
            //读取原图片的Rgb
            oldColor = QColor(origin.pixel(i,j));
            //计算公式
            int x = (oldColor.red()*299+oldColor.green()*587+oldColor.blue()*114)/1000;
            //设置新图片的Rgb
            newImage.setPixel(i,j,qRgb(x,x,x));
        }
    }
    return newImage;
}

/**
 * @brief 暖色调效果
 * @param delta 色调调节值（-255到255）
 * @param origin 原始图像
 * @return 暖色调处理后的图像
 *
 * 算法原理：
 * - 同时增加红色和绿色通道值，产生黄色调效果
 * - 保持蓝色通道不变
 * - 使用qBound确保像素值在有效范围内（0-255）
 *
 * 应用场景：模拟日出、日落时的温暖光线效果
 */
QImage Algorithm::Warm(int delta, QImage origin)
{
    QImage newImage(origin.width(), origin.height(),QImage::Format_ARGB32);

    QColor oldColor;
    int red, green, blue;

    for (int i=0; i<newImage.width(); ++i)
    {
        for (int j=0; j<newImage.height(); ++j)
        {
            oldColor = QColor(origin.pixel(i,j));

            //增加黄色
            red = oldColor.red() + delta;
            green = oldColor.green() + delta;
            blue = oldColor.blue();

            //保证在0到255之间
            red = qBound(0, red, 255);
            green = qBound(0, green, 255);
            blue = qBound(0, blue, 255);

            newImage.setPixel(i,j, qRgb(red,green,blue));
        }
    }
    return newImage;
}

/**
 * @brief 冷色调效果
 * @param delta 色调调节值（-255到255）
 * @param origin 原始图像
 * @return 冷色调处理后的图像
 *
 * 算法原理：
 * - 增加蓝色通道值，产生冷色调效果
 * - 保持红色和绿色通道不变
 * - 使用qBound确保像素值在有效范围内（0-255）
 *
 * 应用场景：模拟月光、阴天等冷色调环境
 */
QImage Algorithm::Cool(int delta, QImage origin)
{
    QImage newImage(origin.width(), origin.height(),QImage::Format_ARGB32);

    QColor oldColor;
    int red, green, blue;

    for (int  i=0; i<newImage.width(); ++i)
    {
        for (int j=0; j<newImage.height(); ++j)
        {
            oldColor = QColor(origin.pixel(i,j));

            red = oldColor.red();
            green = oldColor.green();
            blue = oldColor.blue() + delta;

            blue = qBound(0, blue, 255);

            newImage.setPixel(i,j, qRgb(red,green,blue));
        }
    }
    return newImage;
}



/**
 * @brief 亮度调节
 * @param delta 亮度调节值（-255到255）
 * @param origin 原始图像
 * @return 亮度调节后的图像
 *
 * 算法原理：
 * - 同时增加或减少RGB三个通道的值
 * - 正值增加亮度，负值降低亮度
 * - 使用qBound确保像素值在有效范围内（0-255）
 *
 * 应用场景：整体调整图像明暗程度
 */
QImage Algorithm::Brightness(int delta, QImage origin)
{
    QImage newImage(origin.width(), origin.height(),QImage::Format_ARGB32);

    QColor oldColor;
    int red, green, blue;

    for (int i=0; i<newImage.width(); ++i)
    {
        for (int j=0; j<newImage.height(); ++j)
        {
            oldColor = QColor(origin.pixel(i,j));

            red = oldColor.red() + delta;
            green = oldColor.green() + delta;
            blue = oldColor.blue() + delta;

            red = qBound(0, red, 255);
            green = qBound(0, green, 255);
            blue = qBound(0, blue, 255);

            newImage.setPixel(i,j, qRgb(red,green,blue));
        }
    }
    return newImage;
}

/*****************************************************************************
 *                                   水平翻转
 * 算法:
 * 左右任意一点替换为width-i  竖直方向不变
 * **************************************************************************/
QImage Algorithm::Horizontal(const QImage &origin)
{
    QImage newImage(QSize(origin.width(), origin.height()),QImage::Format_ARGB32);

    QColor tmpColor;
    int red, green, blue;
    for (int i=0; i<newImage.width(); ++i)
    {
        for (int j=0; j<newImage.height(); ++j)
        {
            tmpColor = QColor(origin.pixel(i, j));

            red = tmpColor.red();
            green = tmpColor.green();
            blue = tmpColor.blue();

            //左右置换
            newImage.setPixel(newImage.width()-i-1,j, qRgb(red,green,blue));
        }
    }
    return newImage;
}

/*****************************************************************************
 *                                   垂直翻转
 * 同理水平翻转
 * **************************************************************************/
QImage Algorithm::Vertical(const QImage &origin)
{
    QImage newImage(QSize(origin.width(), origin.height()),QImage::Format_ARGB32);
    QColor tmpColor;
    int red, green, blue;
    for (int i=0; i<newImage.width(); ++i)
    {
        for (int j=0; j<newImage.height(); ++j)
        {
            tmpColor = QColor(origin.pixel(i, j));
            red = tmpColor.red();
            green = tmpColor.green();
            blue = tmpColor.blue();

            newImage.setPixel(i, newImage.height()-j-1, qRgb(red,green,blue));
        }
    }
    return newImage;
}


/*****************************************************************************
 *                            添加相框
 * 算法:
 * 1.将边框设置到和图片一样的大小
 * 2.使用drawImage
 * **************************************************************************/
QImage Algorithm::DrawFrame(QImage origin, QImage &frame)
{
    QImage newImage(origin);
    QPainter painter;

    //设置边框和原图片一样大小
    QImage tmpFrame = frame.scaled(QSize(origin.width(), origin.height()));

    painter.begin(&newImage);
    //自带处理函数
    painter.drawImage(0, 0, tmpFrame);
    painter.end();

    return newImage;
}

/*****************************************************************************
 *                               简单平滑处理
 * kernel矩阵决定计算中相邻像素的影响程度
 * 然后使用滤波器进行计算
 * eg:
 *R = 20 102 99
 *    150 200 77
 *    170 210 105
 *Kenel = 0 2 0
 *        2 5 2
 *        0 2 0
 * red = ( (102*2) + (150*2) + (200*5) + (77*2) + (210*2) ) / (2+2+5+2+2) = 159
 * **************************************************************************/
QImage Algorithm::SimpleSmooth(const QImage &origin)
{
    try {
        // 参数验证
        if (origin.isNull()) {
            throw AlgorithmException("输入图像为空");
        }

        if (origin.width() < 5 || origin.height() < 5) {
            throw AlgorithmException("图像尺寸过小，无法进行平滑处理");
        }

        QImage newImage(origin);

        // 定义卷积核
        const int kernel[5][5] = {
            {0,0,1,0,0},
            {0,1,3,1,0},
            {1,3,7,3,1},
            {0,1,3,1,0},
            {0,0,1,0,0}
        };
        const int startKernel = 2;
        const int sumKernel = 27;

        // 边界检查 - 确保处理的区域安全
        const int safeWidth = newImage.width() - startKernel;
        const int safeHeight = newImage.height() - startKernel;

        if (safeWidth <= startKernel || safeHeight <= startKernel) {
            qWarning() << "图像尺寸不足以进行完整平滑处理，返回原图";
            return newImage;
        }

        int red, green, blue;
        QColor color;

        // 处理内部区域，保留边缘像素不变
        for(int x = startKernel; x < safeWidth; ++x) {
            for (int y = startKernel; y < safeHeight; ++y) {
                red = green = blue = 0;

                // 卷积计算 - 边界已验证，确保不会越界
                for (int i = -startKernel; i <= startKernel; ++i) {
                    for (int j = -startKernel; j <= startKernel; ++j) {
                        // 使用at()进行安全的像素访问
                        color = QColor(origin.pixel(x + i, y + j));
                        const int kernelValue = kernel[startKernel + i][startKernel + j];
                        red += color.red() * kernelValue;
                        green += color.green() * kernelValue;
                        blue += color.blue() * kernelValue;
                    }
                }

                // 使用qBound确保像素值在有效范围内
                red = qBound(0, red / sumKernel, 255);
                green = qBound(0, green / sumKernel, 255);
                blue = qBound(0, blue / sumKernel, 255);

                newImage.setPixel(x, y, qRgb(red, green, blue));
            }
        }

        return newImage;

    } catch (const std::bad_alloc& e) {
        throw AlgorithmException(QString("内存分配失败：%1").arg(e.what()));
    } catch (const std::exception& e) {
        throw AlgorithmException(QString("平滑处理异常：%1").arg(e.what()));
    }
}


/*****************************************************************************
 *                                   中值滤波
 * 实现原理:
 * 首先新建一个workImage
 * 宽: originImage.width+radius*2
 * 高: originImage.height+radiis*2
 *
 * 然后将原图拷贝到中间位置，再将图片边缘像素填充多出来的radius
 *
 * 最后 将每个radius的像素点排序，将 中值像素 作为 更新图像素
 * return
 * **************************************************************************/
QImage Algorithm::MedianFilter(const QImage &origin, int filterRadius)
{
    int imageHeight = origin.height();
    int imageWidth = origin.width();
    //一个对象
    ::MedianFilter medianFilterObj;
    //一维数组
    int* resImageBits = new int[unsigned(imageHeight) * unsigned(imageWidth)];
    //调用applyMedianFilter()
    medianFilterObj.applyMedianFilter(reinterpret_cast<int*>(const_cast<uchar*>(origin.bits())), resImageBits, imageHeight, imageWidth, filterRadius);
    //
    QImage destImage(reinterpret_cast<uchar*>(resImageBits), imageWidth, imageHeight, origin.format());

    // QImage不会接管内存所有权，需要复制图像数据
    QImage result = destImage.copy();
    delete[] resImageBits;  // 释放内存

    return result;
}


/*****************************************************************************
 *                                   锐化
 * 处理模糊图片,提升细节
 * 算法:
 *     需要卷积滤波器  用kernel矩阵 相邻像素值为-（负）
 *     pixel(中间) += pixel[i][j]*kernel[i][j]
 * **************************************************************************/
QImage Algorithm::LaplaceSharpen(const QImage &origin)
{

    int width = origin.width();
    int height = origin.height();
    QImage newImage = QImage(width, height,QImage::Format_RGB888);
    //kernel矩阵
    int kernel[3][3] = {
        {0,-1, 0},
        {-1,5,-1},
        {0,-1, 0}
    };
    int red, green, blue;
    int startKernel=1;
    int sumKernel=1;
    //接下来类似于简单平滑处理
    for (int x=startKernel; x<width-startKernel; ++x)
    {
        for(int y=startKernel; y<height-startKernel; ++y)
        {
            red=green=blue=0;
            //对周围像素处理
            for(int i=-startKernel; i<= startKernel; ++i)
                for(int j=-startKernel; j<=startKernel; ++j)
                {
                    red += QColor(origin.pixel(x+i,y+i)).red()*kernel[startKernel+i][startKernel+j];
                    green += QColor(origin.pixel(x+i,y+i)).green()*kernel[startKernel+i][startKernel+j];
                    blue += QColor(origin.pixel(x+i,y+i)).blue()*kernel[startKernel+i][startKernel+j];
                }
            red = qBound(0, red/sumKernel, 255);
            green = qBound(0, green/sumKernel, 255);
            blue = qBound(0, blue/sumKernel, 255);

            newImage.setPixel(x,y, qRgb(red, green, blue));
        }
    }
    return newImage;
}

/*****************************************************************************
 *                                 二值化
 * 灰色处理后，大于128的都变白，其他弄黑
 * **************************************************************************/
QImage Algorithm::Binaryzation(const QImage &origin)
{
    int width = origin.width();
    int height = origin.height();
    QImage newImg = QImage(width, height, QImage::Format_RGB888);

    for (int i=0; i<width; ++i)
    {
        for(int j=0; j<height; ++j)
        {
            //使用自带像素点判断（快速）
            int gray = qGray(origin.pixel(i,j));

            gray=gray>128?255:0;
            newImg.setPixel(i,j,qRgb(gray,gray,gray));
        }
    }
    return newImg;
}


/*****************************************************************************
 *                                 轮廓提取
 * 查找没有red构成的点 将其设为轮廓(黑色由b&g混合)
 * 继续搜索这个点周围8个点，如果也没有红色，那么这个点不为轮廓
 * **************************************************************************/
QImage Algorithm::ContourExtraction(const QImage &origin)
{
    int width = origin.width();
    int height = origin.height();
    int sum;
    QImage binImg = Binaryzation(origin);
    QImage newImg = QImage(width, height, QImage::Format_RGB888);
    newImg.fill(Qt::white);
    //遍历
    for(int i=1; i<width-1; ++i)
    {
        for(int j=1; j<height-1; ++j)
        {
            sum=0;
            if (QColor(binImg.pixel(i,j)).red() == 0)
            {
                newImg.setPixel(i, j, qRgb(0,0,0));
                //查找周围8个点
                for(int x=-1;x<2;++x){
                    for(int y=-1;y<2;++y){
                        sum += QColor(binImg.pixel(i+x,j+y)).red();
                    }
                }
                if (sum==0)
                    newImg.setPixel(i,j,qRgb(255,255,255));
            }
        }
    }
    return newImg;
}

/*****************************************************************************
 *                                 腐蚀
 * 用3x3的结构元素，扫描图像的每一个像素
 * 这里是先判断是否属于腐蚀区域，然后判断是否应该腐蚀
 * **************************************************************************/
QImage Algorithm::Dilate(const QImage &origin){
    int width = origin.width();
    int height = origin.height();
    QImage newImg = QImage(width, height, QImage::Format_RGB888);

    int dilateItem[3][3] = {{1,0,1},
                            {0,0,0},
                            {1,0,1}};

    for (int i=1; i<width-1; ++i)
    {
        for(int j=1; j<height-1; ++j)
        {
            newImg.setPixel(i,j,qRgb(0,0,0));//设为黑色
            for(int x=-1; x<2; ++x)
            {
                for(int y=-1; y<2; ++y)
                {
                    if(dilateItem[x+1][y+1] == 1)
                        continue;
                    QColor mColor = origin.pixel(i+x,j+y);
                    if(mColor.red() > 128){
                        newImg.setPixel(i,j,qRgb(255,255,255));
                    }
                }
            }
        }
    }
    return newImg;
}

/*****************************************************************************
 *                                 膨胀
 * 膨胀的原理和腐蚀相反
 * **************************************************************************/

QImage Algorithm::Expansion(const QImage &origin)
{
    int width = origin.width();
    int height = origin.height();
    QImage newImg = QImage(width, height, QImage::Format_RGB888);

    int dilateItem[3][3] = {{1,0,1},
                            {0,0,0},
                            {1,0,1}};

    for (int i=1; i<width-1; ++i)
    {
        for(int j=1; j<height-1; ++j)
        {
            newImg.setPixel(i,j,qRgb(255,255,255));//设为黑色
            for(int x=-1; x<2; ++x)
            {
                for(int y=-1; y<2; ++y)
                {
                    if(dilateItem[x+1][y+1] == 1)
                        continue;
                    QColor mColor = origin.pixel(i+x,j+y);
                    if(mColor.red() < 128){
                        newImg.setPixel(i,j,qRgb(0,0,0));
                    }
                }
            }
        }
    }
    return newImg;
}


/*****************************************************************************
 *                                开运算
 * 先腐蚀后膨胀
 * **************************************************************************/
QImage Algorithm::Opening(const QImage &origin)
{
    QImage afterDilate = Dilate(origin);
    QImage afterExpansion = Expansion(afterDilate);

    return afterExpansion;
}

/*****************************************************************************
 *                                闭运算
 * 先膨胀后腐蚀
 * **************************************************************************/
QImage Algorithm::Closing(const QImage &origin)
{
    QImage afterExpansion = Expansion(origin);
    QImage afterDilate = Dilate(afterExpansion);

    return afterDilate;
}
