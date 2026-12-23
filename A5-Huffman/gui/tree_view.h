#pragma once
#include "huffman.h"
#include <QGraphicsView>
#include <functional>

namespace a5 {

QString symbol(Byte ch);

class TreeView : public QGraphicsView {
public:
    TreeView();
    void display(const HuffmanTree& tree);
    void highlight(int byte,bool focus);
    void fit();
    void zoom(double factor);
    void saveSvg(const QString& path);
    std::function<void(int)> onPick;

protected:
    void resizeEvent(QResizeEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void drawBackground(QPainter* painter,const QRectF& rect) override;

private:
    void layoutNode(int i,int depth,double& x);
    HuffmanTree tree{};
    QPointF points[MAX_HUFF_NODE];
    QPoint press;
    bool fitting=true;
};

}
