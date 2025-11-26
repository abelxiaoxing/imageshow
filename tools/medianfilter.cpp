#include "medianfilter.h"
#include <QDebug>
#include<iostream>
#include <memory>
/**
 * @brief 中值滤波算法实现
 *
 * 中值滤波是一种非线性数字滤波技术，用于去除图像中的椒盐噪声。
 * 算法原理：用像素点邻域灰度值的中值代替该像素点的灰度值，
 * 让周围的像素值接近真实值，从而消除孤立的噪声点。
 */

MedianFilter* MedianFilter::StaticThis = nullptr;
/**
 * @brief 构造函数，初始化中值滤波对象
 * @param parent 父对象指针
 *
 * 初始化信号槽连接，设置进度对话框和异步处理监控器
 */
MedianFilter::MedianFilter(QObject *parent) : QObject(parent)
{
    StaticThis = this;
    oldimage = nullptr;
    workingImage = nullptr;
    desImage = nullptr;

    try {
        futureWatcher = new QFutureWatcher<void>(this);
        progressDialog = new QProgressDialog(nullptr);

        // 使用Qt::UniqueConnection防止重复连接信号槽
        bool connected1 = connect(futureWatcher, SIGNAL(progressValueChanged(int)), progressDialog, SLOT(setValue(int)), Qt::UniqueConnection);
        bool connected2 = connect(futureWatcher, SIGNAL(progressRangeChanged(int,int)), progressDialog, SLOT(setRange(int,int)), Qt::UniqueConnection);
        bool connected3 = connect(progressDialog, SIGNAL(canceled()), this, SLOT(cancelMedianFilter()), Qt::UniqueConnection);

        if (!connected1 || !connected2 || !connected3) {
            qDebug() << "警告：中值滤波信号槽连接失败或已存在";
        }
    } catch (const std::bad_alloc& e) {
        qDebug() << "内存分配失败: " << e.what();
        throw;
    }
}
//析构函数
MedianFilter::~MedianFilter()
{
    if (futureWatcher->isRunning())
    {
        futureWatcher->cancel();
        futureWatcher->waitForFinished();
    }

    if(workingImage)
        delete [] workingImage;
}
//futureWatcher取消函数
void MedianFilter::cancelMedianFilter()
{
    if (futureWatcher->isRunning())
    {
        futureWatcher->cancel();
        futureWatcher->waitForFinished();
    }
}

void getResPixelValueST(IndexPair &p)
{
    MedianFilter::StaticThis->getResPixelValue(p);
}

void MedianFilter::getResPixelValue(IndexPair &p)
{
    try {
        // 使用智能指针管理动态数组，确保异常安全
        std::unique_ptr<int[]> window(new int[area]);

        int k = 0;
        for (int i = p.i - radius; i < p.i + radius+1; ++i)
        {
            for (int j = p.j - radius; j < p.j + radius + 1; ++j)
                window[k++] = this->workingImage[i * (WorkWidth) + j];
        }

        //这里直接使用iostream的sort
        //也可以自己写选择排序
        std::sort(window.get(), window.get() + area);

        desImage[(p.i - radius) * oldWidth + (p.j - radius)] = window[area/2];

    } catch (const std::bad_alloc& e) {
        qDebug() << "中值滤波内存分配失败: " << e.what();
        throw;
    }
}

//原图像 目标图像 高度 宽度 半径
void MedianFilter::applyMedianFilter(int *old, int *des, const int imageHeight, const int imageWidth, const int r)
{
    try {
        //pass
        if (futureWatcher->isRunning())
        {
            futureWatcher->cancel();
            futureWatcher->waitForFinished();
        }
        //初始化
        this->oldimage = old;
        this->oldWidth = imageWidth;
        this->oldHeight= imageHeight;
        this->radius = r;
        this->desImage = des;

        this->WorkWidth = oldWidth + 2*radius;
        this->WorkHeight = oldHeight + 2*radius;
        this->area = (2*radius+1) * (2*radius+1);

        // 使用智能指针管理大内存分配
        std::unique_ptr<int[]> workingImagePtr(new int[unsigned(WorkWidth) * unsigned(WorkHeight)]);
        workingImage = workingImagePtr.get();

        // 边缘处理
        //首先拷贝整个图片 然后拷贝左右两侧
        for (int i = 0; i < oldHeight; i++)
        {
            memcpy(workingImage + WorkWidth * (i + radius) + radius, oldimage + oldWidth * i, unsigned(oldWidth) * sizeof(int));
            memcpy(workingImage + WorkWidth * (i + radius), oldimage + (oldWidth * i), unsigned(radius) * sizeof(int));
            memcpy(workingImage + (WorkWidth * (i + radius + 1) - radius), oldimage + oldWidth * (i + 1) - radius, unsigned(radius) * sizeof(int));
        }

        //这里拷贝上下两侧图片
        for(int i = 0; i < radius; i++)
        {
            memcpy(workingImage + i * WorkWidth, workingImage + WorkWidth * (i + radius), unsigned(WorkWidth) * sizeof(int));
            memcpy(workingImage + WorkWidth * (oldHeight + radius + i), workingImage + WorkWidth * (oldHeight + radius - 1 -i), unsigned(WorkWidth) * sizeof(int));
        }

        //将图片每个点存入list 好用QtConcurrent::map实现遍历
        QList<IndexPair> indexes;
        for (int i = radius; i < oldHeight + radius; i++)
        {   for (int j = radius; j < oldWidth + radius; j++)
            {
                IndexPair p(i,j);
                indexes<<p;
            }
        }

        //将每一个像素点执行一次计算
        futureWatcher->setFuture(QtConcurrent::map(indexes, getResPixelValueST));

        progressDialog->exec();
        futureWatcher->waitForFinished();

        // 释放内存所有权，避免析构函数重复释放
        workingImagePtr.release();

    } catch (const std::bad_alloc& e) {
        qDebug() << "中值滤波大内存分配失败: " << e.what();
        throw;
    }
}
