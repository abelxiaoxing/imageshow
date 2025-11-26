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

    // 隐藏滚动条，设置为overflow hidden模式
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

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

// 同步缩放槽函数 - 基于图像内容相对位置的精确鼠标映射缩放
void GraphicsView::syncScale(const QTransform& transform, const QPoint& mousePos)
{
    if (!m_syncEnabled || !m_syncView) return;

    // 暂时禁用同步，避免循环调用
    m_syncEnabled = false;

    /*
     * 根本修复方案：基于图像内容的相对位置进行映射
     * 核心问题：左右视图有独立的场景，不能直接映射场景坐标
     * 解决方案：
     * 1. 计算鼠标在源视图图像上的相对位置（基于图像边界框）
     * 2. 在目标视图中找到相同的图像相对位置
     * 3. 确保两个视图的变换状态一致
     */

    // === 步骤1：获取源视图中的图像项信息 ===
    QGraphicsScene* sourceScene = m_syncView->scene();
    if (!sourceScene || sourceScene->items().isEmpty()) {
        setTransform(transform);
        m_syncEnabled = true;
        return;
    }

    // 获取源视图中的图像项（假设第一个项是图像）
    QGraphicsPixmapItem* sourcePixmapItem = nullptr;
    for (QGraphicsItem* item : sourceScene->items()) {
        if (item->type() == QGraphicsPixmapItem::Type) {
            sourcePixmapItem = qgraphicsitem_cast<QGraphicsPixmapItem*>(item);
            break;
        }
    }

    if (!sourcePixmapItem) {
        setTransform(transform);
        m_syncEnabled = true;
        return;
    }

    // === 步骤2：计算鼠标相对于图像项的位置 ===
    QPointF sourceMouseScenePos = m_syncView->mapToScene(mousePos);
    QRectF sourceImageRect = sourcePixmapItem->boundingRect();
    QPointF sourceImagePos = sourcePixmapItem->pos();

    // 计算鼠标在图像相对坐标（0.0-1.0范围）
    qreal relX = 0.5, relY = 0.5; // 默认值：中心点
    if (sourceImageRect.width() > 0 && sourceImageRect.height() > 0) {
        // 相对于图像左上角的位置
        QPointF relativeToImage = sourceMouseScenePos - sourceImagePos;
        relX = qBound(0.0, relativeToImage.x() / sourceImageRect.width(), 1.0);
        relY = qBound(0.0, relativeToImage.y() / sourceImageRect.height(), 1.0);
    }

    // === 步骤3：获取目标视图中的图像项信息 ===
    QGraphicsScene* targetScene = this->scene();
    if (!targetScene || targetScene->items().isEmpty()) {
        setTransform(transform);
        m_syncEnabled = true;
        return;
    }

    QGraphicsPixmapItem* targetPixmapItem = nullptr;
    for (QGraphicsItem* item : targetScene->items()) {
        if (item->type() == QGraphicsPixmapItem::Type) {
            targetPixmapItem = qgraphicsitem_cast<QGraphicsPixmapItem*>(item);
            break;
        }
    }

    if (!targetPixmapItem) {
        setTransform(transform);
        m_syncEnabled = true;
        return;
    }

    // === 步骤4：计算目标图像中的对应位置 ===
    QRectF targetImageRect = targetPixmapItem->boundingRect();
    QPointF targetImagePos = targetPixmapItem->pos();

    // 在目标图像中找到相同的相对位置
    QPointF targetScenePos(
        targetImagePos.x() + relX * targetImageRect.width(),
        targetImagePos.y() + relY * targetImageRect.height()
    );

    // === 步骤5：围绕映射锚点进行缩放 ===
    // 记录锚点在当前视口中的位置（缩放前）
    QPointF anchorViewportPos = mapFromScene(targetScenePos);

    // 应用来自源视图的变换矩阵（匹配缩放倍数）
    setTransform(transform);

    // 计算缩放后锚点映射到的视口位置，以及需要的场景平移量
    QPointF anchorViewportPosAfter = mapFromScene(targetScenePos);
    QPointF deltaViewport = anchorViewportPosAfter - anchorViewportPos;
    QPointF mappedSceneAtAnchor = mapToScene(anchorViewportPos.toPoint());
    QPointF sceneDelta = targetScenePos - mappedSceneAtAnchor;

    // 使用centerOn进行场景平移，保持锚点在原视口位置
    QPointF currentCenter = mapToScene(viewport()->rect().center());
    centerOn(currentCenter + sceneDelta);

    QPointF finalViewportPos = mapFromScene(targetScenePos);
    QPointF finalViewportDelta = finalViewportPos - anchorViewportPos;

    qDebug() << "[SyncZoom] relPos" << QPointF(relX, relY)
             << "sceneAnchor" << targetScenePos
             << "viewportAnchor(before)" << anchorViewportPos
             << "viewportAnchor(after)" << anchorViewportPosAfter
             << "viewportDelta" << deltaViewport
             << "sceneDelta" << sceneDelta
             << "finalViewportDelta" << finalViewportDelta;

    // 恢复同步
    m_syncEnabled = true;
}

// 同步拖动槽函数（隐藏滚动条后的优化实现）
void GraphicsView::syncDrag(int dx, int dy)
{
    if (!m_syncEnabled || !m_syncView) return;

    // 暂时禁用同步，避免循环调用
    m_syncEnabled = false;

    // 使用视图的平移功能实现同步拖动（适用于隐藏滚动条的情况）
    QScrollBar* hBar = horizontalScrollBar();
    QScrollBar* vBar = verticalScrollBar();

    // 即使滚动条隐藏，我们仍然可以操作其逻辑位置
    if (hBar) {
        int newValue = hBar->value() + dx;
        hBar->setValue(newValue);
    }
    if (vBar) {
        int newValue = vBar->value() + dy;
        vBar->setValue(newValue);
    }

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

        // 发送同步信号 - 发送变换矩阵和鼠标位置
        if (m_syncEnabled && m_syncView) {
            QPoint mousePos = e->position().toPoint();  // 获取鼠标位置
            emit viewScaled(transform(), mousePos);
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

// 鼠标移动事件 - 处理拖动（隐藏滚动条后的优化实现）
void GraphicsView::mouseMoveEvent(QMouseEvent *e)
{
    if (m_isDragging && (e->buttons() & Qt::LeftButton)) {
        QPoint delta = e->pos() - m_lastMousePos;
        m_lastMousePos = e->pos();

        // 使用视图的平移功能实现拖动（适用于隐藏滚动条的情况）
        QScrollBar* hBar = horizontalScrollBar();
        QScrollBar* vBar = verticalScrollBar();

        // 获取滚动条的范围和当前值
        if (hBar) {
            int currentValue = hBar->value();
            int newValue = currentValue - delta.x();

            // 边界检查：确保不会拖出范围
            int minValue = hBar->minimum();
            int maxValue = hBar->maximum();
            newValue = qBound(minValue, newValue, maxValue);

            hBar->setValue(newValue);
        }
        if (vBar) {
            int currentValue = vBar->value();
            int newValue = currentValue - delta.y();

            // 边界检查：确保不会拖出范围
            int minValue = vBar->minimum();
            int maxValue = vBar->maximum();
            newValue = qBound(minValue, newValue, maxValue);

            vBar->setValue(newValue);
        }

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
