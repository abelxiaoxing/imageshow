#ifndef SI_GRAPHICSVIEW_H
#define SI_GRAPHICSVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QScrollBar>
#include <QtMath>

/**
 * @brief 自定义图形视图类
 *
 * 重写QGraphicsView实现图像的缩放和拖动功能，支持鼠标滚轮缩放和拖拽操作。
 * 支持左右视图同步缩放和拖动。
 */
class GraphicsView : public QGraphicsView
{
    Q_OBJECT

public:
    GraphicsView(QWidget* parent = nullptr);
    ~GraphicsView();

    // 设置同步视图
    void setSyncView(GraphicsView* syncView);

signals:
    // 缩放同步信号 - 发送变换矩阵和鼠标位置
    void viewScaled(const QTransform& transform, const QPoint& mousePos);
    // 拖动同步信号
    void viewDragged(int dx, int dy);

public slots:
    // 同步缩放槽函数 - 接收变换矩阵和鼠标位置
    void syncScale(const QTransform& transform, const QPoint& mousePos);
    // 同步拖动槽函数
    void syncDrag(int dx, int dy);

protected:
    virtual void wheelEvent(QWheelEvent *e) override;
    virtual void mousePressEvent(QMouseEvent *e) override;
    virtual void mouseMoveEvent(QMouseEvent *e) override;
    virtual void mouseReleaseEvent(QMouseEvent *e) override;

private:
    GraphicsView* m_syncView;   // 同步视图
    bool m_syncEnabled;         // 同步启用标志
    QPoint m_lastMousePos;      // 上次鼠标位置
    bool m_isDragging;          // 拖动状态
};

#endif // SI_GRAPHICSVIEW_H
