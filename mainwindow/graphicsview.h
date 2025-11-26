#ifndef SI_GRAPHICSVIEW_H
#define SI_GRAPHICSVIEW_H

#include <QGraphicsView>
#include <QWheelEvent>
#include <QtMath>

/**
 * @brief 自定义图形视图类
 *
 * 重写QGraphicsView实现图像的缩放功能，支持鼠标滚轮缩放操作。
 */
class GraphicsView : public QGraphicsView
{
public:
    GraphicsView(QWidget* parent = nullptr);
    ~GraphicsView();

protected:
    virtual void wheelEvent(QWheelEvent *e);
};

#endif // SI_GRAPHICSVIEW_H
