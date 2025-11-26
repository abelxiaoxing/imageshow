#include "graphicsview.h"
#include <QDebug>

//重写QGraphicsView实现图像的缩放和拖动同步

GraphicsView::GraphicsView(QWidget *parent) : QGraphicsView(parent)
{
    // 初始化同步相关成员
    m_syncView = nullptr;
    m_syncEnabled = true;
    m_isDragging = false;

    // 统一设置变换锚点，确保左右视图使用相同的缩放中心
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);

    // 确保视图使用相同的滚动条策略
    setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    // 启用鼠标跟踪，确保能捕获所有鼠标移动事件
    setMouseTracking(true);

    // 设置拖动模式为手型拖动
    setDragMode(QGraphicsView::ScrollHandDrag);
}

GraphicsView::~GraphicsView()
{
}

// 设置同步视图
void GraphicsView::setSyncView(GraphicsView* syncView)
{
    m_syncView = syncView;

    if (m_syncView) {
        // 连接信号槽，实现双向同步
        connect(this, &GraphicsView::viewScaled, m_syncView, &GraphicsView::syncScale);
        connect(this, &GraphicsView::viewDragged, m_syncView, &GraphicsView::syncDrag);
        connect(m_syncView, &GraphicsView::viewScaled, this, &GraphicsView::syncScale);
        connect(m_syncView, &GraphicsView::viewDragged, this, &GraphicsView::syncDrag);
    }
}

// 同步缩放槽函数 - 使用变换矩阵同步
void GraphicsView::syncScale(const QTransform& transform)
{
    if (!m_syncEnabled || !m_syncView) return;

    // 暂时禁用同步，避免循环调用
    m_syncEnabled = false;

    // 直接设置变换矩阵，避免累积缩放
    setTransform(transform);

    // 恢复同步
    m_syncEnabled = true;
}

// 同步拖动槽函数
void GraphicsView::syncDrag(int dx, int dy)
{
    if (!m_syncEnabled || !m_syncView) return;

    // 暂时禁用同步，避免循环调用
    m_syncEnabled = false;

    // 执行拖动：调整滚动条位置
    horizontalScrollBar()->setValue(horizontalScrollBar()->value() + dx);
    verticalScrollBar()->setValue(verticalScrollBar()->value() + dy);

    // 恢复同步
    m_syncEnabled = true;
}

//使得鼠标能够实现放大缩小
void GraphicsView::wheelEvent(QWheelEvent *e)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    int distance = e->angleDelta().y()/120;
#else
    int distance = e->delta()/120;
#endif
    double val;

    if (distance != 0)
    {
        // 统一缩放因子计算
        val = pow(1.2, distance);

        // 确保使用相同的变换锚点进行缩放
        setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        setResizeAnchor(QGraphicsView::AnchorUnderMouse);

        // 执行缩放操作
        this->scale(val, val);

        // 发送同步信号 - 发送当前变换矩阵而不是缩放因子
        if (m_syncEnabled && m_syncView) {
            emit viewScaled(transform());
        }

        // 调试输出
        qDebug() << "View scaled by factor:" << val << "distance:" << distance;
    }
}

// 鼠标按下事件 - 开始拖动
void GraphicsView::mousePressEvent(QMouseEvent *e)
{
    if (e->button() == Qt::LeftButton) {
        m_lastMousePos = e->pos();
        m_isDragging = true;
        setCursor(Qt::ClosedHandCursor);
    }

    QGraphicsView::mousePressEvent(e);
}

// 鼠标移动事件 - 处理拖动
void GraphicsView::mouseMoveEvent(QMouseEvent *e)
{
    if (m_isDragging && (e->buttons() & Qt::LeftButton)) {
        QPoint delta = e->pos() - m_lastMousePos;
        m_lastMousePos = e->pos();

        // 执行拖动：调整滚动条位置
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());

        // 发送同步信号
        if (m_syncEnabled && m_syncView) {
            emit viewDragged(-delta.x(), -delta.y());
        }
    }

    QGraphicsView::mouseMoveEvent(e);
}

// 鼠标释放事件 - 结束拖动
void GraphicsView::mouseReleaseEvent(QMouseEvent *e)
{
    if (e->button() == Qt::LeftButton && m_isDragging) {
        m_isDragging = false;
        setCursor(Qt::ArrowCursor);
    }

    QGraphicsView::mouseReleaseEvent(e);
}
